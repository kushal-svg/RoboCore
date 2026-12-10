import pathlib, struct, subprocess, sys
elf, binary = sys.argv[1:]
symbols = {line.split()[-1]: int(line.split()[0],16) for line in subprocess.check_output(['arm-none-eabi-nm',elf],text=True).splitlines() if len(line.split()) == 3}
data = pathlib.Path(binary).read_bytes()
assert struct.unpack_from('<I',data,0)[0] == 0x20008000
for offset, name in [(4,'Reset_Handler'),(0x3c,'SysTick_Handler'),(0x54,'UART0_Handler')]:
    actual = struct.unpack_from('<I',data,offset)[0]
    assert actual == symbols[name] | 1, (name,hex(actual),hex(symbols[name]))
    print(f'{name}: vector {offset:#04x} -> {actual:#010x} PASS')
