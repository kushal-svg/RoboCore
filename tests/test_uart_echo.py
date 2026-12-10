import serial
import time

PORT = "/dev/ttyACM0"
BAUD_RATE = 115200

messages = [
    b"Hello RoboCore",
    b"1234567890",
    b"ABCDEFGHIJKLMNO",
    bytes(range(16)),
    bytes(range(240, 256))
]

passed = 0

with serial.Serial(PORT, BAUD_RATE, timeout=1) as uart:
    time.sleep(0.5)
    uart.reset_input_buffer()

    for message in messages:
        uart.write(message)
        uart.flush()

        received = uart.read(len(message))

        if received == message and not uart.read(1):
            print(f"PASS: {message!r}")
            passed += 1
        else:
            print("FAIL")
            print(f"Expected: {message.hex(' ')}")
            print(f"Received: {received.hex(' ')}")

    print(f"\nPassed: {passed}/{len(messages)}")

    if passed == len(messages):
        print("UART echo test successful.")
    else:
        raise SystemExit(1)