#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
make -C firmware
bash scripts/build_host.sh
env -u PYTHONPATH PYTEST_DISABLE_PLUGIN_AUTOLOAD=1 .venv/bin/python -m pytest -q tests/test_control.py
.venv/bin/python -m simulation.run --mock
make -C cuda bench
make -C rtl
