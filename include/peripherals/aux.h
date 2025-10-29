#pragma once

#include "common.h"
#include "peripherals/base.h"

// See BCM2835/BCM2837 ARM Peripherals data sheet
// Section 2.1
// These are the continguous "registers" in memory for the Mini Uart
struct AuxRegs {
  reg32 irq_status;
  reg32 enables;
  reg32 reserved[14];
  reg32 mu_io;
  reg32 mu_ier;
  reg32 mu_iir;
  reg32 mu_lcr;
  reg32 mu_mcr;
  reg32 mu_lsr;
  reg32 mu_msr;
  reg32 mu_scratch;
  reg32 mu_control;
  reg32 mu_status;
  reg32 mu_baud_rate;
};

// Get pointer to the base of the registers and cast it to this struct
#define REGS_AUX ((struct AuxRegs *)(PBASE + 0x00215000))
