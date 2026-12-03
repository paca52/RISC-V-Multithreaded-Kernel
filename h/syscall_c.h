//
// Created by os on 6/22/26.
//

#ifndef KERNEL_SYSCALL_C_HPP
#define KERNEL_SYSCALL_C_HPP

#include "../lib/hw.h"
#include "../h/TCB.hpp"
#include "../h/SCB.hpp"

typedef uint64 size_t;

void *mem_alloc(size_t size);

int mem_free(void *addr);

typedef TCB *thread_t;

int thread_start(thread_t handle);

int thread_create(thread_t *handle, void (*start_routine)(void *), void *arg);

int thread_create_without_starting(thread_t *handle, void (*start_routine)(void *), void *arg);

int thread_exit();

void thread_dispatch();

typedef SCB *sem_t;

int sem_open(sem_t *handle, unsigned init);

int sem_close(sem_t handle);

int sem_wait(sem_t id);

int sem_signal(sem_t id);

int sem_wait_n(sem_t id, unsigned n);

int sem_signal_n(sem_t id, unsigned n);

typedef unsigned long time_t;

int time_sleep(time_t);

const int EOF = -1;

char getc();

void putc(char);

#endif //KERNEL_SYSCALL_C_HPP
