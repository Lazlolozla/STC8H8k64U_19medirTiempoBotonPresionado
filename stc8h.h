// stc8h.h - Definiciones mínimas para lectura de pulsos en P3.2 y Timer 0
#ifndef STC8H_H
#define STC8H_H

#include "tipo_std_c.h"

// --- Puerto 3 ---
__sfr __at (0xB0) P3;
__sbit __at (0xB2) P3_2; // Pin del botón (P3.2)

// --- Registros de Configuración de E/S de Puerto 3 ---
__sfr __at (0xB1) P3M1;
__sfr __at (0xB2) P3M0;

// --- Timer 0 y Control de Sistema ---
__sfr __at (0x88) TCON;
__sfr __at (0x89) TMOD;
__sfr __at (0x8A) TL0;
__sfr __at (0x8C) TH0;
__sfr __at (0x8E) AUXR;

// Banderas de TCON
__sbit __at (0x8C) TR0; // Control de marcha de Timer 0 (TCON.4)
__sbit __at (0x8D) TF0; // Flag de desbordamiento de Timer 0 (TCON.5)

// --- Registros de Interrupción ---
__sfr __at (0xA8) IE;
__sbit __at (0xA9) ET0; // Habilitación interrupción Timer 0 (IE.1)
__sbit __at (0xAF) EA;  // Habilitación interrupción global (IE.7)


// --- UART1 ---
__sfr __at (0x98) SCON;
__sfr __at (0x99) SBUF;

// --- Timer2 (Baud Rate Generator) ---
__sfr __at (0xD6) T2H;
__sfr __at (0xD7) T2L;

// Máscaras UART CORREGIDAS (sin espacios en shift)
#define SCON_SM0    (1 << 7)
#define SCON_SM1    (1 << 6)
#define SCON_REN    (1 << 4)
#define SCON_TI     (1 << 1)
#define SCON_RI     (1 << 0)

#endif // STC8H_H
