/*
 * uart.h
 *
 * Simulated UART Driver — Header File
 * Day 7 Synthesis Project — 14-Day Embedded C Refresher
 *
 * Eric Johnson — Real-Time Embedded Systems Concepts Inc.
 * Orlando, FL — April 2026
 *
 * Description:
 *   Register definitions, data structures, macros, and function
 *   prototypes for a simulated UART peripheral driver.
 *   Models the register layout of a real ARM Cortex-M UART block.
 *   Runs on any host PC with no hardware required.
 */

#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdio.h>

/* ── Register bit definitions ───────────────────────────────────
 * These constants define which bit position controls each
 * UART function inside the Control and Status registers.
 * Named constants prevent magic numbers in the driver code.
 * ─────────────────────────────────────────────────────────────*/
#define UART_CR_EN      0   /* Control register: UART enable      */
#define UART_CR_TXE     1   /* Control register: TX enable        */
#define UART_CR_RXE     2   /* Control register: RX enable        */
#define UART_SR_TXF     0   /* Status register:  TX FIFO full     */
#define UART_SR_RXE     1   /* Status register:  RX empty         */
#define UART_SR_ERR     2   /* Status register:  error flag       */

/* ── Register manipulation macros ──────────────────────────────
 * Standard embedded C bit manipulation macros.
 * Every parameter and the whole expression is parenthesized
 * to prevent operator precedence bugs on macro expansion.
 * ─────────────────────────────────────────────────────────────*/
#define SET_BIT(r,b)    ((r) |=  (1U << (b)))
#define CLEAR_BIT(r,b)  ((r) &= ~(1U << (b)))
#define READ_BIT(r,b)   (((r) >> (b)) & 1U)

/* ── TX ring buffer ─────────────────────────────────────────────
 * Circular FIFO buffer used as the TX queue inside the driver.
 * head and tail are volatile because in real hardware they would
 * be shared between the ISR (writes head) and main (reads tail).
 * ─────────────────────────────────────────────────────────────*/
#define TX_BUFFER_SIZE  64

typedef struct {
    uint8_t           data[TX_BUFFER_SIZE];
    volatile uint32_t head;   /* ISR writes here   */
    volatile uint32_t tail;   /* main() reads here */
} TxBuffer_t;

/* ── UART register block ────────────────────────────────────────
 * Models the memory-mapped register layout of a real UART
 * peripheral such as the STM32 USART or ARM PL011.
 * All registers are volatile -- the hardware can change them
 * at any time without the compiler's knowledge.
 * ─────────────────────────────────────────────────────────────*/
typedef struct {
    volatile uint32_t CR;    /* Control register   */
    volatile uint32_t SR;    /* Status register    */
    volatile uint32_t DR;    /* Data register      */
    volatile uint32_t BRR;   /* Baud rate register */
} UART_TypeDef;

/* ── Driver handle ──────────────────────────────────────────────
 * Bundles the register block, TX buffer, configuration, and
 * state into a single structure. The caller owns one instance
 * per UART peripheral and passes a pointer to every driver call.
 * ─────────────────────────────────────────────────────────────*/
typedef struct {
    UART_TypeDef  regs;          /* simulated register block */
    TxBuffer_t    tx;            /* TX ring buffer           */
    uint32_t      baud;          /* configured baud rate     */
    int           initialized;   /* 1 = ready, 0 = not ready */
} UART_Handle_t;

/* ── Public function prototypes ─────────────────────────────────
 * These are the only functions the application layer calls.
 * The internal ring buffer helpers are static to uart.c and
 * are not visible outside the driver.
 * ─────────────────────────────────────────────────────────────*/
void     uart_init(UART_Handle_t *uart, uint32_t baud);
int      uart_send_byte(UART_Handle_t *uart, uint8_t byte);
int      uart_receive_byte(UART_Handle_t *uart, uint8_t *out);
uint32_t uart_get_status(UART_Handle_t *uart);
void     uart_deinit(UART_Handle_t *uart);

#endif /* UART_H */
