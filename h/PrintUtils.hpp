//
// Created by os on 6/22/26.
//

#ifndef KERNEL_PRINTUTILS_HPP
#define KERNEL_PRINTUTILS_HPP

#include "../lib/hw.h"

namespace  PrintUtils {
    void print(const char*);
    void print(uint64 num, uint8 base);
};


#endif //KERNEL_PRINTUTILS_HPP
