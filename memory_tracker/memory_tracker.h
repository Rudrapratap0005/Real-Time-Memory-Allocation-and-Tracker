#ifndef MEMORY_TRACKER_H
#define MEMORY_TRACKER_H

#include <stddef.h>
#include <pthread.h>
#include <execinfo.h>

#define MAX_CALLSTACK_DEPTH 16
#define HASH_SIZE 1024

// Memory allocation record structure
typedef struct {
    void* ptr;
    size_t size;
    time_t timestamp;
    void* callstack[MAX_CALLSTACK_DEPTH];
    size_t callstack_size;
    pthread_t thread_id;
} AllocationRecord;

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

// Function declarations
void* malloc(size_t size);
void free(void* ptr);
void* realloc(void* ptr, size_t size);
void* calloc(size_t nmemb, size_t size);

// Analysis functions
void init_analyzer(void);
void update_stats(size_t allocation_size, int is_allocation);
void analyze_leaks(void);
void generate_report(void);
void export_stats_json(const char* filename);
void start_periodic_analysis(void);
void setup_signal_handlers(void);
void cleanup_memory_tracker(void);

// Export allocation table for analysis
AllocationRecord** get_allocation_table(void);

// Memory tracking functions
void init_memory_tracker(void);
void cleanup_memory_tracker(void);
void* track_malloc(size_t size);
void track_free(void* ptr);
void* track_realloc(void* ptr, size_t size);
void* track_calloc(size_t nmemb, size_t size);

// Statistics functions
void get_memory_stats(MemoryStats* stats);

// Report generation functions
void generate_text_report(const char* filename);
void generate_html_report(const char* filename);
void generate_reports(const char* base_filename);

#endif // MEMORY_TRACKER_H 