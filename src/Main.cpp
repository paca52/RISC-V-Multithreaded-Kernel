
#include "../h/ConsoleDriver.hpp"
#include "../h/Main.hpp"
#include "../h/Riscv.hpp"
#include "../h/Scheduler.hpp"
#include "../h/syscall_c.h"
#include "../h/workers.hpp"
#include "../test/printing.hpp"

TCB* Main::kernel = nullptr;
TCB* Main::user = nullptr;
TCB* Main::console = nullptr;

extern void userMain();

void mainWrapper(void *) {
    userMain();
}

int main(void) {
    // MemoryAllocator::initialize();
    Riscv::w_stvec((uint64) &Riscv::supervisorTrap);

    Main::kernel    = TCB::create(nullptr, nullptr, TCB::SUPERVISOR);
    Main::console   = TCB::create(ConsoleDriver::consoleWrapper, nullptr, TCB::SUPERVISOR);
    Main::user      = TCB::create(mainWrapper, nullptr);

    TCB::running = Main::kernel;
    Scheduler::put(Main::console);
    Scheduler::put(Main::user);

    TCB::running->setState(TCB::State::BLOCKED);

    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);
    // printString("yo?");

    thread_dispatch();
    // while (Main::user->getState() != TCB::FINISHED) { }

    Riscv::stopEmulator();

    return 0;
}
