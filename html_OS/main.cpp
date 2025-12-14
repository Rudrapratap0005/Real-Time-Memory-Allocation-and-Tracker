#include "MemoryPool.h"
#include <iostream>

int main() {
    MemoryPool pool;
    
    // Print initial pool statistics
    std::cout << "Initial pool state:\n";
    pool.printPoolStats();
    
    // Test allocations of different sizes
    std::cout << "\nTesting allocations:\n";
    
    // Allocate 10 bytes (will use 16B pool)
    void* ptr1 = pool.allocate(10);
    std::cout << "Allocated 10 bytes at: " << ptr1 << "\n";
    
    // Allocate 25 bytes (will use 32B pool)
    void* ptr2 = pool.allocate(25);
    std::cout << "Allocated 25 bytes at: " << ptr2 << "\n";
    
    // Allocate 100 bytes (will use 128B pool)
    void* ptr3 = pool.allocate(100);
    std::cout << "Allocated 100 bytes at: " << ptr3 << "\n";
    
    // Print pool statistics after allocations
    std::cout << "\nPool state after allocations:\n";
    pool.printPoolStats();
    
    // Test deallocations
    std::cout << "\nTesting deallocations:\n";
    pool.deallocate(ptr1);
    std::cout << "Deallocated 10 bytes\n";
    
    pool.deallocate(ptr2);
    std::cout << "Deallocated 25 bytes\n";
    
    pool.deallocate(ptr3);
    std::cout << "Deallocated 100 bytes\n";
    
    // Print final pool statistics
    std::cout << "\nFinal pool state:\n";
    pool.printPoolStats();
    
    return 0;
} 