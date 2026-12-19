#!/usr/bin/env bash
set -euo pipefail
sudo apt-get update
sudo apt-get install -y build-essential python3 python3-pyqt5 cmake git pkg-config qtbase5-dev qt5-qmake qtbase5-dev-tools
if [[ "${1:-}" == --xv6 ]]; then
  sudo apt-get install -y qemu-system-misc gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf perl bc
  qemu-system-riscv64 --version
fi
echo 'Setup complete. From the top-level directory run: bash run.sh'
