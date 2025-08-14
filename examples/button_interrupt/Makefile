PROJECT = button_interrupt

# === Configuration ===
MCU	= atmega328p
F_CPU	= 16000000UL
CC      = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude

PORT	= /dev/ttyUSB0
BAUD	 = 57600
PROGRAMMER = arduino

# === Paths ===
SRC        = button_interrupt.c
DEST_DIR   = dest
TARGET     = $(DEST_DIR)/$(PROJECT)
HAL_PATH   = ../../include

CFLAGS     = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -I$(HAL_PATH) -O2
LDFLAGS    = 
HEX        = $(TARGET).hex
ELF        = $(TARGET).elf

# === Default Target ===
all: build

# === Build ELF ===
build:
	mkdir -p $(DEST_DIR)
	$(CC) $(CFLAGS) $(SRC) -o $(ELF)

# === Generate HEX ===
hex: build
	$(OBJCOPY) -O ihex -R .eeprom $(ELF) $(HEX)

# === Flash to MCU ===
flash: hex
	$(AVRDUDE) -F -V -c $(PROGRAMMER) -p ATMEGA328P -P $(PORT) -b $(BAUD) -U flash:w:$(HEX)

# === Show ELF size ===
size: build
	avr-size --format=avr --mcu=$(MCU) $(ELF)

# === Clean output ===
clean:
	rm -rf $(DEST_DIR)

