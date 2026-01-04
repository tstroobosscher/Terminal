#pragma once

#include <dirent.h>
#include <cassert>
#include <cstring>
#include <event2/event.h>
#include <functional>
#include <memory>
#include <pty.h>
#include <span>
#include <string>
#include <termios.h>
#include <optional>
#include <fcntl.h>

static inline void cleanup_free(void *p) {
  free(*(void **)p);
}

static inline void cleanup_close(int *fd) {
  if (fd && *fd >= 0)
    close(*fd);
}

static inline void cleanup_fclose(FILE **fp) {
  if (!*fp)
    return;

  fclose(*fp);
  *fp = NULL;
}

static inline void cleanup_closedir(DIR **dp) {
  if (!*dp)
    return;

  closedir(*dp);
  *dp = NULL;
}

/**
 * Cleanup attribute generator
 *
 * @param x function used for cleanup
 */
#define _cleanup_(x) __attribute__((cleanup(x)))

/**
 * Cleanup with free().
 */
#define autofree _cleanup_(cleanup_free)

/**
 * Cleanup with close().
 */
#define autoclose _cleanup_(cleanup_close)

/**
 * Cleanup with fclose().
 */
#define autofclose _cleanup_(cleanup_fclose)

/**
 * Cleanup with closedir()
 */
#define autoclosedir _cleanup_(cleanup_closedir)

void log_buf(const void *buf, size_t len) {
  uint8_t line[17];
  const uint8_t *ptr = static_cast<const uint8_t *>(buf);
  size_t i;

  for (i = 0; i < len; i++) {
    if (!(i % 16)) {
      if (i)
        printf("  %s\n", line);
      printf(" %04X ", (uint32_t)i);
    }
    printf(" %02X", ptr[i]);

    line[i % 16] = !!isprint(ptr[i]) ? ptr[i] : '.';
    line[(i % 16) + 1] = '\0';
  }

  while (i % 16) {
    printf("   ");
    i++;
  }

  if (len)
    printf("  %s\n", line);
}

class Usb {
public:
  Usb() {
  }

  ~Usb() {
  }

  static std::optional<uint16_t> getUint16h(const std::string &port,
                                            const std::string &file) {
    autofree char *sysfs{};
    autofclose FILE *fp{};
    uint16_t val{};

    if (asprintf(&sysfs, "/sys/bus/usb/devices/%s/%s", port.c_str(),
                 file.c_str()) == -1) {
      return std::nullopt;
    }

    fp = fopen(sysfs, "r");
    if (!fp)
      return std::nullopt;

    if (fscanf(fp, "%04hx", std::addressof(val)) != 1)
      return std::nullopt;

    return val;
  }

  static std::optional<uint16_t> getVid(const std::string &port) {
    return getUint16h(port, "idVendor");
  }

  static std::optional<uint16_t> getPid(const std::string &port) {
    return getUint16h(port, "idProduct");
  }

  static DIR *getEpDir(const std::string &port, const std::string &ep) {
    autofree char *path{};
    DIR *dp{};

    if (asprintf(&path, "/sys/bus/usb/devices/%s/%s:%s", port.c_str(),
                 port.c_str(), ep.c_str()) == -1) {
      return nullptr;
    }

    dp = opendir(path);
    if (!dp) {
      printf("unable to open usb dir: %s %s\n", path, strerror(errno));
      return nullptr;
    }

    return dp;
  }

  static std::optional<std::string> getTty(const std::string &port,
                                           const std::string &ep) {
    autoclosedir DIR *dp{ getEpDir(port, ep) };
    const struct dirent *ent{};

    if (!dp)
      return std::nullopt;

    while ((ent = readdir(dp)) != NULL) {
      if (!strncmp(ent->d_name, "tty", 3)) {
        return ent->d_name;
      }
    }

    return std::nullopt;
  }

