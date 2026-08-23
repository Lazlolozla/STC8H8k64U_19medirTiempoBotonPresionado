// macros.h - Macros genéricas de manipulación de bits
#ifndef MACROS_H
#define MACROS_H

// Manipulación de bits segura y eficiente para SDCC
#define BIT_SET(reg, bit)      ((reg) |= (1U << (bit)))
#define BIT_CLEAR(reg, bit)    ((reg) &= ~(1U << (bit)))
#define BIT_TOGGLE(reg, bit)   ((reg) ^= (1U << (bit)))
#define BIT_READ(reg, bit)     (((reg) >> (bit)) & 0x01U)

// Utilidad para evitar warnings de variables no usadas
#define UNUSED(x) (void)(x)

#endif
