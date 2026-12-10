# RoboCore

A hardware-in-the-loop autonomous robotics platform
that integrates embedded firmware, robotics simulation,
GPU computing, and digital hardware design.

## Project Overview

RoboCore uses a physical TM4C123GH6PM microcontroller
to control a simulated mobile robot. The project
explores real-time control, autonomous navigation,
hardware acceleration, and system validation.

## Hardware

- TM4C123GH6PM LaunchPad
- NVIDIA GeForce RTX 5070
- Multicore x86-64 processor

## Development Environment

- Ubuntu 26.04 LTS (WSL 2)
- ROS 2 Lyrical
- Gazebo Jetty
- CUDA 13.4
- ARM GCC
- Verilator and Yosys
- Python, C, C++, and SystemVerilog

## Planned Features

- Embedded real-time controller
- Interrupt-driven UART communication
- PID motor control
- Autonomous path planning
- GPU-accelerated perception
- FPGA accelerator simulation
- Fault detection and recovery
- Performance monitoring

## Project Status

Currently under development. The development
environment has been configured, and initial
system implementation is underway.
