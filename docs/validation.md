# Validation checklist

Bundle preparation checks (not tests on the user's hardware):
- ARM-targeted Clang cross-link succeeded; vector table contains Thumb addresses for Reset, SysTick and UART0.
- Native host control tests, Python CRC/parser tests, route planning tests and SIL run succeeded.
- SIL reached the goal without geometrical obstacle collision in 27.60 simulated seconds using the native C control implementation. This is not measured real-time hardware performance.
- Gazebo SDF passed XML parsing only; physics and ROS bridge not tested here.

Run locally before reporting completion:
1. `make -C firmware` (ARM GCC build and automated vector verification).
2. `make -C firmware flash`, manually reset, `python -m tests.hardware_check` (signed commands, CRC rejection, timeout, explicit re-arm).
3. `python -m simulation.run --port /dev/ttyACM0` (physical HIL goal and collision check; CSV output).
4. `make -C cuda bench` (actual GPU output and timings), `python -m simulation.run --mock --gpu` (GPU map integrated with navigation).
5. `make -C rtl` (Icarus testbench, generic Yosys synthesis).
6. Optional Gazebo adapter and bridge tests; record whether odometry is published and goal reached.

Do not report unmeasured speedups, hardware timing guarantees, physical FPGA implementation, or real robot motion. Existing polling UART tests apply to the previous Git commit only.
