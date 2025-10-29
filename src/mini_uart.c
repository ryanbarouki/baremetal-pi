#include "mini_uart.h"
#include "gpio.h"
#include "peripherals/aux.h"
#include "peripherals/gpio.h"
#include "utils.h"

// Pins that we will use for transmit and receive
#define TXD 14
#define RXD 15

void uart_init() {
  gpio_pin_set_func(TXD, GFAlt5);
  gpio_pin_set_func(RXD, GFAlt5);

  gpio_pin_enable(TXD);
  gpio_pin_enable(RXD);

  // Setting aux register bits for mini UART
  REGS_AUX->enables = 1; // to set the mini UART
  REGS_AUX->mu_control = 0;
  REGS_AUX->mu_ier = 0;
  REGS_AUX->mu_lcr = 3; // puts it in 8 bit mode not 7 bit
  REGS_AUX->mu_mcr = 0;
  // system clock for Raspberry Pi 3 B+ = 400 MHz
  REGS_AUX->mu_baud_rate = 433; // baud_rate = system_clock_freq /
                                // 8*(mu_baud_rate + 1) = 400 Mhz / 8*(433+1)

  REGS_AUX->mu_control = 3; // Turn on transmitter and receiver
  // Just send some stuff
  uart_send('\r');
  uart_send('\n');
  uart_send('\n');
}

void uart_send(char c) {
  // bit '5' (zero counting) is what determines
  // if the UART can accept any bits
  // so we wait for this bit to be set
  while (!(REGS_AUX->mu_lsr & 0x20));

  REGS_AUX->mu_io = c;
}

char uart_recv() {
  // bit '0' is set if the receive FIFO holds at least 1 symbol
  while (!(REGS_AUX->mu_lsr & 1));

  // mu_io is 32 bit so we and with 8 bits of 1s to get the LS 8 bit char
  return REGS_AUX->mu_io & 0xFF;
}

void uart_send_string(char *str) {
  // Convenient for sending strings
  // if you send \n it will also send \r first
  while (*str) {
    if (*str == '\n') {
      uart_send('\r');
    }

    uart_send(*str);
    str++;
  }
}
