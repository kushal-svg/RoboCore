from communication.mock import MockController
from communication.protocol import *
def test_control_and_timeout():
    c=MockController()
    assert c.request(STATUS)[2]==STOPPED
    c.request(STEP,(400,400,0,0)); c.advance(20); assert c.request(STATUS)[:2]==(0,0)
    c.request(ARM); c.request(STEP,(400,-400,0,0)); c.advance(20)
    l,r,flags,_=c.request(STATUS); assert l>0 and r<0 and flags==ARMED
    c.advance(200); assert c.request(STATUS)[:3]==(0,0,TIMEOUT)
    c.request(STEP,(400,400,0,0)); c.advance(20); assert c.request(STATUS)[:3]==(0,0,TIMEOUT)
    c.request(ARM); assert c.request(STOP)[:3]==(0,0,STOPPED)
def test_protocol():
    assert crc16(b'123456789')==0x4b37
    p=Parser(); frame=encode(STEP,9,(1,-2,3,-4)); corrupt=bytearray(frame); corrupt[6]^=1
    assert p.feed(b'noise'+corrupt+frame[:5])==[]
    assert p.feed(frame[5:])==[(STEP,9,1,-2,3,-4)]
def test_navigation():
    from navigation.planner import astar, inflate, OBSTACLES, START, GOAL
    blocked=inflate(OBSTACLES); path=astar(blocked)
    assert path[0]==START and path[-1]==GOAL and not blocked.intersection(path)
