//
// Created by os on 6/22/26.
//

#include "../h/TCB.hpp"

#include "../h/MemoryAllocator.hpp"
#include "../h/syscall_c.h"
#include "../h/Riscv.hpp"
#include "../h/Scheduler.hpp"
#include "../h/Sleep.hpp"

uint64 TCB::timeSliceCounter = 0;
TCB *TCB::running = nullptr;

void* TCB::operator new(size_t size) { return MemoryAllocator::get().alloc(size); }
void* TCB::operator new[](size_t size) { return MemoryAllocator::get().alloc(size); }
void TCB::operator delete(void *ptr) { MemoryAllocator::get().free(ptr); }
void TCB::operator delete[](void *ptr) { MemoryAllocator::get().free(ptr); }

void TCB::threadWrapper(void *) {
    Riscv::popSppSpie();
    running->body(running->arg);
    thread_exit();
}

TCB::TCB(Body body, void *arg, Privilege p, uint64 timeSlice)
    : body(body),
      arg(arg),
      stack(body == nullptr ? nullptr : (uint64 *) MemoryAllocator::get().alloc(DEFAULT_STACK_SIZE)),
      context({
          (uint64) &threadWrapper,
          (uint64) ((uint8 *) stack + DEFAULT_STACK_SIZE),
      }),
      timeSlice(timeSlice),
      privilege(p),
      state(READY) {
}

void TCB::dispatch() {
    TCB* old = TCB::running;
    // timeSliceCounter = 0;
    // if (!old->isFinished() && !old->isBlocked() && old->getState() != SLEEPING) Scheduler::put(old);
    // !(state == finished) && !(state == blocked) && !(state == sleeping)
    // state != finished && state != blocked && state != sleeping
    if (old->getState() == READY || old->getState() == RUNNING) { Scheduler::put(old); }
    TCB::running = Scheduler::get();
    TCB::running->setState(RUNNING);
    TCB::contextSwitch(&old->context, &running->context);
}

void TCB::sleep(uint64 ticks) {
    if (ticks > 0) {
        // TCB::running->setState(State::SLEEPING);
        Sleep::sleep(TCB::running, ticks);
    }

    TCB::dispatch();
}
