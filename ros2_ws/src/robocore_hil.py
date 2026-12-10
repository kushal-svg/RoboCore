"""Experimental ROS 2/Gazebo HIL adapter (run using system Python)."""
import sys, math, time, argparse
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
# Expose only project libraries after system paths; ROS itself uses system Python.
for p in (ROOT/'.venv/lib').glob('python*/site-packages'): sys.path.append(str(p))
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from nav_msgs.msg import Odometry
from communication.protocol import ARM, STEP, STOP, ARMED, SerialController
from navigation.planner import astar, inflate, OBSTACLES, START, CELL, SIZE, TRACK, Navigator, center
from simulation.run import publish
class HIL(Node):
    def __init__(self,port,gpu):
        super().__init__('robocore_hil')
        self.path=astar(inflate(OBSTACLES,gpu)); self.nav=Navigator(self.path)
        self.controller=SerialController(port); self.pub=self.create_publisher(Twist,'/robocore/cmd_vel',10)
        self.sub=self.create_subscription(Odometry,'/robocore/odom',self.odom,10)
        self.timer=self.create_timer(.02,self.update); self.last=None; self.origin=None; self.armed=False; self.finished=False; self.trace=[]; self.state=None; self.start=time.monotonic()
    def odom(self,msg):
        self.last=(time.monotonic(),msg)
    def stop(self, done=False):
        self.pub.publish(Twist()); self.finished=True
        if self.state is not None:
            self.state.update(flags=4,done=done); publish(self.state)
        try: self.controller.request(STOP)
        except Exception as e: self.get_logger().error(str(e))
    def update(self):
        if self.finished: self.pub.publish(Twist()); return
        if self.last is None: return
        t,msg=self.last
        if time.monotonic()-t>.2: self.stop(); self.get_logger().error('Stale odometry'); return
        p=msg.pose.pose.position; q=msg.pose.pose.orientation
        yaw=math.atan2(2*(q.w*q.z+q.x*q.y),1-2*(q.y*q.y+q.z*q.z))
        if self.origin is None:
            sx,sy=center(START); self.origin=(sx-p.x,sy-p.y)
        x,y=p.x+self.origin[0],p.y+self.origin[1]
        targets=self.nav.targets(x,y,yaw)
        if self.nav.index==len(self.path): self.stop(done=True); self.get_logger().info('Goal reached'); return
        twist=msg.twist.twist; v=twist.linear.x; w=twist.angular.z
        speeds=(round(1000*(v-w*TRACK/2)),round(1000*(v+w*TRACK/2)))
        try:
            if not self.armed:
                if not self.controller.request(ARM)[2]&ARMED: raise RuntimeError('Arm failed')
                self.armed=True
            start=time.monotonic(); left,right,flags,_=self.controller.request(STEP,(*targets,*speeds))
            latency=(time.monotonic()-start)*1000
            if not flags&ARMED: raise RuntimeError(f'Controller fault {flags}')
            # DiffDrive contains its own simulated velocity actuator: effort is mapped to a speed reference.
            command=Twist(); command.linear.x=(left+right)/2000; command.angular.z=(right-left)/(1000*TRACK)
            self.pub.publish(command); self.trace.append([x,y])
            self.state=dict(mode='Gazebo HIL',grid=SIZE,cell=CELL,obstacles=sorted(OBSTACLES),path=self.path,trace=self.trace[::5],x=x,y=y,yaw=yaw,flags=flags,elapsed=time.monotonic()-self.start,latency_ms=latency,targets=targets,speeds=speeds,done=False,collision=None)
            if len(self.trace)%10==0: publish(self.state)
        except Exception as e: self.get_logger().error(str(e)); self.stop()

def main():
    p=argparse.ArgumentParser();p.add_argument('--port',default='/dev/ttyACM0');p.add_argument('--gpu',action='store_true');a=p.parse_args()
    rclpy.init(); node=HIL(a.port,a.gpu)
    try: rclpy.spin(node)
    except KeyboardInterrupt: pass
    finally:
        if rclpy.ok() and not node.finished: node.stop()
        node.controller.close();node.destroy_node()
        if rclpy.ok(): rclpy.shutdown()
if __name__=='__main__': main()
