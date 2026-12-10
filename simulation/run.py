"""Hardware/software-in-the-loop navigation demo; run from repository root."""
import argparse, csv, json, math, time
from pathlib import Path
from communication.protocol import ARM, STEP, STOP, ARMED, SerialController
from communication.mock import MockController
from navigation.planner import astar, inflate, OBSTACLES, GOAL, CELL, SIZE, Navigator, center
from simulation.plant import Plant
ROOT=Path(__file__).resolve().parents[1]

def publish(state):
    p=ROOT/'dashboard/state.json'; tmp=p.with_suffix('.tmp')
    tmp.write_text(json.dumps(state)); tmp.replace(p)

def run(mock=False, port='/dev/ttyACM0', gpu=False, realtime=False):
    path=astar(inflate(OBSTACLES,gpu)); nav=Navigator(path); plant=Plant()
    controller=MockController() if mock else SerialController(port)
    mode='SIL' if mock else 'HIL'; trace=[]; done=False; collided=False
    results=ROOT/'benchmarks'; results.mkdir(exist_ok=True)
    dt=.02; deadline=time.monotonic(); state={}
    try:
        if not controller.request(ARM)[2] & ARMED: raise RuntimeError('Controller did not arm')
        with (results/f'{mode.lower()}_run.csv').open('w',newline='') as file:
            writer=csv.writer(file); writer.writerow(['time_s','x_m','y_m','yaw_rad','target_left_mm_s','target_right_mm_s','actual_left_mm_s','actual_right_mm_s','effort_left','effort_right','flags','request_ms'])
            for i in range(10000):
                targets=nav.targets(plant.x,plant.y,plant.yaw)
                start=time.monotonic()
                left,right,flags,tick=controller.request(STEP,(*targets,round(plant.left*1000),round(plant.right*1000)))
                latency=(time.monotonic()-start)*1000
                if not flags & ARMED: raise RuntimeError(f'Controller fault flags={flags}')
                if mock: controller.advance(20)
                plant.step(left,right,dt)
                trace.append([plant.x,plant.y])
                # Check clearance against the square obstacle cells using a 0.20 m radius.
                for x,y in OBSTACLES:
                    dx=max(x*CELL-plant.x,0,plant.x-(x+1)*CELL)
                    dy=max(y*CELL-plant.y,0,plant.y-(y+1)*CELL)
                    if math.hypot(dx,dy)<.20: collided=True; break
                writer.writerow([round(i*dt,3),plant.x,plant.y,plant.yaw,*targets,plant.left*1000,plant.right*1000,left,right,flags,latency])
                done=nav.index==len(path) and math.hypot(plant.x-center(GOAL)[0],plant.y-center(GOAL)[1])<.15
                state=dict(mode=mode,grid=SIZE,cell=CELL,obstacles=sorted(OBSTACLES),path=path,trace=trace[::5],x=plant.x,y=plant.y,yaw=plant.yaw,flags=flags,elapsed=i*dt,latency_ms=latency,targets=targets,speeds=[plant.left*1000,plant.right*1000],done=done,collision=collided)
                if i%10==0 or done or collided: publish(state)
                if done or collided: break
                if realtime or not mock:
                    deadline+=dt; time.sleep(max(0,deadline-time.monotonic()))
    finally:
        try: controller.request(STOP)
        finally: controller.close()
    print(f'{mode}: goal={done}, collision={collided}, simulated seconds={len(trace)*dt:.2f}')
    if state:
        state['flags']=4; publish(state)
    if not done or collided: raise SystemExit(1)

if __name__=='__main__':
    p=argparse.ArgumentParser(); p.add_argument('--mock',action='store_true'); p.add_argument('--port',default='/dev/ttyACM0'); p.add_argument('--gpu',action='store_true'); p.add_argument('--realtime',action='store_true'); a=p.parse_args(); run(a.mock,a.port,a.gpu,a.realtime)
