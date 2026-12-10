# System Validation

RoboCore was evaluated through software testing,
physical hardware testing, simulation and performance
benchmarking.

## Embedded Firmware

- ARM GCC compilation: PASS
- Reset, SysTick and UART0 vector verification: PASS
- CRC16 and packet parser recovery: PASS
- Physical UART communication: PASS
- Signed commands and periodic PID control: PASS
- Corrupted packet rejection: PASS
- Communication timeout: PASS
- Stop and explicit re-arm: PASS

## Navigation

| Environment | Goal Reached | Completion Time |
|---|---|---|
| Software-in-the-loop | Yes | 27.60 simulated s |
| Hardware-in-the-loop | Yes | 27.60 simulated s |
| ROS 2 / Gazebo HIL | Yes | 39.53 elapsed s |

The 2D simulation completed without collisions.
Gazebo collision measurement is not implemented.

## GPU Acceleration

CPU and GPU occupancy-map outputs matched.

For a 1024 x 1024 map:

- CPU execution: 6.694 ms
- GPU kernel execution: 0.125 ms
- GPU execution including transfers: 0.485 ms
- Kernel speedup: 53.51x
- Speedup including transfers: 13.81x

## RTL Verification

- CRC16 functional simulation: PASS
- Generic Yosys synthesis: PASS
- Generic logic cells: 42
- Reported synthesis problems: 0

## Reproducing the Tests

Run the automated verification suite:

    bash scripts/verify_all.sh

After programming and resetting the microcontroller:

    python -m tests.hardware_check
    python -m simulation.run --port /dev/ttyACM0 --gpu

## Experimental Data

Detailed measurements and recorded trajectories
are available in the benchmarks directory.

## Limitations

The robot and motor dynamics are simulated.
The embedded controller executes on physical hardware.
The RTL accelerator has not been deployed on an FPGA.
Benchmarks represent individual measured runs.
