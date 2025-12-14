#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <dlfcn.h>
#include <execinfo.h>
#include <unistd.h>

// Thread-local storage for tracking
static __thread int in_hook = 0;

// Original memory functions
static void* (*original_malloc)(size_t size) = NULL;
static void (*original_free)(void* ptr) = NULL;
static void* (*original_realloc)(void* ptr, size_t size) = NULL;
static void* (*original_calloc)(size_t nmemb, size_t size) = NULL;

// Memory allocation record structure
typedef struct {
    void* ptr;
    size_t size;
    time_t timestamp;
    void* callstack[16];
    size_t callstack_size;
    pthread_t thread_id;
} AllocationRecord;

// Thread-safe hash table for tracking allocations
#define HASH_SIZE 1024
static AllocationRecord* allocation_table[HASH_SIZE];
static pthread_mutex_t table_mutex = PTHREAD_MUTEX_INITIALIZER;

// Hash function for the allocation table
static size_t hash_ptr(void* ptr) {
    return ((size_t)ptr) % HASH_SIZE;
}

// Record allocation
static void record_allocation(void* ptr, size_t size) {
    if (!ptr || in_hook) return;
    
    in_hook = 1;
    pthread_mutex_lock(&table_mutex);
    
    size_t index = hash_ptr(ptr);
    AllocationRecord* record = malloc(sizeof(AllocationRecord));
    
    if (record) {
        record->ptr = ptr;
        record->size = size;
        record->timestamp = time(NULL);
        record->callstack_size = backtrace(record->callstack, 16);
        record->thread_id = pthread_self();
        
        // Store in hash table
        allocation_table[index] = record;
    }
    
    pthread_mutex_unlock(&table_mutex);
    in_hook = 0;
}

// Record deallocation
static void record_deallocation(void* ptr) {
    if (!ptr || in_hook) return;
    
    in_hook = 1;
    pthread_mutex_lock(&table_mutex);
    
    size_t index = hash_ptr(ptr);
    if (allocation_table[index] && allocation_table[index]->ptr == ptr) {
        free(allocation_table[index]);
        allocation_table[index] = NULL;
    }
    
    pthread_mutex_unlock(&table_mutex);
    in_hook = 0;
}

// Hooked memory functions
void* malloc(size_t size) {
    if (!original_malloc) {
        original_malloc = dlsym(RTLD_NEXT, "malloc");
    }
    
    void* ptr = original_malloc(size);
    if (ptr) {
        record_allocation(ptr, size);
    }
    return ptr;
}

void free(void* ptr) {
    if (!original_free) {
        original_free = dlsym(RTLD_NEXT, "free");
    }
    
    record_deallocation(ptr);
    original_free(ptr);
}

void* realloc(void* ptr, size_t size) {
    if (!original_realloc) {
        original_realloc = dlsym(RTLD_NEXT, "realloc");
    }
    
    void* new_ptr = original_realloc(ptr, size);
    if (new_ptr && new_ptr != ptr) {
        record_deallocation(ptr);
        record_allocation(new_ptr, size);
    }
    return new_ptr;
}

void* calloc(size_t nmemb, size_t size) {
    if (!original_calloc) {
        original_calloc = dlsym(RTLD_NEXT, "calloc");
    }
    
    void* ptr = original_calloc(nmemb, size);
    if (ptr) {
        record_allocation(ptr, nmemb * size);
    }
    return ptr;
}

// Export allocation table for analysis
AllocationRecord** get_allocation_table() {
    return allocation_table;
}

// Cleanup function
void cleanup_memory_tracker() {
    pthread_mutex_lock(&table_mutex);
    for (size_t i = 0; i < HASH_SIZE; i++) {
        if (allocation_table[i]) {
            free(allocation_table[i]);
            allocation_table[i] = NULL;
        }
    }
    pthread_mutex_unlock(&table_mutex);
} 