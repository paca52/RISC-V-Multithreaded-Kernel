//
// Created by os on 6/22/26.
//

#include "../h/Riscv.hpp"
#include "../h/syscall_c.h"
#include "../lib/console.h"
#include "../h/MemoryAllocator.hpp"
#include "../h/Scheduler.hpp"
#include "../h/Sleep.hpp"
#include "../h/SCB.hpp"
#include "../h/ConsoleDriver.hpp"

#include "../test/printing.hpp" //koristim njihov print da lakse pratim sta se desava

void Riscv::popSppSpie() {
    if (TCB::running->getPrivilege() == TCB::SUPERVISOR) ms_sstatus(SSTATUS_SPP);
    else mc_sstatus(SSTATUS_SPP);
    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile("sret");
}

void Riscv::handleSyscall() {
    uint64 volatile sepc = r_sepc() + 4;
    uint64 volatile sstatus = r_sstatus();
    uint64 volatile opCode = r_stack_a0();

    switch (opCode) {
        case MEM_ALLOC: {
            uint64 size = Riscv::r_stack_a1();
            uint64 ret = (uint64) MemoryAllocator::get().alloc(size);
            Riscv::w_stack_a0(ret);
            break;
        }

        case MEM_FREE: {
            void *ptr = (void *) Riscv::r_stack_a1();
            MemoryAllocator::get().free(ptr);
            break;
        }

        case THREAD_START: {
            TCB *handle = (TCB *) Riscv::r_stack_a1();
            Scheduler::put(handle);
            break;
        }

        case THREAD_CREATE_WITHOUT_STARTING: {
            TCB **handle = (TCB **) Riscv::r_stack_a1();
            TCB::Body body = (TCB::Body) Riscv::r_stack_a2();
            void *arg = (void *) Riscv::r_stack_a3();
            int retval;

            *handle = TCB::create(body, arg);
            if (*handle != nullptr) {
                // Scheduler::put(*handle);
                retval = 0;
                Riscv::w_stack_a0(retval);
                break;
            }
            //ako alokacija ne uspe
            retval = -2;
            Riscv::w_stack_a0(retval);
            break;
        }

        case THREAD_CREATE: {
            TCB **handle = (TCB **) Riscv::r_stack_a1();
            TCB::Body body = (TCB::Body) Riscv::r_stack_a2();
            void *arg = (void *) Riscv::r_stack_a3();
            int retval;

            *handle = TCB::create(body, arg);
            if (*handle != nullptr) {
                Scheduler::put(*handle);
                retval = 0;
                Riscv::w_stack_a0(retval);
                break;
            }
            //ako alokacija ne uspe
            retval = -2;
            Riscv::w_stack_a0(retval);
            break;
        }

        case THREAD_EXIT: {
            TCB::running->setState(TCB::FINISHED);
            Riscv::w_stack_a0(0);
            TCB::dispatch();
            break;
        }

        case THREAD_DISPATCH: {
            TCB::dispatch();
            break;
        }

        case SEM_OPEN: {
            sem_t *handle = (sem_t *) Riscv::r_stack_a1();
            unsigned init = (unsigned) Riscv::r_stack_a2();
            *handle = SCB::create(init);
            if (*handle == nullptr) {
                w_stack_a0(-1);
            }
            w_stack_a0(0);
            break;
        }

        case SEM_CLOSE: {
            sem_t handle = (sem_t) Riscv::r_stack_a1();
            w_stack_a0(handle->close());
            break;
        }

        case SEM_WAIT: {
            sem_t handle = (sem_t) Riscv::r_stack_a1();
            w_stack_a0(handle->wait());
            break;
        }

        case SEM_SIGNAL: {
            sem_t handle = (sem_t) Riscv::r_stack_a1();
            w_stack_a0(handle->signal());
            break;
        }

        case SEM_WAIT_N: {
            unsigned n = (unsigned) Riscv::r_stack_a2();
            sem_t handle = (sem_t) Riscv::r_stack_a1();

            w_stack_a0(handle->waitN(n));
            break;
        }

        case SEM_SIGNAL_N: {
            unsigned n = (unsigned) Riscv::r_stack_a2();
            sem_t handle = (sem_t) Riscv::r_stack_a1();

            w_stack_a0(handle->signalN(n));
            break;
        }

        case TIME_SLEEP: {
            time_t time = (time_t) Riscv::r_stack_a1();
            TCB::sleep(time);
            break;
        }

        case GETC: {
            ConsoleDriver::consoleGetc();
            break;
        }

        case PUTC: {
            ConsoleDriver::consolePutc();
            break;
        }
        default: break;
    }

    w_sstatus(sstatus);
    w_sepc(sepc);
}

void Riscv::handleConsoleInterrupt() {
    int irq = plic_claim();
    if (irq == 10) ConsoleDriver::get(); //ako je prekid od konzole
    plic_complete(irq);
}

void Riscv::handleSupervisorTrap() {
    uint64 fp = TCB::running->fp;
    TCB::running->fp = r_sscratch();

    uint64 scause = r_scause();
    if (scause == USER_ECALL || scause == SYSTEM_ECALL) handleSyscall();
    else if (scause == TIMER_INT) handleTimerInterrupt();
    else if (scause == EXTERNAL_HARDWARE_INT) handleConsoleInterrupt();
    else {
        printInt(r_scause());
        stopEmulator(); //signali greske
    }

    TCB::running->fp = fp;
}

void Riscv::stopEmulator() {
    __asm__ volatile ("mv t6, %0" : : "r" (0x100000)); //moze i koristeci li, jos je lakse
    __asm__ volatile ("mv t5, %0" : : "r" (0x5555));
    __asm__ volatile ("sw t5, 0(t6)");
}

void Riscv::handleTimerInterrupt() {
    uint64 volatile sepc = r_sepc();
    uint64 volatile sstatus = r_sstatus();
    mc_sip(SIP_SSIP);

    // SleepingQueue::timerQueueUpdate();
    Sleep::wakeup();
    // SCB::semaphoreTimerUpdate();

    TCB::timeSliceCounter++;
    if (TCB::timeSliceCounter >= TCB::running->getTimeSlice()) {
        TCB::timeSliceCounter = 0;
        TCB::dispatch();
    }

    w_sstatus(sstatus);
    w_sepc(sepc);
}

void Riscv::_getc() {
    char c = __getc();
    w_stack_a0(c);
}

void Riscv::_putc() {
    char c = r_stack_a1();
    __putc(c);
}

/*
uint64 Riscv::ecall(uint64 code, uint64 arg1, uint64 arg2, uint64 arg3, uint64 arg4) {
    __asm__ volatile ("ecall");
    uint64 ret;
    __asm__ volatile ("mv %0, a0" : "=r"(ret));
    return ret;
}

*/
