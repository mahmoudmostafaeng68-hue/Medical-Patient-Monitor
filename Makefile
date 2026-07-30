MCU       = atmega32
F_CPU     = 8000000UL
TARGET    = monitor

# البحث التلقائي عن ملفات الـ C في المجلدات الفرعية
vpath %.c src mcal hal lib

SRC       = main.c vitals.c alarm_mgr.c annunciator.c hr_capture.c trends.c menu.c monitor_fsm.c console.c dio.c adc.c timer.c icu.c exti.c spi.c i2c.c usart.c lcd_i2c.c eeprom_spi.c panel.c ring_buffer.c

OBJS      = $(addprefix build/, $(SRC:.c=.o))

CC        = avr-gcc
OBJCOPY   = avr-objcopy
SIZE      = avr-size

CFLAGS    = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=c99 -Isrc -Imcal -Ihal -Ilib

all: $(TARGET).hex

build/%.o: %.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(CC) $(CFLAGS) -Wl,-gc-sections -o $@ $^
	$(SIZE) $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

clean:
	rm -rf build $(TARGET).elf $(TARGET).hex $(TARGET).map

.PHONY: all clean