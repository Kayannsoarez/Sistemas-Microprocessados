# Compila o lab: mingw32-make (Windows) ou make (Linux)
# Precisa do arm-none-eabi-gcc no PATH

NAME = pisca_led
BUILD = build
CC = arm-none-eabi-gcc

CPU = -mcpu=cortex-m0 -mthumb
LDFLAGS = $(CPU) -Tstm32f030f4.ld -nostdlib

all: $(BUILD)/$(NAME).elf

$(BUILD)/$(NAME).elf: $(BUILD)/blink.o stm32f030f4.ld
	$(CC) $(LDFLAGS) $< -o $@
	arm-none-eabi-objcopy -O binary $@ $(BUILD)/$(NAME).bin
	arm-none-eabi-size $@

$(BUILD)/%.o: %.s | $(BUILD)
	$(CC) $(CPU) -g -c $< -o $@

$(BUILD):
	mkdir $(BUILD)

.PHONY: all
