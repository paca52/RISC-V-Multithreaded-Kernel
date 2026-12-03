# RISC-V Multithreaded Kernel

A small but fully functional **time-sharing, multithreaded operating system kernel** for the **RISC-V (RV64IMA)** architecture, written in **C++** and **RISC-V assembly**. It runs on a emulated RISC-V board (QEMU, with a stripped-down xv6 as the host) and is statically linked with a user application into a single executable.

Built as a project for the *Operating Systems 1* course at the School of Electrical Engineering, University of Belgrade (2025/2026).

## Features

- **Memory allocator** – contiguous allocation (`mem_alloc` / `mem_free`) over a block-aligned heap
- **Threads** – creation, exit, voluntary dispatch, per-thread kernel/user stacks, FIFO scheduler
- **Semaphores** – `sem_open`, `sem_close`, `sem_wait`, `sem_signal`, plus counting variants `sem_wait_n` / `sem_signal_n`
- **Preemptive time sharing** – asynchronous context switch driven by the timer interrupt
- **Sleep** – `time_sleep` with a delta-encoded sorted list of sleeping threads
- **Console I/O** – interrupt-driven `getc` / `putc` with buffering and a dedicated kernel thread
- **Periodic threads** – `PeriodicThread` abstraction in the C++ API

## Architecture

The kernel exposes three layered interfaces to user programs:

```
 User program (app.lib)
 ─────────────────────────
  C++ OO API   (Thread, Semaphore, PeriodicThread, Console)
  C API        (mem_alloc, thread_create, sem_wait, ...)
  ABI          (ecall-based system calls, args in a0..a7)
 ═════════════════════════  user / supervisor boundary
  Kernel
  HW access module (hw.lib)
```

- **ABI** – system calls via the `ecall` instruction; call number in `a0`, arguments in `a1..`, return value in `a0`.
- **C API** – procedural wrappers around the ABI.
- **C++ API** – object-oriented wrappers around the C API; global `new` / `delete` are redirected to `mem_alloc` / `mem_free`.

A single trap handler (`stvec`) dispatches system calls, timer interrupts and console (PLIC) interrupts. Context is saved/restored in assembly.

## Project structure

```
.
├── h/                      # kernel and API headers
├── src/                    # kernel sources (.cpp) and assembly (.S)
│   ├── supervisorTrap.S    # trap entry/exit, register save/restore
│   ├── contextSwitch.S     # thread context switch
│   ├── Riscv.cpp           # trap handling, CSR access, syscall dispatch
│   ├── MemoryAllocator.cpp # contiguous heap allocator
│   ├── TCB.cpp             # thread control block
│   ├── Scheduler.cpp       # ready queue
│   ├── SCB.cpp             # semaphore control block
│   ├── Sleep.cpp           # sleeping threads (sorted delta list)
│   ├── ConsoleDriver.cpp   # buffered, interrupt-driven console I/O
│   ├── syscall_c.cpp       # C API
│   ├── syscall_cpp.cpp     # C++ API
│   ├── _new.cpp            # global new/delete -> mem_alloc/mem_free
│   └── Main.cpp
├── test/                   # course-provided tests (not my work)
├── kernel.ld               # linker script
├── Makefile
└── lib/                    # course-provided libraries (not my work)
```

## Build & run

Requirements: RISC-V GCC toolchain, `make`, QEMU (`qemu-system-riscv64`).

The project builds against libraries provided by the course (`hw.lib`, `mem.lib`, `console.lib` and their headers). They are included unmodified in `lib/` for convenience and are **not** my work; they belong to the course staff.

```bash
make all         # build
make qemu        # build and run in QEMU
make qemu-gdb    # build and run waiting for a GDB session
make clean
```

## Notes

This is an educational project. The original assignment text, the libraries in `lib/` and any provided tests belong to the course staff; everything in `src/` and `h/` is my own implementation.
