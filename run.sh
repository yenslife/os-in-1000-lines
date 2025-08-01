#!/bin/bash
set -xue

# QEMU file path
QEMU=qemu-system-riscv32

# Path to clang and compiler flags
CC=/opt/homebrew/opt/llvm/bin/clang
# 之所以有 -D__riscv__ 是為了指定系統為 riscv 架構
# 因為我不想要 neovim 看起來都紅紅的哈哈哈
CFLAGS="-D__riscv__ -std=c11 -O2 -g3 -Wall -Wextra --target=riscv32-unknown-elf -fno-stack-protector -ffreestanding -nostdlib"

# Build the kernel
$CC $CFLAGS -Wl,-Tkernel.ld -Wl,-Map=kernel.map -o kernel.elf kernel.c

# Start QEMU
$QEMU -machine virt -bios default -nographic -serial mon:stdio --no-reboot\
	-kernel kernel.elf
