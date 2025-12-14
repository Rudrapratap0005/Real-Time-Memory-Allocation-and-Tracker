#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "memory_tracker.h"

#define MAX_REPORT_LENGTH 4096
#define HTML_TEMPLATE "<!DOCTYPE html><html><head><title>Memory Allocation Report</title><style>body{font-family:Arial,sans-serif;margin:20px;background:#f5f5f5;} .container{max-width:1200px;margin:0 auto;background:white;padding:20px;border-radius:8px;box-shadow:0 2px 4px rgba(0,0,0,0.1);} h1{color:#2c3e50;border-bottom:2px solid #3498db;padding-bottom:10px;} .section{margin:20px 0;padding:15px;background:#f8f9fa;border-radius:5px;} .metric{display:inline-block;margin:10px;padding:10px;background:#e9ecef;border-radius:4px;min-width:200px;} .warning{color:#dc3545;font-weight:bold;} .success{color:#28a745;} .chart{width:100%;height:300px;margin:20px 0;}</style></head><body><div class='container'>"

void generate_text_report(const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Could not open report file %s\n", filename);
        return;
    }

    // Get current memory statistics
    MemoryStats stats;
    get_memory_stats(&stats);

    // Get current timestamp
    time_t now = time(NULL);
    char timestamp[26];
    ctime_s(timestamp, sizeof(timestamp), &now);

    // Generate report header
    fprintf(fp, "=== Memory Allocation Report ===\n");
    fprintf(fp, "Generated at: %s\n", timestamp);
    fprintf(fp, "================================\n\n");

    // Basic Statistics
    fprintf(fp, "Basic Statistics:\n");
    fprintf(fp, "----------------\n");
    fprintf(fp, "Total Allocations: %zu\n", stats.total_allocations);
    fprintf(fp, "Total Deallocations: %zu\n", stats.total_deallocations);
    fprintf(fp, "Current Active Allocations: %zu\n", stats.current_allocations);
    fprintf(fp, "Total Memory Allocated: %.2f MB\n", stats.total_bytes_allocated / (1024.0 * 1024.0));
    fprintf(fp, "Total Memory Freed: %.2f MB\n", stats.total_bytes_freed / (1024.0 * 1024.0));
    fprintf(fp, "Peak Memory Usage: %.2f MB\n", stats.peak_memory_usage / (1024.0 * 1024.0));
    fprintf(fp, "\n");

    // Memory Usage Analysis
    fprintf(fp, "Memory Usage Analysis:\n");
    fprintf(fp, "--------------------\n");
    double runtime = difftime(now, stats.start_time);
    if (runtime > 0) {
        fprintf(fp, "Runtime: %.2f seconds\n", runtime);
        fprintf(fp, "Allocation Rate: %.2f allocations/second\n", stats.total_allocations / runtime);
        fprintf(fp, "Deallocation Rate: %.2f deallocations/second\n", stats.total_deallocations / runtime);
        fprintf(fp, "Memory Allocation Rate: %.2f MB/second\n", 
                (stats.total_bytes_allocated / (1024.0 * 1024.0)) / runtime);
    }
    fprintf(fp, "\n");

    // Potential Issues
    fprintf(fp, "Potential Issues:\n");
    fprintf(fp, "----------------\n");
    if (stats.current_allocations > 0) {
        fprintf(fp, "WARNING: %zu allocations have not been freed\n", stats.current_allocations);
    }
    if (stats.total_bytes_allocated > stats.total_bytes_freed) {
        fprintf(fp, "WARNING: Potential memory leak detected\n");
        fprintf(fp, "Unfreed Memory: %.2f MB\n", 
                (stats.total_bytes_allocated - stats.total_bytes_freed) / (1024.0 * 1024.0));
    }
    fprintf(fp, "\n");

    // Detailed Allocation Information
    fprintf(fp, "Detailed Allocation Information:\n");
    fprintf(fp, "-------------------------------\n");
    AllocationRecord** table = get_allocation_table();
    for (size_t i = 0; i < HASH_SIZE; i++) {
        if (table[i]) {
            fprintf(fp, "Address: %p, Size: %.2f MB\n", 
                    table[i]->ptr, table[i]->size / (1024.0 * 1024.0));
            fprintf(fp, "Call Stack:\n");
            char** symbols = backtrace_symbols(table[i]->callstack, table[i]->callstack_size);
            if (symbols) {
                for (size_t j = 0; j < table[i]->callstack_size; j++) {
                    fprintf(fp, "  %s\n", symbols[j]);
                }
                free(symbols);
            }
            fprintf(fp, "\n");
        }
    }

    fclose(fp);
    printf("Text report generated successfully: %s\n", filename);
}

