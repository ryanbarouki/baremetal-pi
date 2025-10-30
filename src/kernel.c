#include "common.h"
#include "mini_uart.h"
#include "printf.h"

void putc(void *p, char c) {
  if (c == '\n') {
    uart_send('\r');
  }
  uart_send(c);
}

// Defined in utils.S
u32 get_el();

void kernel_main() {
  uart_init();
  init_printf(0, putc);

  printf("\nRaspberry PI 3B+ Bare Metal Baby!\n");
  printf("\nException Level: %d", get_el());
  printf("\n\nDone\n");

  while (1) {
    char c = uart_recv(); 
    uart_send(c);
    if (c == '\r') {
      uart_send('\n');
    }
  }

}
