//
// Created by os on 6/22/26.
//

#include "../h/workers.hpp"
#include "../lib/hw.h"
#include "../h/PrintUtils.hpp"

using PrintUtils::print;

/*
uint64 fibonacci(uint64 n) {
    if (n == 0 || n == 1) { return n; }
    if (n % 4 == 0) {
        //printString("fibonacci yield\n");
        thread_dispatch();
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}
void workerA(void* arg)
{
    uint8 i = 0;
    for (; i < 3; i++)
    {
        printString("A: i=");
        printInt(i);
        printString("\n");
    }

    printString("A: yield\n");
    __asm__ ("li t1, 7");
    thread_dispatch();

    uint64 t1 = 0;
    __asm__ ("mv %[t1], t1" : [t1] "=r"(t1));

    printString("A: t1=");
    printInt(t1);
    printString("\n");



    uint64 result = fibonacci(20);
    printString("A: fibonaci=");
    printInt(result);
    printString("\n");

    for (; i < 6; i++)
    {
        printString("A: i=");
        printInt(i);
        printString("\n");
    }

    printString("A done\n");
    thread_dispatch();
}

void workerB(void* arg)
{
    uint8 i = 10;
    for (; i < 13; i++)
    {
        printString("B: i=");
        printInt(i);
        printString("\n");
    }

    printString("B: yield\n");
    __asm__ ("li t1, 5");
    thread_dispatch();


    uint64 result = fibonacci(23);
    printString("B: fibonaci=");
    printInt(result);
    printString("\n");

    for (; i < 16; i++)
    {
        printString("B: i=");
        printInt(i);
        printString("\n");
    }

    printString("B done\n");
    thread_dispatch();
}

*/
void workerA(void* arg) {
#if DEBUG_PRINT_USER
    print("sstatus=");
    print(ABI::r_sstatus(), 2);
    print("\n");
#endif
    // int counter = 0;
    for (uint64 i = 0; i < 5000000; i++) {
        for (int k = 0; k < 100; ++k);
        if (i % 100000 == 0) {
            // counter++;
            print("A: ");
            print(i, 10);
            print("\n");
            // time_sleep(1);
        }
    }

    print("A done\n");
}

void workerB(void* arg) {
    // int counter = 0;
    for (uint64 i = 0; i < 5000000; i++) {
        for (int k = 0; k < 100; ++k);
        if (
            i % 120000 == 0) {
            print("B: ");
            print(i, 10);
            print("\n");
        }
    }

    print("B done\n");
}
