#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <vector>
#include <cstdint>
#include <memory>

class MemoryPool {
private:
    static constexpr size_t MIN_BLOCK_SIZE = 16;  // Minimum block size (16 bytes)
    static constexpr size_t MAX_BLOCK_SIZE = 4096; // Maximum block size (4KB)
    static constexpr size_t NUM_POOLS = 9;         // Number of pools (16B to 4KB)

    struct Block {
        Block* next;
        bool isFree;
    };

    struct Pool {
        std::vector<uint8_t> memory;
        Block* freeList;
        size_t blockSize;
    };

    std::vector<Pool> pools;

    // Helper functions
    size_t getPoolIndex(size_t size) const;
    size_t roundUpToPowerOfTwo(size_t size) const;
    void initializePool(Pool& pool, size_t blockSize);

public:
    MemoryPool();
    ~MemoryPool();

    void* allocate(size_t size);
    void deallocate(void* ptr);
    void printPoolStats() const;
};

#endif // MEMORY_POOL_H 