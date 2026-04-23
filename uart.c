/*
 * uart.c
 *
 * Simulated UART Driver — Implementation
 * Day 7 Synthesis Project — 14-Day Embedded C Refresher
 *
 * Eric Johnson — Real-Time Embedded Systems Concepts Inc.
 * Orlando, FL — April 2026
 *
 * Description:
 *   Complete implementation of a simulated UART peripheral driver.
 *   Combines ring buffer, register-level bit manipulation, and
 *   driver state management into a single cohesive module.
 *   All patterns mirror real embedded firmware practice.
 */

#include "uart.h"

/* ── Ring buffer helpers (private to this file) ─────────────────
 * Static functions are invisible outside uart.c.
 * This enforces encapsulation -- the application layer cannot
 * call these directly, only through the public driver API.
 * ─────────────────────────────────────────────────────────────*/

static int tx_full(TxBuffer_t *tx) {
    return ((tx->head - tx->tail) == TX_BUFFER_SIZE);
}

static int tx_empty(TxBuffer_t *tx) {
    return (tx->head == tx->tail);
}

static int tx_write(TxBuffer_t *tx, uint8_t byte) {
    if (tx_full(tx)) return 0;
    tx->data[tx->head % TX_BUFFER_SIZE] = byte;
    tx->head++;
    return 1;
}

static int tx_read(TxBuffer_t *tx, uint8_t *out) {
    if (tx_empty(tx)) return 0;
    *out = tx->data[tx->tail % TX_BUFFER_SIZE];
    tx->tail++;
    return 1;
}

/* ── uart_init() ────────────────────────────────────────────────
 * Initialize the UART driver.
 * Clears all registers, initializes the ring buffer, stores the
 * baud rate, configures the control register, and marks the
 * driver ready. Must be called before any other driver function.
 * ─────────────────────────────────────────────────────────────*/
void uart_init(UART_Handle_t *uart, uint32_t baud) {
    /* clear all registers */
    uart->regs.CR  = 0;
    uart->regs.SR  = 0;
    uart->regs.DR  = 0;
    uart->regs.BRR = 0;

    /* initialize ring buffer */
    uart->tx.head = 0;
    uart->tx.tail = 0;

    /* store baud rate */
    uart->baud = baud;

    /* configure control register */
    SET_BIT(uart->regs.CR, UART_CR_EN);    /* enable UART */
    SET_BIT(uart->regs.CR, UART_CR_TXE);   /* enable TX   */
    SET_BIT(uart->regs.CR, UART_CR_RXE);   /* enable RX   */

    /* set baud rate register */
    uart->regs.BRR = baud;

    /* mark driver ready */
    uart->initialized = 1;

    printf("[UART] Initialized at %u baud\n", baud);
    printf("[UART] CR  = 0x%08X\n", uart->regs.CR);
    printf("[UART] BRR = 0x%08X\n", uart->regs.BRR);
}

/* ── uart_send_byte() ───────────────────────────────────────────
 * Send one byte through the UART driver.
 * Guards against uninitialized use and TX buffer overflow.
 * Writes byte to the ring buffer then loads the DR register
 * to simulate hardware transmission.
 * Returns 1 on success, 0 on failure.
 * ─────────────────────────────────────────────────────────────*/
int uart_send_byte(UART_Handle_t *uart, uint8_t byte) {
    if (!uart->initialized) {
        printf("[UART] ERROR: not initialized\n");
        return 0;
    }

    /* check TX buffer full */
    if (tx_full(&uart->tx)) {
        SET_BIT(uart->regs.SR, UART_SR_TXF);
        printf("[UART] TX buffer full -- byte 0x%02X dropped\n", byte);
        return 0;
    }

    /* write to ring buffer */
    tx_write(&uart->tx, byte);

    /* simulate hardware: load DR and transmit */
    uart->regs.DR = byte;
    printf("[UART] TX: 0x%02X  '%c'\n", byte,
           (byte >= 32 && byte < 127) ? byte : '.');

    return 1;
}

/* ── uart_receive_byte() ────────────────────────────────────────
 * Receive one byte from the UART driver.
 * Simulates incoming data via the DR register.
 * Sets RX empty flag when no data is available.
 * Returns 1 on success, 0 if no data available.
 * ─────────────────────────────────────────────────────────────*/
int uart_receive_byte(UART_Handle_t *uart, uint8_t *out) {
    if (!uart->initialized) {
        printf("[UART] ERROR: not initialized\n");
        return 0;
    }

    /* simulate: DR holds the last received byte */
    if (uart->regs.DR == 0) {
        SET_BIT(uart->regs.SR, UART_SR_RXE);
        printf("[UART] RX: no data available\n");
        return 0;
    }

    *out = (uint8_t)uart->regs.DR;
    printf("[UART] RX: 0x%02X  '%c'\n", *out,
           (*out >= 32 && *out < 127) ? *out : '.');

    /* clear DR after read */
    uart->regs.DR = 0;
    return 1;
}

/* ── uart_get_status() ──────────────────────────────────────────
 * Read and return the current status register value.
 * ─────────────────────────────────────────────────────────────*/
uint32_t uart_get_status(UART_Handle_t *uart) {
    printf("[UART] SR = 0x%08X\n", uart->regs.SR);
    return uart->regs.SR;
}

/* ── uart_deinit() ──────────────────────────────────────────────
 * Shut down the UART driver.
 * Clears all control bits, zeroes all registers, and marks
 * the driver uninitialized. Any subsequent send/receive calls
 * will be rejected with an error message.
 * ─────────────────────────────────────────────────────────────*/
void uart_deinit(UART_Handle_t *uart) {
    CLEAR_BIT(uart->regs.CR, UART_CR_EN);
    CLEAR_BIT(uart->regs.CR, UART_CR_TXE);
    CLEAR_BIT(uart->regs.CR, UART_CR_RXE);
    uart->regs.SR  = 0;
    uart->regs.DR  = 0;
    uart->regs.BRR = 0;
    uart->initialized = 0;
    printf("[UART] Deinitialized\n");
}
