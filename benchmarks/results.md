# RoboCore V1 - Experimental Results

Date: December 10, 2026

## Hardware

- TM4C123GH6PM LaunchPad
- NVIDIA GeForce RTX 5070
- Ubuntu running on WSL2
- CUDA 13.4

## Embedded Firmware

- Flash usage: 2316 bytes
- Static SRAM usage: 332 bytes
- UART baud rate: 115200
- Control loop: 100 Hz
- Communication timeout: 200 ms

## Hardware Validation

- Signed commands and periodic PID: PASS
- Corrupted CRC rejection: PASS
- Communication timeout: PASS
- Stop and explicit re-arm: PASS

## Autonomous Navigation

| Mode | Goal Reached | Collisions | Simulated Time |
|---|---|---|---|
| SIL | Yes | 0 | 27.60 s |
| HIL | Yes | 0 | 27.60 s |

## CUDA Benchmark

### 1024 x 1024 Occupancy Map

| Operation | Time (ms) |
|---|---:|
| CPU | 6.693970 |
| GPU kernel | 0.125088 |
| GPU including transfers | 0.484773 |

- Kernel speedup: 53.51x
- Speedup including transfers: 13.81x
- CPU and GPU outputs matched.

### Small Navigation Map

| Operation | Time (ms) |
|---|---:|
| CPU | 0.001643 |
| GPU kernel | 0.006624 |
| GPU including transfers | 0.067489 |

The CPU performed better for the smaller workload
because GPU overhead outweighed the computational benefit.

## RTL Verification

- CRC16 SystemVerilog testbench: PASS
- Yosys synthesis: PASS
- Generic logic cells: 42
- Flip-flops: 16
- XOR gates: 17
- XNOR gates: 7
- OR gates: 1
- NOT gates: 1
- Reported synthesis problems: 0

## Limitations

- Robot movement and motor dynamics are simulated.
- PID control executes on the physical microcontroller.
- RTL accelerator is simulated and synthesized,
  not deployed on a physical FPGA.
- Benchmarks represent individual measured runs.
- Gazebo navigation has been validated, but collision measurement is not implemented.

## ROS 2 and Gazebo Hardware-in-the-Loop Validation

- ROS 2 distribution: Lyrical
- Bidirectional ROS-Gazebo communication: PASS
- Gazebo odometry feedback: PASS
- Physical TM4C controller integration: PASS
- Autonomous goal completion: PASS
- Completion time: 39.526 seconds
- Target position: (5.25, 5.25) m
- Final position: (5.151958, 5.250192) m
- Final position error: approximately 9.80 cm
- Final UART round-trip latency: 3.915 ms
- Final controller state: STOPPED
- Collision detection: Not implemented in Gazebo adapter


## V1.1 Embedded Timing Validation

- Fixed-period 100 Hz control scheduling
- DWT hardware cycle counter profiling
- Runtime timing diagnostics over UART
- Benchmark duration: 5.004 seconds
- STEP requests: 250
- Executed control ticks: 500
- Skipped periods: 0
- Maximum recorded scheduling lateness: 0 ms
- Maximum observed control duration: 3 us
- Existing hardware regression tests: 4/4 PASS
- Diagnostic timeout isolation: PASS
- Statistics reset on re-arm: PASS

Measurements represent a single hardware run.
Scheduling lateness has 1 ms resolution.
These results do not establish hard real-time guarantees.
