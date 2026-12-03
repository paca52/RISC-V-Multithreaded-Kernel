//
// Created by os on 6/21/26.
//

#include "../h/Sleep.hpp"

#include "../h/Scheduler.hpp"
#include "../test/printing.hpp"

SortedList<Sleep::Node, Sleep::CompareTimeToWake> Sleep::sleeping;
uint64 Sleep::ticksNow = 0;

void Sleep::sleep(TCB *thread, uint64 ticks) {
    // printString("Thread goin to sleep...\n");
    thread->setState(TCB::SLEEPING);
    Sleep::Node *n = new Sleep::Node;
    n->thread = thread;
    n->wakeUpTick = ticksNow + ticks;

    sleeping.insert(n);
}

// Called each timer trap
void Sleep::wakeup() {
    ticksNow++;

    while (!sleeping.empty() && sleeping.peek()->wakeUpTick <= ticksNow) {
        Sleep::Node *n = sleeping.pop_front();
        n->thread->setState(TCB::READY);
        Scheduler::put(n->thread);
        delete n;
        // printString("Woke up a thread...\n");
    }
}