//
// Created by os on 6/22/26.
//

#include "../h/PrintUtils.hpp"
#include "../h/syscall_c.h"

void PrintUtils::print(const char *str) {
    while (*str) {
        putc(*str++);
    }
}

void PrintUtils::print(uint64 num, uint8 base) {
    if (num == 0) {
        putc('0');
        return;
    }
    if (num < 0) {
        putc('-');
        num = num * -1;
    }
    char buffer[66];
    uint8 i = 0;

    static const char *digits = "0123456789ABCDF";

    while (num > 0 && i < 64) {
        buffer[i++] = digits[num % base];
        num /= base;
    }

    if (base == 16) {
        buffer[i++] = 'x';
        buffer[i++] = '0';
    } else if (base == 2) {
        buffer[i++] = 'b';
        buffer[i++] = '0';
    }

    while (i--) {
        putc(buffer[i]);
    }
}

