# RoboCore

Hardware-in-the-loop mobile robot control using a TM4C123GH6PM LaunchPad and a Linux host. The robot and motors are simulated; no physical motor drivers are connected. The controller is real embedded hardware in HIL mode.

## Architecture

```text
A* navigation -> target wheel speeds -> USB/UART -> TM4C
        ^                                    PID + timeout/stop
        |                                         |
        +---- simulated wheel feedback <- motor plant <- effort
                       |
                       +-> CSV metrics / browser dashboard
```

The host plans a collision-clear route using a known occupancy map. The MCU receives signed wheel speed setpoints and feedback, executes a 100 Hz cooperative PID task scheduled from a 1 ms SysTick, and reports normalized wheel effort. The host exchanges packets at approximately 50 Hz. If no valid step arrives for 200 ms, the controller disarms and zeros its output. A new ARM command is required. The software stop is for the simulated plant, not a certified emergency stop. No motor PWM outputs are configured.

## Modules

- `firmware/`: register-level C, UART RX interrupt and 255-byte usable ring buffer, CRC parser, fixed-point PID, GCC startup and linker script.
- `communication/`: Python binary protocol, serial client, native C controller adapter for software-in-the-loop (SIL).
- `navigation/`: A* planner, obstacle clearance and waypoint tracking.
- `simulation/`: differential-drive kinematic and first-order motor plant; optional Gazebo world.
- `cuda/`: CPU/GPU comparison and optional GPU occupancy-map inflation (`--gpu`). This is map processing, not camera or neural-network inference.
- `rtl/`: streaming CRC16 hardware design, simulation testbench and generic synthesis. No physical FPGA implementation or speedup is claimed.
- `ros2_ws/src/robocore_hil.py`: ROS 2 hardware-in-the-loop adapter for Gazebo DiffDrive; does not require colcon. Uses odometry feedback and maps effort to velocity references for Gazebo's internal actuator. Not a motor torque simulation.
- `dashboard/`: local browser telemetry; `benchmarks/`: generated CSV traces.

## Build and run (Ubuntu/WSL)

```bash
source .venv/bin/activate
make -C firmware
bash scripts/build_host.sh
env -u PYTHONPATH PYTEST_DISABLE_PLUGIN_AUTOLOAD=1 python -m pytest -q tests/test_control.py
python -m simulation.run --mock
```

Physical board (DEBUG USB via usbipd; close other serial clients):

```bash
make -C firmware flash
# Press the physical RESET button after verified programming.
python -m tests.hardware_check   # or python tests/hardware_check.py with PYTHONPATH=.
python -m simulation.run --port /dev/ttyACM0
```

Dashboard in a second terminal: `bash scripts/dashboard.sh`, open `http://localhost:8000`. For live software-only demo use `python -m simulation.run --mock --realtime`. The dashboard is a read-only monitor, not a safety interface.

CUDA and RTL:

```bash
make -C cuda bench
python -m simulation.run --mock --gpu
make -C rtl
```

CPU/GPU equality is checked before reporting GPU results. CUDA timings are a single warmed sample; kernel-only and transfer-inclusive times are separate. RTL synthesis is generic (Yosys), not device placement or timing closure. The CRC RTL is a separate candidate accelerator, not connected to the live MCU.

Gazebo hardware-in-the-loop simulation: stop any other HIL process first, use three terminals from the repo root.

```bash
bash scripts/gazebo.sh
# second terminal
bash scripts/bridge.sh
# third terminal (system Python, not the venv)
source /opt/ros/lyrical/setup.bash
/usr/bin/python3 ros2_ws/src/robocore_hil.py --port /dev/ttyACM0
```

Stop the adapter before closing Gazebo; if it is killed abruptly Gazebo may retain the last velocity reference. Restart the world for each run. The main Python plant is the reference demo; Gazebo integration has been validated through autonomous goal completion. Collision measurement is not implemented. See `docs/protocol.md`, `docs/validation.md` and `docs/attribution.md`.

## Experimental Results

The platform was validated using a physical TM4C123GH6PM
LaunchPad and an NVIDIA GeForce RTX 5070.

| Test | Result |
|---|---|
| Embedded hardware validation | 4/4 passed |
| Software unit tests | 3/3 passed |
| SIL autonomous navigation | Passed |
| HIL autonomous navigation | Passed in two consecutive runs |
| Navigation collisions | 0 in tested runs |
| Navigation time | 27.60 simulated seconds |
| Firmware Flash usage | 2316 bytes |
| Firmware static SRAM usage | 332 bytes |
| CUDA kernel speedup (1024 x 1024) | 53.51x |
| CUDA speedup including transfers | 13.81x |
| CPU/GPU output comparison | Matched |
| RTL simulation | Passed |
| Generic RTL synthesis | 42 logic cells |

GPU acceleration improved performance for large occupancy
maps, while CPU processing was faster for small maps due
to GPU launch and transfer overhead.

See [Experimental Results](benchmarks/results.md) for
detailed measurements and limitations.

## ROS 2 and Gazebo Integration

RoboCore was successfully tested with ROS 2 and Gazebo,
using the physical TM4C123GH6PM for embedded control.

| Metric | Result |
|---|---|
| Goal completion | Successful |
| Completion time | 39.53 seconds |
| Final position error | 9.80 cm |
| Final UART round-trip latency | 3.91 ms |
| Bidirectional ROS-Gazebo bridge | Verified |
| Odometry feedback | Verified |
| Final controller state | Stopped |

Gazebo collision measurement remains a future improvement.

## Demonstration

### Hardware-in-the-Loop Navigation

![Navigation Progress](docs/screenshots/Hill_goal_progress.png)

![Path Tracking](docs/screenshots/Hill_goal_progress_0.png)

### Successful Goal Completion

![Goal Reached](docs/screenshots/hill_goal_reached.png)

## Project Resources

- [Experimental Results](benchmarks/results.md)
- [System Validation](docs/validation.md)
- [Communication Protocol](docs/protocol.md)
- [Acknowledgments](docs/attribution.md)

## Firmware timing diagnostics (V1.1)

The cooperative control scheduler maintains a fixed 10 ms release phase.
When delayed, it skips missed periods instead of executing repeated PID
updates on stale feedback. The Cortex-M4 DWT cycle counter measures the
elapsed duration of control calls, including interrupt preemption. UART
command 5 reports timing statistics without changing the control state or
refreshing its failsafe. Timing values are observations, not hard real-time
or worst-case execution-time guarantees.

After flashing, resetting the board and closing other serial clients:

```bash
python -m tests.timing_check --seconds 5 --output benchmarks/timing_v11.json
```

See [protocol details](docs/protocol.md) for field definitions. The timing
scheduler also has native tests in `tests/native_timing.c`.

## V1.1 - Embedded Timing Diagnostics

- Fixed-period PID scheduling
- DWT-based execution time profiling
- Missed-period detection
- Runtime timing statistics over UART

Physical hardware testing recorded 500 control cycles,
zero skipped periods and a maximum observed control
duration of 3 microseconds over a five-second benchmark.

[Detailed results](benchmarks/results.md)
