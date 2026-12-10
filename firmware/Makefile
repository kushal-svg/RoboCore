CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

TARGET = build/robocore

CFLAGS = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft \
         -Wall -Wextra -O2 -g -ffreestanding \
         -ffunction-sections -fdata-sections \
         -Iinclude

LDFLAGS = -T linker.ld -nostdlib \
          -Wl,--gc-sections

SOURCES = src/main.c src/uart.c src/startup.S

all: $(TARGET).elf $(TARGET).bin

$(TARGET).elf: $(SOURCES) linker.ld include/uart.h include/tm4c123.h
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf build

.PHONY: all clean