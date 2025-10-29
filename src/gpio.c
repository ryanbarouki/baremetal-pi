#include "gpio.h"
#include "peripherals/gpio.h"
#include "utils.h"

void gpio_pin_set_func(u8 pinNumber, GpioFunc func) {
  // Each of the 6 32bit GPIO function select registers is divided
  // into 3 bit sections that control the function select for each
  // of the 54 pins
  // e.g. reg = (000)(101)(110)...(110)(xx) last two bits are reserved
  //              ^    ^ for pin 1
  //              |_ function select for pin 0
  // hence bit start is given by
  u8 bitStart = (pinNumber * 3) % 30;
  u8 reg = pinNumber / 10;

  u32 selector = REGS_GPIO->func_select[reg];
  selector &= ~(0b111 << bitStart);
  selector |= (func << bitStart);

  REGS_GPIO->func_select[reg] = selector;
}

void gpio_pin_enable(u8 pinNumber) {
  // GPIO pull up/ pull down steps clock registers (page 101 of Data Sheet)
  REGS_GPIO->pupd_enable = 0;
  delay(150);
  // only two clocks and 1 bit per pin so we just need 
  // either 0 or 1 and to shift 1 to the required bit
  REGS_GPIO->pupd_enable_clocks[pinNumber / 32] = 1 << (pinNumber % 32);
  delay(150);
  REGS_GPIO->pupd_enable = 0;
  REGS_GPIO->pupd_enable_clocks[pinNumber / 32] = 0;
}
