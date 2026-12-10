all: test synth
build:
	mkdir -p build
test: | build
	iverilog -g2012 -s tb_crc16 -o build/tb src/crc16.sv tb/tb_crc16.sv
	vvp build/tb
synth: | build
	yosys -Q -p 'read_verilog -sv src/crc16.sv; synth -top crc16; stat' > build/synth.log
	cat build/synth.log
.PHONY: all test synth
