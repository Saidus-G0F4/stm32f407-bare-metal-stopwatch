# Bare-Metal Stopwatch on STM32F407

A stopwatch shown on **four 7-segment displays**, controlled with **one push button**.

There are two versions:

| Folder | Time base | Display |
|---|---|---|
| [`v1-polling/`](v1-polling) | Main loop speed | `SS.cc` (seconds, hundredths) |
| [`v2-systick/`](v2-systick) | **SysTick interrupt every 1 ms** | `MM:SS` (minutes, seconds) |

Written in **C**, **without the STM32 HAL**: the GPIO driver writes directly to the microcontroller registers (`RCC->AHB1ENR`, `GPIOx->MODER`, `GPIOx->BSRR`, `GPIOx->IDR`).

University project (embedded interfaces course), built with **Keil µVision** for an **STM32F407VG**. For v2, the teacher gave the general idea and I wrote the code.

## How to use it

The user button (PA0) controls everything. In v1:

| Press | Action |
|---|---|
| 1st | Start |
| 2nd | Stop (the time stays on the display) |
| 3rd | Reset to `00.00` |

In v2, each press moves to the next state: display off → counting → pause → reset → display off.

## How it works

**Wiring**

| Pins | Role |
|---|---|
| PE0 – PE7 | Segments a–g and the decimal point (shared by the 4 displays, active low) |
| PE8 – PE11 | Select which display is on |
| PA0 | Push button |

**Multiplexing:** the 4 displays share the same segment pins. The code turns on one display at a time, writes its digit, waits a little, then moves to the next one. This is fast enough that the eye sees all 4 digits at the same time.

**v1 – state machine in the main loop:** `main.c` is a state machine with 6 states (waiting, running, button released, stopped, ...). Each state reads the button and moves to the next state, so one button is enough for start, stop and reset.

**v2 – everything in the SysTick interrupt:** SysTick is set to fire every 1 ms (`LOAD = 16000 - 1` at 16 MHz). At each interrupt the handler:
- shows the next digit (one display per millisecond, so each display is refreshed every 4 ms),
- reads the button every 100 ms and moves between the states `INACTIV`, `COUNT`, `PAUSE` and `RESET` (an `enum`),
- adds one second every 1000 interrupts when the stopwatch is counting.

The main loop is empty: the CPU only works in the interrupt.

**v1 counting:** the four digits are updated with modulo operations, without nested `if` blocks:

```c
cent_sec = (cent_sec + 1) % 10;
dm_sec  += (cent_sec == 0);  dm_sec %= 10;
...
```

## Code structure

| File | Layer | Content |
|---|---|---|
| `gpio.c`, `gpio.h` | Driver | Register-level GPIO functions: enable clock, set mode, set, reset, read, write |
| `v1-polling/display.c` | Middle layer | 7-segment patterns for 0–9 and the function that shows one digit on one display |
| `v2-systick/stopwatch.c` | Middle layer | Display, SysTick setup and the SysTick interrupt handler |
| `main.c` | Application | v1: pin setup and the state machine. v2: only init calls and an empty loop |

## What I learned

- Reading the reference manual to find the right registers
- Writing a small GPIO driver without any library
- Display multiplexing
- Splitting the code into layers (driver, middle layer, application)
- Using the SysTick timer and an interrupt handler as the time base

## What I would improve

- v1 counts with the main loop speed, so it is not precise. v2 fixes this with SysTick.
- In v2, the variables in `stopwatch.h` are `static`, so each `.c` file gets its own copy. They should be declared `extern` in the header and defined once in `stopwatch.c`, and the ones changed in the interrupt should be `volatile`.
- `gpio_read()` should not write to `IDR`. It should be `return (port->IDR >> pin) & 1;`
- `gpio_mod()` should clear the 2 mode bits before setting them, and the mode constants should be binary values (`0b10`, `0b11`).
- Add a debounce for the push button.
