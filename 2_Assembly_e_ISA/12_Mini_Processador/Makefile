# Simula o circuito: mingw32-make (Windows) ou make (Linux)
# Precisa do Icarus Verilog no PATH
# O alvo program também precisa do arm-none-eabi-gcc

BUILD = build
SOURCES = alu.sv register_file.sv control_unit.sv cpu.sv cpu_tb.sv

all: $(BUILD)/cpu.vvp
	vvp $<

$(BUILD)/cpu.vvp: $(SOURCES) | $(BUILD)
	iverilog -g2012 -Wall -o $@ $(SOURCES)

$(BUILD):
	mkdir $(BUILD)

# Monta o programa de novo, se fibonacci.s mudar
program: | $(BUILD)
	arm-none-eabi-gcc -mcpu=cortex-m0 -mthumb -c fibonacci.s -o $(BUILD)/fibonacci.o
	arm-none-eabi-objcopy -O verilog --verilog-data-width=2 $(BUILD)/fibonacci.o fibonacci.hex

.PHONY: all program
