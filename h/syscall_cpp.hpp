//
// Created by os on 6/21/26.
//

#ifndef PROJECT_BASE_V1_1_SYSCALL_CPP_HPP
#define PROJECT_BASE_V1_1_SYSCALL_CPP_HPP

#include "syscall_c.h"

class Thread {
public:
    Thread(void (*body)(void *), void *arg);

    virtual ~Thread();

    int start();

    static void dispatch();

    static int sleep(time_t);

protected:
    Thread();

    virtual void run() {
    }

private:
    static void runWrapper(void *arg) {
        ((Thread *) arg)->run();
    }

    thread_t myHandle;
};

class Semaphore {
public:
    Semaphore(unsigned init = 1);

    virtual ~Semaphore();

    int wait();

    int signal();

private:
    sem_t myHandle;
};

class PeriodicThread : public Thread {
public:
    void terminate();

protected:
    PeriodicThread(time_t period);

    virtual void periodicActivation() {
    }

private:
    void run() override;

    time_t period;
    bool terminated;
};

class Console {
public:
    static char getc();

    static void putc(char);
};

#endif
