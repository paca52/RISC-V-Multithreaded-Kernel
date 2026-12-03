//
// Created by os on 6/21/26.
//

#include "../h/syscall_cpp.hpp"

Thread::Thread(void (*body)(void *), void *arg) {
    thread_create_without_starting(&myHandle, body, arg);
}

Thread::Thread() {
    thread_create_without_starting(&myHandle, &runWrapper, this);
}

int Thread::start() {
    return thread_start(myHandle);
}

void Thread::dispatch() {
    thread_dispatch();
}

int Thread::sleep(time_t time) {
    return time_sleep(time);
}

Thread::~Thread() {
    delete myHandle;
}

Semaphore::Semaphore(unsigned init) {
    sem_open(&myHandle, init);
}

int Semaphore::signal() {
    return sem_signal(myHandle);
}

int Semaphore::wait() {
    return sem_wait(myHandle);
}

Semaphore::~Semaphore() {
    delete myHandle;
}

void PeriodicThread::terminate() {
    terminated = true;
}

PeriodicThread::PeriodicThread(time_t period)
    : Thread() {
    this->period = period;
    this->terminated = false;
}

void PeriodicThread::run() {
    while (!terminated) {
        periodicActivation();
        time_sleep(period);
    }
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}
