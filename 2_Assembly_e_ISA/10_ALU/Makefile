# Simula o circuito: mingw32-make (Windows) ou make (Linux)
# Precisa do Icarus Verilog no PATH

BUILD = build
SOURCES = alu.sv alu_tb.sv

all: $(BUILD)/alu.vvp
	vvp $<

$(BUILD)/alu.vvp: $(SOURCES) | $(BUILD)
	iverilog -g2012 -Wall -o $@ $(SOURCES)

$(BUILD):
	mkdir $(BUILD)

.PHONY: all
