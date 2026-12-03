//
// Created by os on 6/13/26.
//

#ifndef PROJECT_BASE_V1_1_SCHEDULER_H
#define PROJECT_BASE_V1_1_SCHEDULER_H

#include "List.hpp"
#include "TCB.hpp"

class Scheduler {
public:
    static void put(TCB*);
    static TCB *get();
    static bool empty();
    static void print();
private:
    static List<TCB> threadList;
};


#endif //PROJECT_BASE_V1_1_SCHEDULER_H
