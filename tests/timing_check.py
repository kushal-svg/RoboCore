"""Measure scheduler performance on the physical MCU with UART control traffic."""
import argparse
import json
from pathlib import Path
import time
from communication.protocol import ARM, ARMED, STEP, STATUS, STOP, TIMING, TIMEOUT, SerialController


def run(port, seconds):
    c = SerialController(port)
    try:
        c.request(STOP)
        assert c.request(ARM)[2] == ARMED
        start = time.monotonic()
        next_send = start
        requests = 0
        while time.monotonic() - start < seconds:
            assert c.request(STEP, (300, -300, 200, -200))[2] == ARMED
            requests += 1
            next_send += 0.02
            delay = next_send - time.monotonic()
            if delay > 0:
                time.sleep(delay)
            else:
                next_send = time.monotonic()
        ticks, skipped, late, duration = c.request(TIMING)
        elapsed = time.monotonic() - start
        assert c.request(STATUS)[2] == ARMED
        assert ticks > 0 and skipped >= 0 and late >= 0
        assert duration > 0, 'DWT measurement unavailable; check hardware support'
        assert max(ticks, skipped, late, duration) < 32767, 'Timing report saturated'
        # Diagnostic requests must not refresh the controller timeout.
        until = time.monotonic() + 0.25
        while time.monotonic() < until:
            c.request(TIMING)
            time.sleep(0.02)
        assert c.request(STATUS)[:3] == (0, 0, TIMEOUT)
        assert c.request(ARM)[2] == ARMED
        new_ticks, new_skipped, _, _ = c.request(TIMING)
        assert new_ticks < ticks and new_skipped == 0
        assert c.request(STOP)[:3] == (0, 0, 4)
        return {
            'host_elapsed_s': round(elapsed, 3), 'step_requests': requests,
            'control_ticks': ticks, 'skipped_periods': skipped,
            'max_release_lateness_ms': late, 'max_control_duration_us': duration,
            'diagnostics_do_not_refresh_timeout': True, 'rearm_resets_statistics': True,
            'note': 'Single observed run; DWT duration includes any interrupt preemption.'
        }
    finally:
        try:
            c.request(STOP)
        finally:
            c.close()


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('--port', default='/dev/ttyACM0')
    p.add_argument('--seconds', type=float, default=5)
    p.add_argument('--output', type=Path)
    args = p.parse_args()
    if not 1 <= args.seconds <= 60:
        p.error('--seconds must be between 1 and 60')
    report = json.dumps(run(args.port, args.seconds), indent=2)
    print(report)
    if args.output:
        args.output.write_text(report + '\n')
