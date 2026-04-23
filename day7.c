/*
 * day7.c
 *
 * Simulated UART Driver — Main Test
 * Day 7 Synthesis Project — 14-Day Embedded C Refresher
 *
 * Eric Johnson — Real-Time Embedded Systems Concepts Inc.
 * Orlando, FL — April 2026
 *
 * Build:
 *   gcc day7.c uart.c -o day7 -Wall -std=c11
 *
 * Description:
 *   Exercises the complete UART driver through seven tests:
 *   initialization, byte transmission, string transmission,
 *   byte reception, status register read, deinitialization,
 *   and post-deinit guard verification.
 */

#include <stdio.h>
#include "uart.h"

int main(void) {

    UART_Handle_t uart;

    /* ── Test 1: Initialize ── */
    printf("--- Test 1: Initialize ---\n");
    uart_init(&uart, 115200);

    /* ── Test 2: Send individual bytes ── */
    printf("\n--- Test 2: Send bytes ---\n");
    uart_send_byte(&uart, 'H');
    uart_send_byte(&uart, 'e');
    uart_send_byte(&uart, 'l');
    uart_send_byte(&uart, 'l');
    uart_send_byte(&uart, 'o');

    /* ── Test 3: Send a string byte by byte ── */
    printf("\n--- Test 3: Send string ---\n");
    const char *msg = "Eric Johnson Back in the Saddle!";
    while (*msg) {
        uart_send_byte(&uart, (uint8_t)*msg);
        msg++;
    }

    /* ── Test 4: Simulate receive ── */
    printf("\n--- Test 4: Receive byte ---\n");
    uart.regs.DR = 0x42;   /* simulate incoming byte in DR register */
    uint8_t received;
    uart_receive_byte(&uart, &received);

    /* ── Test 5: Get status register ── */
    printf("\n--- Test 5: Status register ---\n");
    uart_get_status(&uart);

    /* ── Test 6: Deinitialize ── */
    printf("\n--- Test 6: Deinitialize ---\n");
    uart_deinit(&uart);

    /* ── Test 7: Try to send after deinit ── */
    printf("\n--- Test 7: Send after deinit ---\n");
    uart_send_byte(&uart, 0xAB);   /* must be rejected */

    return 0;
}
