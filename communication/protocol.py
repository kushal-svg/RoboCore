"""RoboCore wire format, shared by the host and the MCU."""
import struct
import time

STEP, STOP, STATUS, ARM, RESPONSE = 1, 2, 3, 4, 0x81
TIMING = 5
ARMED, TIMEOUT, STOPPED, RX_ERROR = 1, 2, 4, 8
SYNC = b'\xaa\x55'
SIZE = 14

def crc16(data):
    crc = 0xffff
    for byte in data:
        crc ^= byte
        for _ in range(8):
            crc = (crc >> 1) ^ (0xa001 if crc & 1 else 0)
    return crc

def encode(kind, seq, values=(0, 0, 0, 0)):
    body = struct.pack('<BB4h', kind, seq, *values)
    return SYNC + body + struct.pack('<H', crc16(body))

class Parser:
    def __init__(self):
        self.buffer = bytearray()
    def feed(self, data):
        self.buffer.extend(data)
        frames = []
        while True:
            start = self.buffer.find(SYNC)
            if start < 0:
                self.buffer[:] = b'\xaa' if self.buffer.endswith(b'\xaa') else b''
                return frames
            del self.buffer[:start]
            if len(self.buffer) < SIZE:
                return frames
            body = self.buffer[2:12]
            if crc16(body) == struct.unpack_from('<H', self.buffer, 12)[0]:
                frames.append(struct.unpack('<BB4h', body))
                del self.buffer[:SIZE]
            else:
                del self.buffer[0]

class SerialController:
    def __init__(self, port):
        import serial
        self.uart = serial.Serial(port, 115200, timeout=0.1, write_timeout=0.2)
        time.sleep(1.0)
        self.uart.reset_input_buffer()
        self.parser = Parser()
        self.seq = 0
    def request(self, kind, values=(0,0,0,0)):
        self.seq = (self.seq + 1) & 255
        self.uart.write(encode(kind,self.seq,values))
        self.uart.flush()
        start = time.monotonic()
        while time.monotonic() - start < 0.5:
            for response in self.parser.feed(self.uart.read(SIZE)):
                if response[:2] == (RESPONSE,self.seq):
                    return response[2:]
        raise TimeoutError(f'No valid response for sequence {self.seq}')
    def close(self):
        self.uart.close()
