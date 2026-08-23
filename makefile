# ============================================
# Makefile Plano - Detector Oscuridad STC8H8K64U
# Todo en un solo directorio: 17detectorOscuridadSimpleTimer0
# ============================================

# --- Configuración ---
TARGET   = 19medirTiempoBotonPresionado
MCU      = stc8g        # Protocolo correcto para STC8H8K64U
FOSC     = 24000        # 24MHz en kHz
BAUD     = 19200        # Baud rate de programación
PORT     = /dev/ttyUSB0

# --- Herramientas ---
CC       = sdcc
STCGAL   = stcgal
RM       = rm -f

# --- Archivos (todo en carpeta actual) ---
SRCS     = $(wildcard *.c)
OBJS     = $(SRCS:.c=.rel)

# --- Flags SDCC ---
# -mmcs51: Arquitectura base 8051
# --opt-code-size: Optimiza para Flash
# -DFOSC: Pasa frecuencia a código C
CFLAGS   = -mmcs51 --std-c11 --opt-code-size -DFOSC=$(FOSC)

# --- Reglas ---
.PHONY: all clean flash help

all: $(TARGET).ihx
	@echo "✅ Compilación exitosa: $(TARGET).ihx"

# Enlazar .rel -> .ihx
$(TARGET).ihx: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compilar .c -> .rel
%.rel: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Programar con stcgal
flash: all
	@echo "🔌 Flasheando $(MCU) @ $(BAUD) baud en $(PORT)..."
	$(STCGAL) -p $(PORT) -P $(MCU) -b $(BAUD) $(TARGET).ihx

# Limpieza (solo archivos generados por SDCC/stcgal)
clean:
	$(RM) *.rel *.lst *.sym *.asm *.lk *.map *.rst *.ihx *.mem
	@echo "🧹 Limpieza terminada"

help:
	@echo "========================================="
	@echo " make          - Compilar"
	@echo " make flash    - Compilar + Programar (stc8g/19200)"
	@echo " make clean    - Limpiar archivos generados"
	@echo " make flash PORT=/dev/ttyACM0 BAUD=115200"
	@echo "========================================="
