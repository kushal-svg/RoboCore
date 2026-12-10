"""Four-connected A* with clearance around obstacles and waypoint tracking."""
import heapq
import math
import subprocess
from pathlib import Path
SIZE = 20
CELL = 0.3
TRACK = 0.34
START = (2,2)
GOAL = (17,17)
# A wall with a gap near its top and another wall with a lower gap.
OBSTACLES = {(9,y) for y in range(2,14)} | {(x,11) for x in range(12,18)}

def inflate(obstacles, gpu=False):
    if gpu:
        path = Path(__file__).resolve().parents[1]/'cuda/build/inflate'
        data = '\n'.join(''.join('1' if (x,y) in obstacles else '0' for x in range(SIZE)) for y in range(SIZE))+'\n'
        lines = subprocess.check_output([str(path),str(SIZE),'1'],input=data,text=True).splitlines()
        if len(lines) != SIZE or any(len(row) != SIZE or set(row)-{'0','1'} for row in lines): raise ValueError('Invalid GPU occupancy map')
        return {(x,y) for y,row in enumerate(lines) for x,value in enumerate(row) if value=='1'}
    return {(x,y) for x in range(SIZE) for y in range(SIZE) if any(max(abs(x-a),abs(y-b)) <= 1 for a,b in obstacles)}

def astar(blocked, start=START, goal=GOAL):
    if start in blocked or goal in blocked: raise ValueError('Blocked endpoint')
    q=[(0,0,start)]; prev={start:None}; cost={start:0}
    while q:
        _,g,u=heapq.heappop(q)
        if g!=cost[u]: continue
        if u==goal:
            path=[]
            while u is not None: path.append(u); u=prev[u]
            return path[::-1]
        for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
            v=(u[0]+dx,u[1]+dy)
            if not (0<=v[0]<SIZE and 0<=v[1]<SIZE) or v in blocked: continue
            if g+1 < cost.get(v,math.inf):
                cost[v]=g+1; prev[v]=u
                h=abs(v[0]-goal[0])+abs(v[1]-goal[1])
                heapq.heappush(q,(g+1+h,g+1,v))
    raise ValueError('No path')

def center(cell): return tuple((v+0.5)*CELL for v in cell)
def clamp(x,lo,hi): return max(lo,min(hi,x))
def wrap(a): return math.atan2(math.sin(a),math.cos(a))
class Navigator:
    def __init__(self,path): self.path=path; self.index=1
    def targets(self,x,y,yaw):
        while self.index < len(self.path):
            tx,ty=center(self.path[self.index]); d=math.hypot(tx-x,ty-y)
            if d < 0.09: self.index+=1
            else:
                error=wrap(math.atan2(ty-y,tx-x)-yaw)
                v=min(.45,1.7*d)*max(0,math.cos(error)) if abs(error)<.4 else 0
                w=clamp(4*error,-2.5,2.5)
                return tuple(round(clamp(q,-.6,.6)*1000) for q in (v-w*TRACK/2,v+w*TRACK/2))
        return (0,0)
