# Medidor de Tiempo de Pulsación con Timer 0 (STC8H8K64U)

Firmware embebido en C para el microcontrolador **STC8H8K64U** que mide la duración exacta en que un botón pulsador conectado a **P3.2** permanece presionado, enviando la telemetría a través del puerto serie **UART1**.

Desarrollado en entorno Linux con el compilador **SDCC** y programado usando `stcgal`.

---

## 📌 Características Técnicas

* **Medición en Modo 1 (16 bits no recargable):** Uso del Timer 0 como cronómetro de precisión sumado a un contador de desbordamientos por interrupción (`__interrupt(1)`).
* **Modo 12T a 24 MHz:** Cada paso de conteo equivale a exactamente $0.5\text{ µs}$ (resolución de tiempo).
* **Configuración Cuasibidireccional:** El pin `P3.2` se configura con pull-up interno. Aprovecha la alta capacidad del STC8H para **absorber corriente (*sinking*)** hacia GND al presionar el botón.
* **Telemetría UART1 Independiente:** Generación de baudrate fija a 9600 bps mediante el **Timer 2**, evitando conflictos con el cronómetro.

---

## 🛠️ Esquema Eléctrico Simplicado

STC8H8K64U
     +----------+
     |      P3.2|-----[ Botón Pulsador ]----- GND
     |          |
     |      P3.1|-----> TXD (A convertidor USB-UART)
     |      P3.0|<----- RXD
     +----------+

     ---

## 🚀 Compilación y Despliegue

```bash
# Compilar el proyecto con Makefile
make

# Flashear el chip vía stcgal
make flash

# Monitorear la salida UART a 9600 baudios
picocom -b 9600 /dev/ttyUSB0