void generate_html_report(const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Could not open report file %s\n", filename);
        return;
    }

    // Get current memory statistics
    MemoryStats stats;
    get_memory_stats(&stats);

    // Get current timestamp
    time_t now = time(NULL);
    char timestamp[26];
    ctime_s(timestamp, sizeof(timestamp), &now);

    // Write HTML header and style
    fprintf(fp, HTML_TEMPLATE);
    fprintf(fp, "<h1>Memory Allocation Report</h1>");
    fprintf(fp, "<p>Generated at: %s</p>", timestamp);

    // Basic Statistics Section
    fprintf(fp, "<div class='section'><h2>Basic Statistics</h2>");
    fprintf(fp, "<div class='metric'>Total Allocations: %zu</div>", stats.total_allocations);
    fprintf(fp, "<div class='metric'>Total Deallocations: %zu</div>", stats.total_deallocations);
    fprintf(fp, "<div class='metric'>Current Active Allocations: %zu</div>", stats.current_allocations);
    fprintf(fp, "<div class='metric'>Total Memory Allocated: %.2f MB</div>", 
            stats.total_bytes_allocated / (1024.0 * 1024.0));
    fprintf(fp, "<div class='metric'>Total Memory Freed: %.2f MB</div>", 
            stats.total_bytes_freed / (1024.0 * 1024.0));
    fprintf(fp, "<div class='metric'>Peak Memory Usage: %.2f MB</div>", 
            stats.peak_memory_usage / (1024.0 * 1024.0));
    fprintf(fp, "</div>");

    // Memory Usage Analysis Section
    fprintf(fp, "<div class='section'><h2>Memory Usage Analysis</h2>");
    double runtime = difftime(now, stats.start_time);
    if (runtime > 0) {
        fprintf(fp, "<div class='metric'>Runtime: %.2f seconds</div>", runtime);
        fprintf(fp, "<div class='metric'>Allocation Rate: %.2f allocations/second</div>", 
                stats.total_allocations / runtime);
        fprintf(fp, "<div class='metric'>Deallocation Rate: %.2f deallocations/second</div>", 
                stats.total_deallocations / runtime);
        fprintf(fp, "<div class='metric'>Memory Allocation Rate: %.2f MB/second</div>", 
                (stats.total_bytes_allocated / (1024.0 * 1024.0)) / runtime);
    }
    fprintf(fp, "</div>");

    // Potential Issues Section
    fprintf(fp, "<div class='section'><h2>Potential Issues</h2>");
    if (stats.current_allocations > 0) {
        fprintf(fp, "<div class='metric warning'>%zu allocations have not been freed</div>", 
                stats.current_allocations);
    }
    if (stats.total_bytes_allocated > stats.total_bytes_freed) {
        fprintf(fp, "<div class='metric warning'>Potential memory leak detected</div>");
        fprintf(fp, "<div class='metric warning'>Unfreed Memory: %.2f MB</div>", 
                (stats.total_bytes_allocated - stats.total_bytes_freed) / (1024.0 * 1024.0));
    }
    fprintf(fp, "</div>");

    // Detailed Allocation Information Section
    fprintf(fp, "<div class='section'><h2>Detailed Allocation Information</h2>");
    AllocationRecord** table = get_allocation_table();
    for (size_t i = 0; i < HASH_SIZE; i++) {
        if (table[i]) {
            fprintf(fp, "<div class='metric'>");
            fprintf(fp, "<strong>Address:</strong> %p<br>", table[i]->ptr);
            fprintf(fp, "<strong>Size:</strong> %.2f MB<br>", 
                    table[i]->size / (1024.0 * 1024.0));
            fprintf(fp, "<strong>Call Stack:</strong><br>");
            char** symbols = backtrace_symbols(table[i]->callstack, table[i]->callstack_size);
            if (symbols) {
                for (size_t j = 0; j < table[i]->callstack_size; j++) {
                    fprintf(fp, "&nbsp;&nbsp;%s<br>", symbols[j]);
                }
                free(symbols);
            }
            fprintf(fp, "</div>");
        }
    }
    fprintf(fp, "</div>");

    // Close HTML
    fprintf(fp, "</div></body></html>");
    fclose(fp);
    printf("HTML report generated successfully: %s\n", filename);
}

// Function to generate both text and HTML reports
void generate_reports(const char* base_filename) {
    char text_filename[256];
    char html_filename[256];
    
    snprintf(text_filename, sizeof(text_filename), "%s.txt", base_filename);
    snprintf(html_filename, sizeof(html_filename), "%s.html", base_filename);
    
    generate_text_report(text_filename);
    generate_html_report(html_filename);
} 