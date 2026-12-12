#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p firmware/build
cc -Wall -Wextra -Werror -O2 -shared -fPIC -Ifirmware/include firmware/src/control.c -o firmware/build/libcontrol.so
cc -Wall -Wextra -Werror -O2 -Ifirmware/include firmware/src/protocol.c tests/native_protocol.c -o firmware/build/native_protocol
firmware/build/native_protocol
cc -Wall -Wextra -Werror -O2 -Ifirmware/include firmware/src/timing.c tests/native_timing.c -o firmware/build/native_timing
firmware/build/native_timing
