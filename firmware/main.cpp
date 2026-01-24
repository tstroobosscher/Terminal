#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <string.h>

#include "uart.h"
#include "queue.h"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

/* clang-format off */
const char key_0_code[] = {
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x10, 0x00, 0x00, 0x20, 0x01, 0x00, 0x00, 0x00,
  0x00, 0x04,
};
/* clang-format on */

static volatile unsigned int bits{};

static size_t bytes{};
static char frame[128]{};

static DatagramBitQueue<512> rxdbq{};

/* rising clock edge */
static volatile int pulses{};
static volatile bool edge_detected{};

ISR(INT0_vect) {
  edge_detected = true;
}

ISR(TIMER1_CAPT_vect) {
  TCNT1 = 0;

  if (bytes < ARRAY_SIZE(frame)) {
    frame[bytes] >>= 1;

    if (edge_detected)
      frame[bytes] |= 0x80;

    if (++bits == 8) {
      bytes++;
      bits = 0;
    }
  }

  edge_detected = false;
  ++pulses;
}

// ISR(TIMER1_COMPA_vect) {
//   if (bytes == ARRAY_SIZE(frame))
//     return;

//   frame[bytes] >>= 1;

//   if (PIND & (1 << PIND3))
//     frame[bytes] |= 0x80;

//   if (++bits == 8) {
//     bytes++;
//     bits = 0;
//   }
// }

/* expiration */
ISR(TIMER1_COMPB_vect) {
  if (pulses == 0)
    return;

  rxdbq.push(frame, bytes, bits);
  pulses = 0;
  bytes = 0;
  bits = 0;
  edge_detected = false;
}

static FILE _stdio{};

#define trap(...)        \
  do {                   \
    printf(__VA_ARGS__); \
    while (true)         \
      ;                  \
  } while (0)

const char heartbeat[]{ 0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
const char idle[]{ 0x00, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00 };

int main() {
  sei();

  uart::init(&_stdio, 38400);

  stdout = &_stdio;
  stdin = &_stdio;

  // PORTD |= (1 << PORTD3);
  // DDRB |= (1 << DDB5);
  // PORTB |= (1 << PORTB5);

  TCCR1B |= (1 << ICNC1) | (1 << ICES1) | (0 << CS12) | (1 << CS11) |
            (0 << CS10);
  OCR1A = 15; /* 5us */
  OCR1B = 4000; /* 2ms */
  TIMSK1 |= (1 << ICIE1) | /*(1 << OCIE1A) | */ (1 << OCIE1B);

  EICRA |= (1 << ISC01 | 1 << ISC00);
  EIMSK |= (1 << INT0);

  printf("starting main loop\n");

  while (1) {
    int c{};

    while ((c = getchar()) != EOF) {
      putchar(c);
    }

    while (true) {
      DatagramBitQueueCount count{};
      char buf[128]{};

      DatagramQueueError err{ rxdbq.pop(buf, ARRAY_SIZE(buf), count )};
      if (err != DatagramQueueError::kNone) {
        switch (err) {
        case DatagramQueueError::kEmpty:
        case DatagramQueueError::kInsufficientData:
          break;
        default:
          printf("dgram err: %s\n", DatagramQueueBase::getErrorString(err));
          break;
        }

        break;
      }

      if (count.bytes == ARRAY_SIZE(heartbeat) &&
          count.bits == 0U &&
          !memcmp(buf, heartbeat, count.bytes)) {
        continue;
      } else if (count.bytes == ARRAY_SIZE(idle) &&
                 count.bits == 0U &&
                 !memcmp(buf, idle, count.bytes)) {
        continue;
      }

      for (size_t i{}; i < count.bytes; i++) {
        if (i) {
          printf(" ");
        }
        printf("%02x", buf[i]);
        if (i && ((i & 0x7) == 0x7)) {
          printf(",");
        }
      }
      printf(" : %02x\n", count.bits);
    }
  }

  return 0;
}
