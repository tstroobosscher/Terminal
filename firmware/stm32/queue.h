#pragma once

#include <stddef.h>
#include <limits.h>
#include <stdint.h>

#include <atomic>

#include "utils.h"

template <typename T, size_t N> class Queue {
  static_assert(is_power_of_2(N), "queue buffer size must be a power of 2");

public:
  Queue() {
  }

  bool push(const T &item) {
    if (full()) {
      return false;
    }

    buf_[((head_++) & (N - 1))] = item;
    return true;
  }

  bool pop(T &item) {
    if (empty()) {
      return false;
    }

    item = buf_[((tail_++) & (N - 1))];
    return true;
  }

  size_t pop(T *ptr, size_t len) {
    size_t i{};

    for (; i < len; i++) {
      if (!pop(*ptr++))
        break;
    }

    return i;
  }

  bool full() const {
    return size() == N;
  }

  size_t size() const {
    size_t tmp{ head_ - tail_ };

    if (tmp <= N) {
      return tmp;
    }

    return SIZE_MAX - tmp;
  }

  bool peek(size_t index, T &item) const {
    if ((index + 1) > size()) {
      return false;
    }

    item = buf_[(tail_ + index) & (N - 1)];
    return true;
  }

  bool peek(size_t index, T *item) const {
    return peek(index, *item);
  }

  bool peek(T &item) const {
    return peek(0, item);
  }

  void drop(size_t count) {
    if (count > size()) {
      count = size();
    }

    tail_ += count;
  }

  bool empty() const {
    return size() == 0;
  }

  size_t capacity() const {
    return N;
  }

  size_t available() const {
    return capacity() - size();
  }

  void clear() {
    head_ = 0;
    tail_ = 0;
  }

protected:
  
  std::atomic<size_t> head_{};
  std::atomic<size_t> tail_{};
  T buf_[N]{};

  template <typename _T, size_t _N> friend class QueueTest;
};

class DatagramQueueBase {
public:
  enum class Error {
    kNone,
    kEmpty,
    kFull,
    kRange,
    kInsufficientData,
    kFatal,
  };

  static const char *getErrorString(Error err);
};

using DatagramQueueError = DatagramQueueBase::Error;

template <size_t N>
class DatagramQueue : public Queue<char, N>, public DatagramQueueBase {
public:
  DatagramQueue() {
  }

  Error push(const void *ptr, size_t len) {
    if (Queue<char, N>::available() < len + sizeof(Header)) {
      return Error::kFull;
    }

    if (len > Header::kMaxLen) {
      return Error::kRange;
    }

    const Header hdr{ static_cast<uint16_t>(len) };

    for (size_t i{}; i < sizeof(hdr); i++) {
      if (!Queue<char, N>::push(hdr.buf[i])) {
        return Error::kFatal;
      }
    }

    const char *base{ static_cast<const char *>(ptr) };
    for (size_t i{}; i < len; i++) {
      if (!Queue<char, N>::push(*(base + i))) {
        return Error::kFatal;
      }
    }

    return Error::kNone;
  }

  Error pop(void *ptr, size_t &len) {
    if (this->empty()) {
      return Error::kEmpty;
    }

    Header hdr{};
    for (size_t i{}; i < sizeof(hdr); i++) {
      if (!this->peek(i, hdr.buf[i])) {
        return Error::kInsufficientData;
      }
    }

    if (hdr.magic != Header::kMagic) {
      return Error::kFatal;
    }

    if (hdr.len > len) {
      return Error::kRange;
    }

    for (size_t i{}; i < hdr.len; i++) {
      if (!this->peek(sizeof(hdr) + i, (static_cast<char *>(ptr) + i))) {
        return Error::kInsufficientData;
      }
    }

    len = hdr.len;
    this->drop(sizeof(hdr) + hdr.len);

    return Error::kNone;
  }

private:
  struct Header {
    Header(){};
    Header(uint16_t len) : len{ len } {
    }

    static constexpr uint16_t kMagic{ 0xC0DE };
    static constexpr size_t kMaxLen{ UINT16_MAX };

    union {
      struct {
        const uint16_t magic{ kMagic };
        uint16_t len{};
      };

      char buf[4];
    };
  };

  static_assert(sizeof(Header) == 4);
};

class DatagramBitQueueBase : public DatagramQueueBase {
public:
struct Count {
  uint8_t bytes;
  uint8_t bits;
};
};

using DatagramBitQueueCount = DatagramBitQueueBase::Count;

template <size_t N>
class DatagramBitQueue : public Queue<char, N>, public DatagramBitQueueBase {
public:
  DatagramBitQueue() {
  }

  Error push(const void *ptr, const Count& count) {
    if (Queue<char, N>::available() < count.bytes + sizeof(Header)) {
      return Error::kFull;
    }

    if ((count.bytes > Header::kMaxBytes) || (count.bits & ~0x7)) {
      return Error::kRange;
    }

    const Header hdr{ count };

    for (size_t i{}; i < sizeof(hdr); i++) {
      if (!Queue<char, N>::push(hdr.buf[i])) {
        return Error::kFatal;
      }
    }

    const char *base{ static_cast<const char *>(ptr) };
    for (size_t i{}; i < count.bytes; i++) {
      if (!Queue<char, N>::push(*(base + i))) {
        return Error::kFatal;
      }
    }

    return Error::kNone;
  }

  Error push(const void *ptr, unsigned int bytes, unsigned int bits) {
    return push(ptr, {static_cast<uint8_t>(bytes), static_cast<uint8_t>(bits)});
  }

  Error pop(void *ptr, unsigned int len, Count& count) {
    if (this->empty()) {
      return Error::kEmpty;
    }

    Header hdr{};
    for (size_t i{}; i < sizeof(hdr); i++) {
      if (!this->peek(i, hdr.buf[i])) {
        return Error::kInsufficientData;
      }
    }

    if (hdr.magic != Header::kMagic) {
      return Error::kFatal;
    }

    if (hdr.count.bits & ~0x7) {
      return Error::kFatal;
    }

    if (hdr.count.bytes > len) {
      return Error::kRange;
    }

    for (size_t i{}; i < hdr.count.bytes; i++) {
      if (!this->peek(sizeof(hdr) + i, (static_cast<char *>(ptr) + i))) {
        return Error::kInsufficientData;
      }
    }

    count = hdr.count;
    this->drop(sizeof(hdr) + hdr.count.bytes);

    return Error::kNone;
  }

private:
  struct Header {
    Header(){};

    Header(const Count& count) : count{count} {
    }

    static constexpr uint16_t kMagic{ 0xCAFE };
    static constexpr size_t kMaxBytes{ UINT8_MAX };

    union {
      struct {
        const uint16_t magic{ kMagic };
        Count count{};
      };

      char buf[4];
    };
  };

  static_assert(sizeof(Header) == 4);
};
