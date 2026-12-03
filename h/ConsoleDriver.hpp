//
// Created by os on 6/22/26.
//

#ifndef KERNEL_CONSOLEDRIVER_HPP
#define KERNEL_CONSOLEDRIVER_HPP

#include "MemoryAllocator.hpp"
#include "SCB.hpp"
#include "../lib/hw.h"

class _buffer {
public:
    _buffer() : spaceAvailable(size), itemAvailable(0) {
    }

    void *operator new(size_t size) {
        return MemoryAllocator::get().alloc(size);
    }

    void operator delete(void *ptr) {
        MemoryAllocator::get().free(ptr);
    }

    bool isEmpty() const {
        return head == tail;
    }

    void put(char c) {
        spaceAvailable.wait();

        buffer[tail] = c;
        tail = (tail + 1) % size;

        itemAvailable.signal();
    }

    char get() {
        itemAvailable.wait();

        char c = buffer[head];
        head = (head + 1) % size;

        spaceAvailable.signal();
        return c;
    }

private:
    int head = 0;
    int tail = 0;
    static const int size = 1024;
    SCB spaceAvailable, itemAvailable;
    char buffer[size];
};

class ConsoleDriver {
public:
    static void consoleWrapper(void *arg);

    static uint64 r_console_status();

    static uint64 r_console_data();

    static void w_console_data(uint64 c);

    //ove f-je zovem u switch-u
    static void consolePutc();

    static char consoleGetc();

    //salji karaktere konzoli
    static void put();

    //uzimaj karaktere sa konzole
    static void get();

private:
    static _buffer *outputBuff;
    static _buffer *inputBuff;
};


#endif //KERNEL_CONSOLEDRIVER_HPP
