"""Run the exact firmware control.c on the host for software-in-the-loop tests."""
import ctypes as C
from pathlib import Path
from communication.protocol import STEP, STOP, ARM, STATUS, STOPPED
class PID(C.Structure):
    _fields_ = [('integral',C.c_int32),('previous',C.c_int32)]
class Controller(C.Structure):
    _fields_ = [('left',PID),('right',PID),('output',C.c_int16*2),('target',C.c_int16*2),('measured',C.c_int16*2),('last',C.c_uint32),('flags',C.c_uint16)]
class MockController:
    def __init__(self):
        self.lib = C.CDLL(str(Path(__file__).resolve().parents[1]/'firmware/build/libcontrol.so'))
        for name in ('controlArm','controlStop','controlInput','controlTick'):
            fn = getattr(self.lib,name); fn.restype = None
            fn.argtypes = [C.POINTER(Controller), C.POINTER(C.c_int16), C.c_uint32] if name == 'controlInput' else [C.POINTER(Controller), C.c_uint16 if name == 'controlStop' else C.c_uint32]
        self.c = Controller(); self.now = 0
        self.lib.controlStop(C.byref(self.c), STOPPED)
    def advance(self, ms):
        for _ in range(ms//10):
            self.now += 10; self.lib.controlTick(C.byref(self.c), self.now)
    def request(self, kind, values=(0,0,0,0)):
        p = C.byref(self.c)
        if kind == ARM: self.lib.controlArm(p,self.now)
        elif kind == STOP: self.lib.controlStop(p,STOPPED)
        elif kind == STEP: self.lib.controlInput(p,(C.c_int16*4)(*values),self.now)
        elif kind != STATUS: raise ValueError(kind)
        return (*self.c.output,self.c.flags,self.now & 0x7fff)
    def close(self): pass
