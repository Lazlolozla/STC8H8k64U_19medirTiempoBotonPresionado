// uart.h - API para UART1
#ifndef UART_H
#define UART_H

#include "tipo_std_c.h"

// Constantes de configuración para 9600 baudios @ 24MHz
#define UART_BAUD_T2H  0xFD
#define UART_BAUD_T2L  0x8F

// Prototipos de funciones
void uart1_inicializar(void);
void uart1_enviar_byte(u8 dato);
void uart1_enviar_str(const u8 *str);
void uart1_enviar_uint16(u16 num);
void uart1_enviar_int16(i16 num);
u8   uart1_dato_disponible(void);
u8   uart1_recibir_byte(void);
void uart1_limpiar_buffer(void);
void uart1_enviar_uint32(u32 num);

#endif
