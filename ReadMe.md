Nucleus SE source files.

Here is all the example source code from the "RTOS Revealed" series on embedded.com and the book "Embedded RTOS Design: Insights and Implementation" by Colin Walls.

The file Quick Start.pdf provides full guidance.

----------
### In this FORK:

ATmega328P/QEMU port:
    make atmega328p
    make qemu-atmega328p

The demo and notes are in examples/atmega328p-qemu.

This demo builds the Nucleus SE sources for an ATmega328P and runs them on
QEMU's Arduino Uno machine. 

It uses the round-robin scheduler so the AVR
context switch is exercised on every task yield.

NUSE is very didactical and has a very simple-smart architecture; arrays instead of linked-lists: wise, given an 8-bit target.

#### Requirements

- `avr-gcc`
- `avr-objcopy`
- `avr-size`
- `qemu-system-avr`


#### Build

From the repository root:

```sh
make atmega328p
```

Or from ports/avr

```sh
make
```

#### Run On QEMU

From the repository root:

```sh
make qemu-atmega328p
```

<img width="422" height="456" alt="image" src="https://github.com/user-attachments/assets/474f2587-58f0-4ab7-8b6e-a183e2f11406" />


Exit QEMU with `Ctrl-C`.

#### Stack Sizing

The AVR context switch stores one saved stack pointer per task and saves all
32 AVR registers plus `SREG` on the task stack. Keep using the existing NUSE
convention: declare task stacks as `ADDR` arrays and set
`NUSE_Task_Stack_Size[]` to the number of `ADDR` entries.
