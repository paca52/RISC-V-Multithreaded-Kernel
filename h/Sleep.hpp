//
// Created by os on 6/21/26.
//

#ifndef PROJECT_BASE_V1_1_SLEEP_H
#define PROJECT_BASE_V1_1_SLEEP_H

#include "List.hpp"
#include "SortedList.hpp"
#include "TCB.hpp"
#include "../lib/hw.h"

class Sleep {
public:
    static void sleep(TCB *thread, uint64 ticks);
    static void wakeup();
private:
    struct Node {
        TCB *thread;
        uint64 wakeUpTick;
    };

    struct CompareTimeToWake {
        bool operator()(Node *a, Node *b) const {
            return a->wakeUpTick < b->wakeUpTick;
        }
    };

    static SortedList<Sleep::Node, CompareTimeToWake> sleeping;
    static uint64 ticksNow;
};


#endif //PROJECT_BASE_V1_1_SLEEP_H
