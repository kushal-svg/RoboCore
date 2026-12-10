# Source attribution

- `firmware/include/tm4c123gh6pm.h` is the supplied Texas Instruments TivaWare register header, revision 2.2.0.295. Its copyright and redistribution terms are preserved in full.
- Clock API and 40 MHz configuration are based on the supplied Jason Losh clock library; `clock.c` is a GCC-oriented implementation with PLL bypass/lock handling.
- `wait.c` implements the supplied delay interface (Jason Losh, transcribed by Bud Davis), using a different cycle-counter method. It is not required by the scheduled control loop.
- The supplied TI CCS startup source is not included. The GCC startup uses the prior RoboCore assembly startup, with explicit vector entries for UART0 and SysTick. CCS `_c_int00` and `#pragma DATA_SECTION` are not used. No TI startup code is redistributed.
- Reference: TI TM4C123GH6PM datasheet SPMS376E, sections 2.5.4, 5.3, 14.3–14.6; https://www.ti.com/lit/ds/symlink/tm4c123gh6pm.pdf
- Gazebo ROS integration reference: https://gazebosim.org/docs/latest/ros2_integration/

The supplied classroom sources other than the TI header have no explicit redistribution license in the supplied files. Their original copies are not packaged. Check course/author permissions before publishing any original classroom source.
