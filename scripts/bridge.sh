#!/usr/bin/env bash
set -eo pipefail
source /opt/ros/lyrical/setup.bash
exec ros2 run ros_gz_bridge parameter_bridge '/robocore/cmd_vel@geometry_msgs/msg/Twist]gz.msgs.Twist' '/robocore/odom@nav_msgs/msg/Odometry[gz.msgs.Odometry'