  static bool scanDevs(std::function<void(const std::string &udev)> cb) {
    const struct dirent *ent{};
    int ret{};
    DIR *dp{};

    dp = opendir("/sys/bus/usb/devices");
    if (!dp)
      return false;

    while ((ent = readdir(dp)) != nullptr) {
      if (ent->d_name[0] == '.')
        continue;
      /* skip busses and interfaces */
      if (strchr(ent->d_name, ':') || !strncmp(ent->d_name, "usb", 3))
        continue;

      if (cb)
        cb(ent->d_name);
    }

    closedir(dp);
    return true;
  }

private:
};

class Loop {
public:
  class Event {
  public:
    using Cb = std::function<void(int fd)>;

    Event(int fd, Cb cb) : fd_{ fd }, cb_{ cb } {
      Loop &loop{ getInstance() };

      ev_ = event_new(loop.eb_, fd_, EV_READ | EV_PERSIST, func, this);

      event_add(ev_, nullptr);
    }

    ~Event() {
      event_del(ev_);
      event_free(ev_);
    }

  private:
    static void func(evutil_socket_t fd, short what, void *arg) {
      Event *ev = static_cast<Event *>(arg);

      assert(ev);

      if (ev->cb_)
        ev->cb_(fd);
    }

    const int fd_{};
    Cb cb_{};
    event *ev_{};
  };

  Loop() {
    eb_ = event_base_new();
  }

  ~Loop() {
    event_base_free(eb_);
    eb_ = nullptr;
  }

  static std::unique_ptr<Event> createEvent(int fd, Event::Cb &&cb) {
    return std::make_unique<Event>(fd, cb);
  }

  void run() {
    event_base_dispatch(eb_);
  }

  static Loop &getInstance() {
    static Loop loop{};

    return loop;
  }

private:
  event_base *eb_{};
};

class Shell {
public:
  Shell(std::function<void(std::span<char> buf)> read_cb)
      : read_cb_{ read_cb } {
    pid_t pid{};

    pid = forkpty(std::addressof(fd_), nullptr, nullptr, nullptr);

    if (pid < 0) {
      exit(EXIT_FAILURE);
    } else if (pid > 0) {
      /* parent */
      shell_read_event_ = Loop::createEvent(fd_, [this](int fd) {
        std::array<char, 32U> buf{};
        ssize_t ret{};

        ret = read(fd, buf.data(), buf.size());
        if (ret < 0) {
          return;
        }

        if (read_cb_)
          read_cb_({ buf.data(), static_cast<size_t>(ret) });
      });
    } else {
      /* child */
      setenv("TERM", "dumb", 1);
      setenv("NO_COLOR", "1", 1);
      execlp("/bin/bash", "/bin/bash", "-i", (char *)NULL);
      exit(EXIT_FAILURE);
    }
  }

  ~Shell() {
    close(fd_);
  }

  bool write(std::span<char> buf) {
    return ::write(fd_, buf.data(), buf.size()) == buf.size();
  }

  bool write(char c) {
    return write({&c, 1});
  }

private:
  int fd_{ -1 };
  std::unique_ptr<Loop::Event> shell_read_event_{};
  std::function<void(std::span<char> buf)> read_cb_{};
};

