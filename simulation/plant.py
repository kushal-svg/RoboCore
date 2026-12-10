"""Simple first-order motor dynamics and differential-drive kinematics."""
import math
from navigation.planner import TRACK, START, center, wrap
class Plant:
    def __init__(self):
        self.x,self.y=center(START); self.yaw=0.; self.left=self.right=0.
    def step(self, left, right, dt):
        a=1-math.exp(-dt/.12)
        self.left += a*(left/1000-self.left)
        self.right += a*(right/1000-self.right)
        v=(self.left+self.right)/2; w=(self.right-self.left)/TRACK
        heading=self.yaw+w*dt/2
        self.x+=v*math.cos(heading)*dt; self.y+=v*math.sin(heading)*dt
        self.yaw=wrap(self.yaw+w*dt)
