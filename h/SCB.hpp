//
// Created by os on 6/22/26.
//

#ifndef KERNEL_SCB_HPP
#define KERNEL_SCB_HPP

#include "TCB.hpp"
#include "List.hpp"
#include "SortedList.hpp"

class SCB {
public:
    SCB(int init = 1) : value(init), closed(false) { };

    static SCB* create(int init);

    int wait();
    int signal();
    int waitN(unsigned n);
    int signalN(unsigned n);
    int close();

    int value;
private:
    struct WaitingThread {
        WaitingThread(TCB *thread, unsigned resource)
        : thread(thread), resource(resource) { }
        TCB *thread;
        unsigned resource;
    };

    struct CompareTimeToWake {
        bool operator()(WaitingThread *a, WaitingThread *b) const {
            return a->resource < b->resource;
        }
    };

    List<WaitingThread> blocked;
    bool volatile closed;
};

#endif //KERNEL_SCB_HPP
