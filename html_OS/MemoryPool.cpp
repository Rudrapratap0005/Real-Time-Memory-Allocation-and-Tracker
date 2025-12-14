#include "MemoryPool.h"
#include <iostream>
#include <cmath>

MemoryPool::MemoryPool() {
    pools.resize(NUM_POOLS);
    for (size_t i = 0; i < NUM_POOLS; ++i) {
        size_t blockSize = MIN_BLOCK_SIZE * (1 << i);
        initializePool(pools[i], blockSize);
    }
}

MemoryPool::~MemoryPool() {
    // Memory will be automatically freed when pools vector is destroyed
}

void MemoryPool::initializePool(Pool& pool, size_t blockSize) {
    pool.blockSize = blockSize;
    // Allocate memory for 1000 blocks per pool
    size_t totalSize = blockSize * 1000;
    pool.memory.resize(totalSize);
    pool.freeList = nullptr;

    // Initialize free list
    for (size_t i = 0; i < 1000; ++i) {
        Block* block = reinterpret_cast<Block*>(&pool.memory[i * blockSize]);
        block->next = pool.freeList;
        block->isFree = true;
        pool.freeList = block;
    }
}

size_t MemoryPool::roundUpToPowerOfTwo(size_t size) const {
    if (size <= MIN_BLOCK_SIZE) return MIN_BLOCK_SIZE;
    if (size > MAX_BLOCK_SIZE) return MAX_BLOCK_SIZE;

    size_t power = 1;
    while (power < size) {
        power *= 2;
    }
    return power;
}

size_t MemoryPool::getPoolIndex(size_t size) const {
    size_t blockSize = roundUpToPowerOfTwo(size);
    return static_cast<size_t>(std::log2(blockSize / MIN_BLOCK_SIZE));
}

void* MemoryPool::allocate(size_t size) {
    if (size == 0) return nullptr;
    
    size_t poolIndex = getPoolIndex(size);
    if (poolIndex >= pools.size()) {
        std::cerr << "Requested size too large: " << size << " bytes\n";
        return nullptr;
    }

    Pool& pool = pools[poolIndex];
    if (pool.freeList == nullptr) {
        std::cerr << "Pool " << poolIndex << " is out of memory\n";
        return nullptr;
    }

    Block* block = pool.freeList;
    pool.freeList = block->next;
    block->isFree = false;
    
    // Return the memory after the Block header
    return reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(block) + sizeof(Block));
}

void MemoryPool::deallocate(void* ptr) {
    if (!ptr) return;

    // Find the pool containing this pointer
    for (Pool& pool : pools) {
        uint8_t* blockStart = reinterpret_cast<uint8_t*>(ptr) - sizeof(Block);
        if (blockStart >= pool.memory.data() && 
            blockStart < pool.memory.data() + pool.memory.size()) {
            
            Block* block = reinterpret_cast<Block*>(blockStart);
            block->next = pool.freeList;
            block->isFree = true;
            pool.freeList = block;
            return;
        }
    }
    
    std::cerr << "Invalid pointer deallocation\n";
}

void MemoryPool::printPoolStats() const {
    std::cout << "Memory Pool Statistics:\n";
    for (size_t i = 0; i < pools.size(); ++i) {
        const Pool& pool = pools[i];
        size_t freeBlocks = 0;
        Block* current = pool.freeList;
        while (current) {
            freeBlocks++;
            current = current->next;
        }
        
        std::cout << "Pool " << i << " (" << pool.blockSize << " bytes): "
                  << "Free blocks: " << freeBlocks << "/1000\n";
    }
} 