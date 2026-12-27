# OX-Kernel

A small kernel project I'm working on to learn C, Assembly, and low-level programming.

## About

I wanted to try something different, so I started working on a kernel.

I've mostly spent my time with normal projects and other higher-level stuff, Kernel development is pretty new to me, and there's a lot I still don't know.

I'm making OX-Kernel to learn how a kernel boots, how it handles basic things, and what goes on behind the scenes. I'm not trying to build a full operating system or anything like that. It's just a personal project where I can experiment, break things, fix them, and learn along the way.

## Progress

Still a work in progress. Here's what I've got and what's left.

- [x] Multiboot boot entry
- [x] Kernel entry point
- [x] Basic VGA text output
- [x] Basic logging
- [x] Kernel panic handler
- [ ] GDT
- [ ] IDT
- [ ] Interrupt handling
- [ ] Keyboard input
- [ ] Memory management

## Files

```text
OX-Kernel/
├── boot/
│   └── boot.s
├── kernel/
│   └── kernel.c
├── grub/
│   └── grub.cfg
├── .gitignore
├── Makefile
├── linker.ld
└── README.md
```

## Tools

- C
- x86 Assembly
- GCC
- GRUB
- GNU Make
- QEMU

## Building

You'll need a Linux environment with GCC 32-bit support, Make, GRUB tools, xorriso, and QEMU installed.

```bash
make
```

To check the Multiboot header:

```bash
make check
```

To run it in QEMU:

```bash
make run
```

## Note

This isn't an operating system meant for daily use. I'm building it mainly for my own learning.

The project is still at an early stage, so not everything is implemented or tested yet. I'll update things as I make progress.

---


