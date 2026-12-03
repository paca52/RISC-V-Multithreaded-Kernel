//
// Created by os on 6/22/26.
//

#include "../h/syscall_c.h"

#include "../h/Riscv.hpp"

void* mem_alloc(size_t size_in_bytes) {
    // uint64 size_in_blocks = (size_in_bytes + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;

    __asm__ volatile ("mv a1, %0" : : "r" (size_in_bytes));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::MEM_ALLOC));

    __asm__ volatile ("ecall");

    uint64 address;
    __asm__ volatile("mv %0, a0" : "=r" (address));
    return (void*)address;
}

int mem_free(void* ptr) {
    __asm__ volatile ("mv a1, %0" : : "r" (ptr));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::MEM_FREE));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int thread_create(thread_t* handle, void(*start_routine) (void*), void* arg) {
    __asm__ volatile ("mv a3, %0" : : "r" ((uint64)arg));
    __asm__ volatile ("mv a2, %0" : : "r" (start_routine));
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::THREAD_CREATE));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int thread_create_without_starting(thread_t *handle, void (*start_routine)(void *), void *arg) {
    __asm__ volatile ("mv a3, %0" : : "r" ((uint64)arg));
    __asm__ volatile ("mv a2, %0" : : "r" (start_routine));
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::THREAD_CREATE_WITHOUT_STARTING));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int thread_exit() {
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::THREAD_EXIT));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

void thread_dispatch() {
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::THREAD_DISPATCH));

    __asm__ volatile ("ecall");

}

int thread_start(thread_t handle) {
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::THREAD_START));

    __asm__ volatile ("ecall");
    int status;
    __asm__ volatile ("mv %0, a0" : "=r" (status));
    return status;
}

int sem_open(sem_t* handle, unsigned init) {
    __asm__ volatile ("mv a2, %0" : : "r" (init));
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::SEM_OPEN));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int sem_close(sem_t handle) {
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::SEM_CLOSE));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int sem_wait(sem_t id) {
    __asm__ volatile ("mv a1, %0" : : "r" (id));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::SEM_WAIT));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int sem_signal(sem_t id) {
    __asm__ volatile ("mv a1, %0" : : "r" (id));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::SEM_SIGNAL));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int sem_wait_n(sem_t id, unsigned n) {
    __asm__ volatile ("mv a2, %0" : : "r" (n));
    __asm__ volatile ("mv a1, %0" : : "r" (id));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::SEM_WAIT_N));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int sem_signal_n(sem_t id, unsigned n) {
    __asm__ volatile ("mv a2, %0" : : "r" (n));
    __asm__ volatile ("mv a1, %0" : : "r" (id));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::SEM_SIGNAL_N));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

int time_sleep(time_t t) {
    __asm__ volatile ("mv a1, %0" : : "r" (t));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::TIME_SLEEP));

    __asm__ volatile ("ecall");

    int status;
    __asm__ volatile("mv %0, a0" : "=r" (status));
    return status;
}

char getc() {
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::GETC));

    __asm__ volatile ("ecall");

    uint64 c;
    __asm__ volatile ("mv %0, a0" : "=r"(c));
    return (char)c;
}

void putc(char c) {
    __asm__ volatile ("mv a1, %0" : : "r" (c));
    __asm__ volatile ("mv a0, %0" : : "r" (Riscv::SyscallCode::PUTC));

    __asm__ volatile ("ecall");
}
