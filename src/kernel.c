#include "common.h"
#include "mini_uart.h"

void kernel_main() {
  uart_init();
  uart_send_string("Raspberry PI Bare Metalllllll!!!!\n");
  uart_send_string("\n\nDone\n");

  while (1) {
    uart_send(uart_recv());
  }

}