class Dev {
public:
  Dev(const std::string &port) : port_{ port } {
    printf("creating hp device\n");

    std::optional<std::string> ret{Usb::getTty(port, "1.0")};

    if (!ret)
      return;

    tty_ = *ret;

    std::string path{"/dev/" + tty_};

    fd_ = open(path.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd_ < 0) {
      return;
    }

    if (tcgetattr(fd_, &ios_) != 0) {
      printf("err\n");
      return;
    }

    cfsetospeed(&ios_, B9600);
    cfsetispeed(&ios_, B9600);

    ios_.c_cflag |= (CLOCAL | CREAD);    // Ignore modem controls, enable reading
    ios_.c_cflag &= ~CSIZE;              // Clear size bits
    ios_.c_cflag |= CS8;                 // 8 data bits
    ios_.c_cflag &= ~PARENB;             // No parity bit
    ios_.c_cflag &= ~CSTOPB;             // 1 stop bit
    ios_.c_cflag &= ~CRTSCTS;            // No hardware flow control

    if (tcsetattr(fd_, TCSAFLUSH, &ios_) != 0) {
      printf("err\n");
      return;
    }

    dev_read_event_ = Loop::createEvent(fd_, [this](int fd) {
        std::array<char, 32U> buf{};
        ssize_t ret{};

        ret = read(fd, buf.data(), buf.size());
        if (ret < 0) {
          return;
        }

        log_buf(buf.data(), ret);
      });

    printf("trace\n");
    /* 132 character mode */
    write({0x1B, '&', 'w', '6', 'f', '1', '3', '2', 'X'});

    /* em220 */
    /* write({0x1B, '&', 'k', '1', '\\'}); */

    /* display functions */
    //write({0x1B, 'Z'});
    //write({0x1B, 'Y'});

    /* self test */
    /* write({0x1B, 'z'}); */

    // write({0x1B, '&', 'k', '0', 'K'});

    // write({0x1B, '&', 'f', '2', 'E'});

    // write({0x1B, '&', 'X', '1', 'C'});

    write({0x1B, '&', 'k', '1', '['});

    sleep(1);

    write({0x1B, 'g'});

    sleep(1);

    /* inverse */
    write({0x1B, '*', '&', 'k', '1', 'L'});

    sleep(1);

    // write({0x1B, '&', 'k', '0', 'B'});

    // write({0x1B, '*', 's', '^'});
    // write({0x1B, 'b'});
    // write({0x1B, 'd'});

    // write({0x1B, 'c'});

    // write({0x1B, '&', 'q', '0', 'L'});

    // write({0x1B, 'j'});
    sleep(10);
    // write({0x1B, 'k'});
    // write({0x1B, 'p'});
    // write({0x1B, 'q'});
    // write({0x1B, 'r'});


  }

  ~Dev() {
    printf("destroying hp device\n");
    close(fd_);
  }

  bool write(std::span<const char> buf) {
    log_buf(buf.data(), buf.size());

    for (char c : buf) {
      switch (c) {
      case '\t':
        c = ' ';
        break;
      default:
        break;
      };

      if (::write(fd_, &c, 1) != 1) {
        return false;
      }
    }

    return true;
  }

  bool write(const std::vector<char> buf) {
    return write(std::span<const char>(buf));
  }

private:
  const std::string port_{};
  int fd_{-1};
  std::string tty_{};
  termios ios_{};
  std::unique_ptr<Loop::Event> dev_read_event_{};
};

class App {
public:
  App() {
    termios raw{};

    tcgetattr(STDIN_FILENO, std::addressof(orig_termios_));
    raw = orig_termios_;
    /* disable echo, canonical */
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, std::addressof(raw));

    Usb::scanDevs([this](const std::string &udev) {
      const std::optional<uint16_t> vid{ Usb::getVid(udev) };
      const std::optional<uint16_t> pid{ Usb::getPid(udev) };

      if (!vid || !pid)
        return;

      if (*vid == 0x067B && *pid == 0x2303) {
        printf("found pl2303 device\n");
        dev_ = std::make_unique<Dev>(udev);
      }
    });
  }

  ~App() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, std::addressof(orig_termios_));
  }

  void run() {
    loop_.run();
  }

  static App &getInstance() {
    static App app{};

    return app;
  };

private:
  Loop &loop_{ Loop::getInstance() };

  termios orig_termios_{};

  Usb usb_{};

  std::unique_ptr<Dev> dev_{};

  Shell shell_{ [this](std::span<char> buf) {
    if (dev_) {
      dev_->write(buf);
    }
  } };

  std::unique_ptr<Loop::Event> stdin_event_{ Loop::createEvent(
                  STDIN_FILENO, [this](int fd) {
                    char c{};

                    if (read(fd, &c, 1) < 0) {
                      return;
                    }

                    shell_.write(c);
                  }) };
};
