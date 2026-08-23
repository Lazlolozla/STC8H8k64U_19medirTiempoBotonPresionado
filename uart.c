// uart.c - UART1 @ 9600bps / 24MHz
#include "stc8h.h"
#include "tipo_std_c.h"
#include "macros.h"
#include "uart.h"

void uart1_inicializar(void) {
    // P3.1 TX Push-Pull, P3.0 RX Alta Impedancia
    P3M1 &= ~((1 << 0) | (1 << 1));
    P3M0 |= (1 << 1);
    P3M0 &= ~(1 << 0);

    // Timer2 como generador de baudios 9600 @ 24MHz
    T2H = 0xFD;
    T2L = 0x8F;
    AUXR |= (1 << 4); // T2R: Run Timer2
    AUXR |= (1 << 2); // T2CT: 1T mode
    AUXR |= (1 << 0); // S1ST2: Use T2 for UART1

    SCON = 0x50; // Modo 1, REN=1
    SCON &= ~SCON_TI;
    SCON &= ~SCON_RI;
}

void uart1_enviar_byte(u8 dato) {
    SBUF = dato;
    while (!(SCON & SCON_TI));
    SCON &= ~SCON_TI;
}

void uart1_enviar_str(const u8 *str) {
    while (*str) uart1_enviar_byte(*str++);
}

void uart1_enviar_uint16(u16 num) {
    u8 buf[5];
    u8 i = 0;
    if (num == 0) { uart1_enviar_byte('0'); return; }
    while (num > 0) { buf[i++] = (num % 10) + '0'; num /= 10; }
    while (i > 0) uart1_enviar_byte(buf[--i]);
}

void uart1_enviar_int16(i16 num) {
    if (num < 0) {
        uart1_enviar_byte('-');
        num = -num;
    }
    uart1_enviar_uint16((u16)num);
}

void uart1_enviar_uint32(u32 num) {
    u8 buf[10];
    u8 i = 0;
    if (num == 0) { uart1_enviar_byte('0'); return; }
    while (num > 0) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    while (i > 0) uart1_enviar_byte(buf[--i]);
}
