#include "tipo_std_c.h"
#include "stc8h.h"
#include "uart.h"

#define BOTON P3_2 // Pin del botón (GND al presionar)

volatile u16 desbordamientos = 0;
volatile u32 tiempo_total_us = 0;

// Interrupción de desbordamiento del Timer 0 (Vector 1)
void timer0_isr(void) __interrupt(1)
{
    desbordamientos++;
}

void timer0_init_modo1(void)
{
    // TMOD: Timer 0 en Modo 1 (16 bits no recargable)
    TMOD &= ~0x0F; 
    TMOD |= 0x01;  

    // Modo 12T en AUXR (T0x12 = 0)
    AUXR &= ~(1 << 7);

    // Inicializar registros en 0
    TH0 = 0x00;
    TL0 = 0x00;

    ET0 = 1; // Interrupción Timer 0
    EA  = 1; // Interrupción global
}

u32 medir_tiempo_presionado(void)
{
    u16 conteo_final = 0;
    
    // Esperar a que se presione el botón (activo en LOW)
    while (BOTON == 1);

    // 1. Resetear contadores y registros
    TR0 = 0;            // Detener timer
    TH0 = 0x00;         // Carga manual inicial
    TL0 = 0x00;
    desbordamientos = 0;
    TR0 = 1;            // Iniciar conteo

    // 2. Esperar a que se suelte el botón
    while (BOTON == 0);

    // 3. Detener el timer inmediatamente al soltar
    TR0 = 0;

    // 4. Leer el valor final del registro de 16 bits
    conteo_final = ((u16)TH0 << 8) | TL0;

    // 5. Calcular tiempo en us (A 24MHz en 12T, 1 conteo = 0.5 us)
    tiempo_total_us = ((u32)desbordamientos * 65536UL + conteo_final) / 2;

    return tiempo_total_us; 
}

void main(void)
{
    // --- Configuración E/S ---
    // P3.2 en modo CUASIBIDIRECCIONAL (Pull-up débil interno)
    P3M1 &= ~(1 << 2);
    P3M0 &= ~(1 << 2);

    // Inicializar periféricos
    timer0_init_modo1();
    uart1_inicializar(); // Configura UART1 a 9600bps con Timer 2[cite: 5]

    uart1_enviar_str("\r\n=== MEDIDOR DE TIEMPO DE PULSACION (Timer 0 Modo 1) ===\r\n");

    while (1) {
        u32 duracion_us = medir_tiempo_presionado();
        
        // Convertir a milisegundos para presentación limpia
        u32 duracion_ms = duracion_us / 1000;

        // Telemetría UART
        uart1_enviar_str("Tiempo: ");
        uart1_enviar_uint32(duracion_us);
        uart1_enviar_str(" us (");
        uart1_enviar_uint32(duracion_ms);
        uart1_enviar_str(" ms)\r\n");
    }
}