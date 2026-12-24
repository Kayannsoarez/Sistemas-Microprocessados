# Compila o lab: mingw32-make (Windows) ou make (Linux)
# Precisa do arm-none-eabi-gcc no PATH

NAME = c_x_assembly
CC = arm-none-eabi-gcc

# Nível de otimização do C. Para comparar: mingw32-make OPT=-O0
OPT = -Os

# Uma pasta para cada nível: build-Os, build-O0...
BUILD = build$(OPT)

SOURCES = main.c sum_c.c sum_asm.s system_stm32f0xx.c startup_stm32f030x6.s
OBJECTS = $(addprefix $(BUILD)/,$(addsuffix .o,$(basename $(SOURCES))))
VPATH = st

CPU = -mcpu=cortex-m0 -mthumb
CFLAGS = $(CPU) $(OPT) -g -Wall -Wextra -ffunction-sections -fdata-sections -DSTM32F030x6 -Ist
LDFLAGS = $(CPU) -Tstm32f030f4.ld -nostartfiles -Wl,--gc-sections --specs=nano.specs

all: $(BUILD)/$(NAME).elf

$(BUILD)/$(NAME).elf: $(OBJECTS) stm32f030f4.ld
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@
	arm-none-eabi-objcopy -O binary $@ $(BUILD)/$(NAME).bin
	arm-none-eabi-size $@

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s | $(BUILD)
	$(CC) $(CPU) -g -c $< -o $@

$(BUILD):
	mkdir $(BUILD)

.PHONY: all
