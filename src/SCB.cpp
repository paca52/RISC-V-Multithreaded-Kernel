//
// Created by os on 6/22/26.
//

#include "../h/SCB.hpp"
#include "../h/Scheduler.hpp"
#include "../h/syscall_c.h"

SCB* SCB::create(int init) {
    return new SCB(init);
}

int SCB::wait() {
    /*
    if (closed) return -1;
    if (--value < 0) {
        TCB *t = TCB::running;
        t->setState(TCB::State::BLOCKED);
        blocked.push_back(t);
        TCB::dispatch();
    }

    // if Sem closed while the thread was waiting
    if (closed) return -1;

    return 0;
    */
    return SCB::waitN(1);
}

int SCB::signal() {
    /*
    if (closed) return -1;
    if (++value <= 0) {
        // if (blocked.empty()) return -1;
        TCB *t = blocked.pop_front();
        t->setState(TCB::State::READY);
        Scheduler::put(t);
    }
    if (closed) return -1;
    return 0;
    */
    return SCB::signalN(1);
}

int SCB::waitN(unsigned n) {
    // if (n == 0) return 0;
    if (closed) return -1;

    if (value >= (int)n) {
        value -= n;
        return 0;
    }

    TCB *t = TCB::running;
    t->setState(TCB::State::BLOCKED);
    WaitingThread *w = new WaitingThread(t, n);
    blocked.push_back(w);
    TCB::dispatch();

    if (closed) return -1;
    return 0;
}

int SCB::signalN(unsigned n) {
    // if (n == 0) return 0;
    if (closed) return -1;

    value += (int)n;

    while (!blocked.empty()) {
        WaitingThread *w = blocked.peek();
        TCB *t = w->thread;
        if (value < (int)w->resource) {
            break;
        }

        value -= (int)w->resource;
        blocked.pop_front();
        t->setState(TCB::READY);
        Scheduler::put(t);

        delete w;
    }

    if (closed) return -1;
    return 0;
}

int SCB::close() {
    this->closed = true;

    while (!blocked.empty()) {
        WaitingThread *w = blocked.pop_front();
        TCB *t = w->thread;
        t->setState(TCB::State::READY);
        Scheduler::put(t);
        delete w;
    }

    return 0;
}