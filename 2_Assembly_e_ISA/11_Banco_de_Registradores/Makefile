# Simula o circuito: mingw32-make (Windows) ou make (Linux)
# Precisa do Icarus Verilog no PATH

BUILD = build
SOURCES = register_file.sv register_file_tb.sv

all: $(BUILD)/register_file.vvp
	vvp $<

$(BUILD)/register_file.vvp: $(SOURCES) | $(BUILD)
	iverilog -g2012 -Wall -o $@ $(SOURCES)

$(BUILD):
	mkdir $(BUILD)

.PHONY: all
