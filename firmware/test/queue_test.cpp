#define CATCH_CONFIG_MAIN

#include <cstdio>
#include <catch2/catch_all.hpp>

#include "queue.h"

template <typename T, size_t N> class QueueTest {
public:
  volatile size_t &head() {
    return q_.head_;
  }

  volatile size_t &tail() {
    return q_.tail_;
  }

  volatile T &headItem() {
    return q_.buf_[((q_.head_) & (N - 1))];
  }

  volatile T &tailItem() {
    return q_.buf_[((q_.tail_) & (N - 1))];
  }

  Queue<T, N> *operator->() {
    return &q_;
  }

private:
  Queue<T, N> q_{};
};

QueueTest<char, 8> qt{};

DatagramQueue<128> dq{};

DatagramBitQueue<128> dbq{};

TEST_CASE("queue", "") {
  SECTION("") {
    for (char i = 0; i < 8; i++) {
      REQUIRE(qt->size() == (size_t)i);
      REQUIRE(qt->push(i));
    }

    REQUIRE(qt->size() == 8);
    REQUIRE(qt->full());
    REQUIRE(qt->push(0x00) == false);

    for (char i = 0; i < 8; i++) {
      char tmp{};
      REQUIRE(qt->size() == 8 - (size_t)i);
      REQUIRE(qt->pop(tmp));
      REQUIRE(tmp == i);
    }

    REQUIRE(qt->size() == 0);
    REQUIRE(qt->empty());

    REQUIRE(qt->push(0xAA));
    REQUIRE(qt->empty() == false);
    REQUIRE(qt->size() == 1);
  }

  SECTION("2") {
    qt->clear();

    qt.tail() = SIZE_MAX;
    qt.head() = SIZE_MAX;

    REQUIRE(qt->empty() == true);

    for (char i{ 0 }; i < 8; i++) {
      REQUIRE(qt->push(i));
    }

    REQUIRE(qt->empty() == false);
    REQUIRE(qt->full() == true);
    REQUIRE(qt.head() == 7);
    REQUIRE(qt->size() == 8);
  }

  SECTION("3") {
    qt->clear();

    for (char i{}; i < qt->capacity(); i++) {
      REQUIRE(!qt->full());
      REQUIRE(qt->push(i));
      REQUIRE(!qt->empty());
    }

    REQUIRE(qt->full());

    for (char i{}; i < qt->capacity(); i++) {
      char tmp{};
      REQUIRE(qt->peek(i, tmp));
      REQUIRE(tmp == i);
    }

    qt->drop(qt->capacity());
    REQUIRE(!qt->full());
    REQUIRE(qt->empty());
  }

  SECTION("4") {
    std::string str{ "Hello World!" };
    std::array<char, 32> out{};

    REQUIRE(dq.push(str.c_str(), str.size()) == DatagramQueueError::kNone);
    size_t len{ out.size() };
    REQUIRE(dq.pop(out.data(), len) == DatagramQueueError::kNone);
    REQUIRE(len == str.size());
    for (size_t i{}; i < str.size(); i++) {
      REQUIRE(str[i] == out[i]);
    }

    REQUIRE(dq.empty());
    len = out.size();
    REQUIRE(dq.pop(out.data(), len) == DatagramQueueError::kEmpty);

    for (char i{}; i < 10; i++) {
      REQUIRE(dq.push(&i, 1) == DatagramQueueError::kNone);
    }

    for (char i{}; i < 10; i++) {
      char c{};
      size_t len{ 1 };
      REQUIRE(dq.pop(&c, len) == DatagramQueueError::kNone);
      REQUIRE(c == i);
    }
  }

  SECTION("5") {
    const std::array<uint8_t, 32> buf{0xA1, 0xA2, 0xA3, 0xA4, 0x05};
    std::array<uint8_t, 32> out{};
    DatagramBitQueueCount count{};

    REQUIRE(dbq.push(buf.data(), 5, 4) == DatagramQueueError::kNone);
    REQUIRE(dbq.pop(out.data(), out.size(), count) == DatagramQueueError::kNone);

    REQUIRE(count.bytes == 5);
    REQUIRE(count.bits == 4);

    REQUIRE(std::memcmp(buf.data(), out.data(), count.bytes) == 0);
  }
}
