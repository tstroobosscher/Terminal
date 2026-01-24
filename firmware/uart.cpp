#include <avr/interrupt.h>

#include "queue.h"
#include "uart.h"

namespace uart {

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

#if !defined(F_CPU)
#error "F_CPU not defined"
#endif

#define F_TIMER0 ((F_CPU) / 1024)
#define M_UBRR(baud) (F_CPU / 16 / (baud) - 1)

static Queue<char, 512> rxq{};
static Queue<char, 512> txq{};

static int _putc(char c, FILE *stream) {
  if (c == '\n') {
    txq.push('\r');
  }

  txq.push(c);
  UCSR0B |= (1 << UDRIE0);
  return 0;
}

static int _getc(FILE *stream) {
  char tmp{};

  if (!rxq.pop(tmp)) {
    return EOF;
  }

  return tmp;
}

ISR(USART_RX_vect) {
  rxq.push(UDR0);
}

ISR(USART_UDRE_vect) {
  char tmp{};

  if (!txq.pop(tmp)) {
    UCSR0B &= ~(1 << UDRIE0);
  } else {
    UDR0 = tmp;
  }
}

void init(FILE *stream, unsigned int baud) {
  UCSR0C |= (1 << UCSZ00) | (1 << UCSZ01);
  UCSR0B |= (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
  UBRR0H = (M_UBRR(baud) >> 8);
  UBRR0L = (M_UBRR(baud) & 0xFF);

  fdev_setup_stream(stream, _putc, _getc, _FDEV_SETUP_RW);
}

} // namespace uart
