"""Physical board test: signed commands, CRC rejection, timeout and stop."""
import argparse, time
from communication.protocol import *
def main(port):
    c=SerialController(port)
    try:
        c.request(STOP)
        assert c.request(ARM)[2]==ARMED
        c.request(STEP,(300,-300,0,0)); time.sleep(.04)
        l,r,flags,_=c.request(STATUS); assert l>0 and r<0 and flags==ARMED
        print('PASS: signed command and periodic PID')
        bad=bytearray(encode(STOP,222)); bad[-1]^=1; c.uart.write(bad); time.sleep(.03)
        assert c.request(STATUS)[2]==ARMED
        print('PASS: damaged CRC ignored')
        time.sleep(.25); assert c.request(STATUS)[:3]==(0,0,TIMEOUT)
        print('PASS: communication timeout stops both outputs')
        c.request(STEP,(300,300,0,0)); assert c.request(STATUS)[:3]==(0,0,TIMEOUT)
        c.request(ARM); assert c.request(STOP)[:3]==(0,0,STOPPED)
        print('PASS: stop and explicit re-arm')
    finally:
        try: c.request(STOP)
        finally: c.close()
if __name__=='__main__':
    p=argparse.ArgumentParser(); p.add_argument('--port',default='/dev/ttyACM0'); main(p.parse_args().port)
