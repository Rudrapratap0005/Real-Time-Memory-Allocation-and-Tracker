#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <execinfo.h>
#include <signal.h>
#include "memory_hook.h"

// Analysis configuration
#define LEAK_THRESHOLD 1024 * 1024  // 1MB
#define ANALYSIS_INTERVAL 5  // seconds
#define MAX_CALLSTACK_DEPTH 16

// Statistics structure
typedef struct {
    size_t total_allocations;
    size_t total_deallocations;
    size_t current_allocations;
    size_t total_bytes_allocated;
    size_t total_bytes_freed;
    size_t peak_memory_usage;
    time_t start_time;
    time_t last_analysis_time;
} MemoryStats;

static MemoryStats stats = {0};
static pthread_mutex_t stats_mutex = PTHREAD_MUTEX_INITIALIZER;

// Initialize analyzer
void init_analyzer() {
    pthread_mutex_lock(&stats_mutex);
    stats.start_time = time(NULL);
    stats.last_analysis_time = stats.start_time;
    pthread_mutex_unlock(&stats_mutex);
}

// Update statistics
void update_stats(size_t allocation_size, int is_allocation) {
    pthread_mutex_lock(&stats_mutex);
    
    if (is_allocation) {
        stats.total_allocations++;
        stats.current_allocations++;
        stats.total_bytes_allocated += allocation_size;
        if (stats.total_bytes_allocated - stats.total_bytes_freed > stats.peak_memory_usage) {
            stats.peak_memory_usage = stats.total_bytes_allocated - stats.total_bytes_freed;
        }
    } else {
        stats.total_deallocations++;
        stats.current_allocations--;
        stats.total_bytes_freed += allocation_size;
    }
    
    pthread_mutex_unlock(&stats_mutex);
}

// Analyze potential memory leaks
void analyze_leaks() {
    AllocationRecord** table = get_allocation_table();
    size_t total_leaked = 0;
    
    for (size_t i = 0; i < HASH_SIZE; i++) {
        if (table[i]) {
            total_leaked += table[i]->size;
        }
    }
    
    if (total_leaked > LEAK_THRESHOLD) {
        printf("WARNING: Potential memory leak detected!\n");
        printf("Total leaked memory: %zu bytes\n", total_leaked);
        
        // Print call stacks for leaked allocations
        for (size_t i = 0; i < HASH_SIZE; i++) {
            if (table[i]) {
                printf("\nLeaked allocation at %p (size: %zu bytes)\n", 
                       table[i]->ptr, table[i]->size);
                printf("Call stack:\n");
                
                char** symbols = backtrace_symbols(table[i]->callstack, 
                                                 table[i]->callstack_size);
                if (symbols) {
                    for (size_t j = 0; j < table[i]->callstack_size; j++) {
                        printf("  %s\n", symbols[j]);
                    }
                    free(symbols);
                }
            }
        }
    }
}

// Generate memory usage report
void generate_report() {
    pthread_mutex_lock(&stats_mutex);
    
    time_t current_time = time(NULL);
    double runtime = difftime(current_time, stats.start_time);
    
    printf("\n=== Memory Usage Report ===\n");
    printf("Runtime: %.2f seconds\n", runtime);
    printf("Total allocations: %zu\n", stats.total_allocations);
    printf("Total deallocations: %zu\n", stats.total_deallocations);
    printf("Current allocations: %zu\n", stats.current_allocations);
    printf("Total bytes allocated: %zu\n", stats.total_bytes_allocated);
    printf("Total bytes freed: %zu\n", stats.total_bytes_freed);
    printf("Peak memory usage: %zu bytes\n", stats.peak_memory_usage);
    
    if (runtime > 0) {
        printf("Allocation rate: %.2f allocations/second\n", 
               stats.total_allocations / runtime);
        printf("Deallocation rate: %.2f deallocations/second\n", 
               stats.total_deallocations / runtime);
    }
    
    pthread_mutex_unlock(&stats_mutex);
}

// Export statistics in JSON format
void export_stats_json(const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return;
    
    pthread_mutex_lock(&stats_mutex);
    
    fprintf(fp, "{\n");
    fprintf(fp, "  \"runtime\": %.2f,\n", 
            difftime(time(NULL), stats.start_time));
    fprintf(fp, "  \"total_allocations\": %zu,\n", stats.total_allocations);
    fprintf(fp, "  \"total_deallocations\": %zu,\n", stats.total_deallocations);
    fprintf(fp, "  \"current_allocations\": %zu,\n", stats.current_allocations);
    fprintf(fp, "  \"total_bytes_allocated\": %zu,\n", stats.total_bytes_allocated);
    fprintf(fp, "  \"total_bytes_freed\": %zu,\n", stats.total_bytes_freed);
    fprintf(fp, "  \"peak_memory_usage\": %zu\n", stats.peak_memory_usage);
    fprintf(fp, "}\n");
    
    pthread_mutex_unlock(&stats_mutex);
    fclose(fp);
}

// Periodic analysis thread
static void* analysis_thread(void* arg) {
    while (1) {
        analyze_leaks();
        generate_report();
        sleep(ANALYSIS_INTERVAL);
    }
    return NULL;
}

// Start periodic analysis
void start_periodic_analysis() {
    pthread_t thread;
    pthread_create(&thread, NULL, analysis_thread, NULL);
    pthread_detach(thread);
}

// Signal handler for cleanup
static void cleanup_handler(int signum) {
    printf("\nReceived signal %d. Cleaning up...\n", signum);
    generate_report();
    cleanup_memory_tracker();
    exit(0);
}

// Setup signal handlers
void setup_signal_handlers() {
    signal(SIGINT, cleanup_handler);
    signal(SIGTERM, cleanup_handler);
    signal(SIGSEGV, cleanup_handler);
} 