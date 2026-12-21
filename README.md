# Bare-Metal Stopwatch on STM32F407

A stopwatch shown on **four 7-segment displays**, controlled with **one push button**.

Written in **C**, **without the STM32 HAL**: the GPIO driver writes directly to the microcontroller registers (`RCC->AHB1ENR`, `GPIOx->MODER`, `GPIOx->BSRR`, `GPIOx->IDR`).

University project (embedded interfaces course), built with **Keil µVision** for an **STM32F407VG**.

## How to use it

The display shows `SS.cc` (seconds and hundredths of a second). The user button (PA0) controls everything:

| Press | Action |
|---|---|
| 1st | Start |
| 2nd | Stop (the time stays on the display) |
| 3rd | Reset to `00.00` |

## How it works

**Wiring**

| Pins | Role |
|---|---|
| PE0 – PE7 | Segments a–g and the decimal point (shared by the 4 displays, active low) |
| PE8 – PE11 | Select which display is on |
| PA0 | Push button |

**Multiplexing:** the 4 displays share the same segment pins. The code turns on one display at a time, writes its digit, waits a little, then moves to the next one. This is fast enough that the eye sees all 4 digits at the same time.

**State machine:** `main.c` is a state machine with 6 states (waiting, running, button released, stopped, ...). Each state reads the button and moves to the next state, so one button is enough for start, stop and reset.

**Counting:** the four digits are updated with modulo operations, without nested `if` blocks:

```c
cent_sec = (cent_sec + 1) % 10;
dm_sec  += (cent_sec == 0);  dm_sec %= 10;
...
```

## Code structure

| File | Layer | Content |
|---|---|---|
| `src/gpio.c`, `src/gpio.h` | Driver | Register-level GPIO functions: enable clock, set mode, set, reset, read |
| `src/display.c`, `src/display.h` | Middle layer | 7-segment patterns for 0–9 and the function that shows one digit on one display |
| `src/main.c` | Application | Pin setup and the stopwatch state machine |

## What I learned

- Reading the reference manual to find the right registers
- Writing a small GPIO driver without any library
- Display multiplexing
- Splitting the code into layers (driver, middle layer, application)

## What I would improve

- Use a hardware timer (SysTick or TIMx) for the time base. Today the speed of the counter depends on the speed of the main loop.
- `gpio_read()` should not write to `IDR`. It should be `return (port->IDR >> pin) & 1;`
- `gpio_mod()` should clear the 2 mode bits before setting them, and the mode constants should be binary values (`0b10`, `0b11`).
- Add a debounce for the push button.
