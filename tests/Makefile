default: build

tty:
	sudo screen /dev/ttyUSB0 9600

build:
	avr-gcc -I../include/ -Os -DF_CPU=16000000UL -mmcu=atmega328p -o dest/gpio.elf gpio.c

hex: build
	avr-objcopy -O ihex -R .eeprom dest/gpio.elf dest/gpio.hex

flash: hex
	sudo avrdude -F -V -c arduino -p ATMEGA328P -P /dev/ttyUSB0 -b 57600 -U flash:w:dest/gpio.hex

clean:
	rm dest/*

