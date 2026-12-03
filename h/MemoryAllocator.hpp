//
// Created by os on 6/19/26.
//

#ifndef PROJECT_BASE_V1_1_MEMORYALLOCATOR_H
#define PROJECT_BASE_V1_1_MEMORYALLOCATOR_H

#include "../lib/hw.h"

// singleton class used for managing memory allocations
class MemoryAllocator {
public:
    // delete the copy constructor
    MemoryAllocator(const MemoryAllocator &) = delete;

    // delete the copy assignment operator
    MemoryAllocator &operator=(const MemoryAllocator &) = delete;

    // returns the MemoryAllocator instance
    static MemoryAllocator &get();

    // allocates a new chunk of memory using the first fit algorithm
    void *alloc(size_t number_of_bytes);

    // frees the chunk of memory previously allocated with mem_alloc
    long free(void *allocated_chunk);

    // for testing the memory allocator
    void *get_free_head() const { return free_head; }

private:
    struct BlockHeader {
        BlockHeader *next;
        size_t size_in_bytes;
    };

    MemoryAllocator() {
        this->initialize();
    };

    ~MemoryAllocator() = default;

    void initialize();

    // tries to merge the current free block with the next one
    bool try_to_merge(BlockHeader *header);

    BlockHeader *free_head;
    size_t start_address;
    size_t end_address;
};

#endif //PROJECT_BASE_V1_1_MEMORYALLOCATOR_H
