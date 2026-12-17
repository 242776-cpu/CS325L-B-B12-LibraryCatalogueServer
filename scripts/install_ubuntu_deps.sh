#!/usr/bin/env bash
set -euo pipefail

sudo apt update
sudo apt install -y \
  build-essential cmake git pkg-config \
  qtbase5-dev qt5-qmake qtbase5-dev-tools

cat <<'MSG'
Qt 5 desktop build dependencies installed.

For the xv6-RISC-V part, install/check the RISC-V toolchain and QEMU separately:
  sudo apt install qemu-system-misc gcc-riscv64-unknown-elf \
      binutils-riscv64-unknown-elf gdb-multiarch
  qemu-system-riscv64 --version

This repository's xv6 Makefile requires QEMU 7.2 or newer. Ubuntu 22.04's
archive QEMU may be older; use your already-installed /usr/local/bin QEMU 7.2
or install a sufficiently recent release before running `make qemu`.
MSG
