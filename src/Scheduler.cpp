//
// Created by os on 6/13/26.
//

#include "../h/Scheduler.hpp"

List<TCB> Scheduler::threadList;

void Scheduler::put(TCB *thread) {
    threadList.push_back(thread);
}

TCB *Scheduler::get() {
    // return threadList.removeFirst();
    return threadList.pop_front();
}

bool Scheduler::empty() {
    return threadList.head == nullptr;
}

void Scheduler::print() {
    threadList.print();
}