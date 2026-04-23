# UART Driver Simulation

A complete simulated UART peripheral driver written in bare-metal C.

**Author:** Eric Johnson — Real-Time Embedded Systems Concepts Inc., Orlando, FL  
**GitHub:** [github.com/softwarepro123](https://github.com/softwarepro123)  
**Date:** April 2026

---

## What This Project Is

This project implements a complete UART driver in pure C — no hardware required. It runs on any host PC and simulates the register-level behavior of a real ARM Cortex-M UART peripheral such as the STM32 USART or ARM PL011.

The driver is a Day 7 synthesis project from a structured 14-day embedded C refresher challenge designed to re-activate expert-level embedded firmware skills after a career break.

---

## What It Simulates

A real embedded UART driver typically manages:

- A memory-mapped register block (Control, Status, Data, Baud Rate registers)
- A TX ring buffer to queue outgoing bytes
- Bit-level register manipulation via SET_BIT / CLEAR_BIT macros
- Initialization, transmission, reception, and shutdown sequences
- Guard checks to reject calls on an uninitialized peripheral

This simulation implements all of the above in software, printing register values and byte transmissions to stdout so the behavior is fully visible and verifiable without an oscilloscope or logic analyzer.

---

## Hardware This Models

The register layout and bit definitions are modeled after a generic ARM Cortex-M UART peripheral:

| Register | Purpose |
|----------|---------|
| CR | Control register — enable bits for UART, TX, RX |
| SR | Status register — TX full, RX empty, error flags |
| DR | Data register — byte currently being transmitted or received |
| BRR | Baud rate register — clock divisor for baud generation |

Target hardware for a real port of this driver: **Raspberry Pi Pico 2 (ARM Cortex-M33)**

---

## Design Patterns Demonstrated

| Pattern | Where Used |
|---------|-----------|
| Register-level bit manipulation | SET_BIT / CLEAR_BIT / READ_BIT macros in uart.h |
| Circular ring buffer with volatile head/tail | TxBuffer_t in uart.h, helpers in uart.c |
| Driver handle pattern | UART_Handle_t struct passed by pointer to every function |
| Initialization guard | uart->initialized checked at top of every driver function |
| Static encapsulation | Ring buffer helpers are static — invisible outside uart.c |
| Professional header file | Include guard, named constants, separated prototypes |

---

## File Structure

```
uart-driver-simulation/
├── uart.h      — register struct, bit definitions, macros, prototypes
├── uart.c      — driver implementation: init, send, receive, deinit
├── day7.c      — main test: exercises all seven driver functions
└── README.md   — this file
```

---

## How to Build and Run

```bash
gcc day7.c uart.c -o day7 -Wall -std=c11
./day7
```

Compiles cleanly with `-Wall` (all warnings enabled). In professional embedded work, warnings are treated as errors.

---

## Expected Output

```
--- Test 1: Initialize ---
[UART] Initialized at 115200 baud
[UART] CR  = 0x00000007
[UART] BRR = 0x0001C200

--- Test 2: Send bytes ---
[UART] TX: 0x48  'H'
[UART] TX: 0x65  'e'
[UART] TX: 0x6C  'l'
[UART] TX: 0x6C  'l'
[UART] TX: 0x6F  'o'

--- Test 3: Send string ---
[UART] TX: 0x45  'E'
[UART] TX: 0x72  'r'
[UART] TX: 0x69  'i'
[UART] TX: 0x63  'c'
...
[UART] TX: 0x21  '!'

--- Test 4: Receive byte ---
[UART] RX: 0x42  'B'

--- Test 5: Status register ---
[UART] SR = 0x00000000

--- Test 6: Deinitialize ---
[UART] Deinitialized

--- Test 7: Send after deinit ---
[UART] ERROR: not initialized
```

---

## About the Author

Eric Johnson is a veteran embedded systems engineer with 35+ years of experience spanning NASA Kennedy Space Center (Space Shuttle payload systems), US Navy nuclear submarine programs (Seawolf SSN-21), Raytheon, McFadden Systems, and defense contractors including Harris Corporation / L3Harris.

Currently returning to active embedded consulting through Real-Time Embedded Systems Concepts Inc., with a focus on embedded ML and edge AI deployment on ARM Cortex-M targets.

**Consulting focus:** Taking trained ML models and deploying them to resource-constrained ARM Cortex-M targets — handling memory layout, inference latency, and firmware integration.

---

## Attribution

> Code in this repository was developed with AI assistance (Claude by Anthropic) as a study and re-activation tool, then hand-typed into Eclipse CDT, compiled with `-Wall`, and debugged until all compiler output cleared and runtime output matched expectations. Every concept was worked through interactively — AI as a tutor, not a ghostwriter.

---

## License

MIT — feel free to learn from, fork, or reference.
