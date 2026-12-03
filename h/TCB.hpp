//
// Created by os on 6/22/26.
//

#ifndef KERNEL_TCB_HPP
#define KERNEL_TCB_HPP

#include "../lib/hw.h"

class TCB {
public:
    enum Privilege { USER, SUPERVISOR };

    enum State { FINISHED, BLOCKED, READY, SLEEPING, RUNNING };

    using Body = void (*)(void *);

    static TCB *running;

    static void dispatch();

    static TCB *create(Body body, void *arg, Privilege p = Privilege::USER, uint64 timeSlice = DEFAULT_TIME_SLICE) {
        return new TCB(body, arg, p, timeSlice);
    }

    static void sleep(time_t ticks);

    Privilege getPrivilege() const { return privilege; }

    void setPrivilege(Privilege p) { this->privilege = p; }

    State getState() const { return state; }

    void setState(State state) { this->state = state; }

    uint64 getTimeSlice() const { return timeSlice; }

    bool isFinished() const { return state == FINISHED; }

    bool isBlocked() const { return state == BLOCKED; }

    ~TCB() { delete stack; }

    void *operator new(size_t size);

    void *operator new[](size_t size);

    void operator delete(void *ptr);

    void operator delete[](void *ptr);

private:
    struct Context {
        uint64 ra;
        uint64 sp;
    };

    TCB(Body body, void *arg, Privilege p = Privilege::USER, uint64 timeSlice = DEFAULT_TIME_SLICE);

    Body body;
    void *arg;
    uint64 *stack;
    Context context;
    uint64 timeSlice;
    Privilege privilege;
    State state;

    uint64 fp;

    friend class Riscv;

    static void threadWrapper(void *);

    static void contextSwitch(Context *, Context *);

    static uint64 timeSliceCounter;
    static uint64 constexpr DEFAULT_TIME_SLICE = 2;
};


#endif //KERNEL_TCB_HPP
