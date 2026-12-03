//
// Created by os on 6/22/26.
//

#ifndef KERNEL_MAIN_HPP
#define KERNEL_MAIN_HPP

#include "TCB.hpp"

class Main {
public:
    static TCB* kernel;
    static TCB* user;
    static TCB* console;
};

#endif //KERNEL_MAIN_HPP
