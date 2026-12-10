CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -Wall -Wextra -Werror -O2 -g -ffreestanding -ffunction-sections -fdata-sections -Iinclude
SOURCES = $(wildcard src/*.c) src/startup.S
HEADERS = $(wildcard include/*.h)
all: build/robocore.elf build/robocore.bin verify-vectors
build/robocore.elf: $(SOURCES) $(HEADERS) linker.ld
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -T linker.ld -nostdlib -Wl,--gc-sections -lgcc -o $@
	arm-none-eabi-size $@
build/robocore.bin: build/robocore.elf
	arm-none-eabi-objcopy -O binary $< $@
verify-vectors: build/robocore.bin
	python3 ../scripts/check_vectors.py build/robocore.elf build/robocore.bin
flash: all
	sudo openocd -f board/ti_ek-tm4c123gxl.cfg -c "program build/robocore.elf verify exit"
clean:
	rm -rf build
.PHONY: all clean flash verify-vectors
