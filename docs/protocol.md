# UART protocol v1
115200 baud, 8N1, little endian. All packets are 14 bytes.

| Offset | Size | Description |
|---|---:|---|
| 0 | 2 | AA 55 sync |
| 2 | 1 | Command type |
| 3 | 1 | Sequence number, echoed in response |
| 4 | 8 | Four signed 16-bit values |
| 12 | 2 | CRC16/Modbus over bytes 2–11 (initial FFFF, polynomial A001) |

Commands: 1 STEP (target left/right, measured left/right, all mm/s), 2 STOP, 3 STATUS, 4 ARM. STOP and ARM ignore payload. Reply 81: left/right effort (-1000..1000), flags, low 15 bits of MCU milliseconds. Flags: 1 armed, 2 communication timeout, 4 stopped, 8 UART error/overflow. Invalid CRC and unknown commands do not refresh the timeout. Valid STEP refreshes the timeout only if armed. Output in the response is the latest periodic controller result, so a host step may return the previous control sample. The controller does not replay or authenticate commands; only one trusted host client should access the port.

The PID uses a 10 ms nominal interval, integer math, integral clamping and output saturation. The target feed-forward term assumes 1000 mm/s maximum unloaded plant speed. The host plant is a first-order model, not a calibrated real motor.

## Timing diagnostics extension (V1.1)

Command 5 (TIMING) ignores its payload and uses the same 14-byte frame,
CRC, response type 0x81 and echoed sequence as existing commands. Its four
response values are: number of scheduled control calls, number of skipped
10 ms periods, maximum release lateness in milliseconds (relative to the
oldest pending release), and maximum observed control-call duration in
microseconds (rounded up; -1 if no cycle measurement is available).
The counters include disarmed control calls and reset on ARM. Each
nonnegative field saturates at 32767 on the wire. TIMING does not arm the
controller or refresh the command timeout. The original four commands
retain their existing formats and meanings.
