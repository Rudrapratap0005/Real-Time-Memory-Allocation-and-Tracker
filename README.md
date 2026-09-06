# 🧠 Real-Time Memory Allocation & Tracker

<p align="center">
  <img src="https://readme-typing-svg.demolab.com/?font=Fira+Code&weight=600&size=25&duration=3000&pause=1000&color=36BCF7&center=true&vCenter=true&width=900&height=55&lines=Real-Time+Memory+Allocation+%26+Tracking;Operating+Systems+Memory+Management;Memory+Pools+%7C+Allocation+Strategies+%7C+Leak+Analysis" alt="Typing SVG" />
</p>

<p align="center">
  A systems-oriented project combining native memory-allocation tracking in C,
  a custom C++ memory pool, and an interactive browser-based memory-management simulator.
</p>

<p align="center">
  <a href="https://github.com/Rudrapratap0005/Real-Time-Memory-Allocation-and-Tracker">
    <img src="https://img.shields.io/badge/💻%20GitHub-Repository-black?style=for-the-badge&logo=github" alt="GitHub Repository"/>
  </a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C-Memory%20Tracking-A8B9CC?style=flat-square&logo=c"/>
  <img src="https://img.shields.io/badge/C%2B%2B-Memory%20Pool-00599C?style=flat-square&logo=cplusplus"/>
  <img src="https://img.shields.io/badge/JavaScript-Simulation-F7DF1E?style=flat-square&logo=javascript&logoColor=black"/>
  <img src="https://img.shields.io/badge/Chart.js-Visualization-FF6384?style=flat-square&logo=chartdotjs&logoColor=white"/>
  <img src="https://img.shields.io/badge/GCC-Build-427819?style=flat-square"/>
  <img src="https://img.shields.io/badge/Make-Build%20System-427819?style=flat-square"/>
</p>

---

## 🚀 Project Overview

**Real-Time Memory Allocation & Tracker** is an Operating Systems and systems-programming project that explores memory management from multiple perspectives.

The project contains three major components:

```text
┌─────────────────────────────────────────────────────────┐
│       REAL-TIME MEMORY ALLOCATION & TRACKER             │
└───────────────────────┬─────────────────────────────────┘
                        │
          ┌─────────────┼─────────────┐
          │             │             │
          ▼             ▼             ▼
   Native Tracker   Memory Pool   Web Simulator
       C               C++        HTML/CSS/JS
          │             │             │
          ▼             ▼             ▼
    Allocation      Free Lists    Allocation
     Tracking      Block Pools    Strategies
          │             │             │
          ▼             ▼             ▼
    Leak Analysis   Pool Stats     Visualization
          │             │             │
          └─────────────┼─────────────┘
                        ▼
              Memory Management Insights
```

### The project focuses on:

* Dynamic memory allocation
* Memory deallocation
* Allocation tracking
* Memory leak analysis
* Memory statistics
* Thread synchronization
* Call-stack tracking
* Memory pools
* Free lists
* Page-based memory simulation
* Segmentation concepts
* Allocation strategies
* Fragmentation analysis
* Performance measurement

---

# 🎯 Project Goals

The main goal is to provide a practical way to understand what happens when memory is allocated and released.

Instead of studying memory management only theoretically, this project demonstrates:

```text
Allocation
    ↓
Tracking
    ↓
Analysis
    ↓
Statistics
    ↓
Leak Detection
    ↓
Visualization
```

It combines **low-level C programming**, **C++ memory management**, and **browser-based visualization** in one project.

---

# 🧩 Project Components

| Component             | Technology  | Purpose                                                |
| --------------------- | ----------- | ------------------------------------------------------ |
| Native Memory Tracker | C           | Track dynamic memory operations                        |
| Allocation Analyzer   | C           | Calculate memory statistics and detect potential leaks |
| Report Generator      | C           | Generate memory reports                                |
| Memory Pool           | C++         | Manage fixed-size memory blocks using free lists       |
| Memory Simulator      | JavaScript  | Simulate pages, segments and allocation strategies     |
| Dashboard             | HTML/CSS/JS | Visualize memory state and performance                 |
| Charts                | Chart.js    | Display memory usage and analysis                      |

---

# 🔍 1. Native Memory Tracker

The `memory_tracker/` module is the low-level component of the project.

It intercepts common memory-management functions:

```text
malloc()
calloc()
realloc()
free()
```

The implementation resolves the original allocation functions using dynamic symbol lookup and then records the allocation information.

---

## 📌 Allocation Tracking

Every tracked allocation can contain:

```text
┌──────────────────────────────┐
│      Allocation Record       │
├──────────────────────────────┤
│ Memory Pointer               │
│ Allocation Size              │
│ Timestamp                   │
│ Call Stack                   │
│ Thread ID                   │
└──────────────────────────────┘
```

The current implementation stores up to **16 call-stack entries** for an allocation record.

---

# 🗃️ Hash-Table Based Tracking

Allocation records are stored in a hash-table-like structure containing **1024 slots**.

The pointer address is converted into an index:

```text
Memory Pointer
      │
      ▼
 Hash Function
      │
      ▼
 Table Index
      │
      ▼
Allocation Record
```

The tracking table is protected using a POSIX mutex to coordinate access to shared tracking data.

---

# 🧵 Thread-Safe Tracking

The native tracker uses:

```text
pthread_mutex_t
```

to protect the allocation table.

The flow is:

```text
Memory Operation
      │
      ▼
Tracking Function
      │
      ▼
Acquire Mutex
      │
      ▼
Update Allocation Table
      │
      ▼
Release Mutex
```

The implementation also uses thread-local state to prevent recursive tracking while the tracker itself performs memory operations.

---

# 🔄 Allocation Lifecycle

```text
             malloc(size)
                  │
                  ▼
          Original malloc()
                  │
                  ▼
             Get Pointer
                  │
                  ▼
          Record Allocation
                  │
        ┌─────────┼─────────┐
        ▼         ▼         ▼
      Size    Timestamp   Thread ID
                  │
                  ▼
              Hash Table
```

For `free()`:

```text
free(pointer)
     │
     ▼
Find Allocation
     │
     ▼
Remove Record
     │
     ▼
Original free()
```

For `realloc()` the tracker handles the pointer transition when a new pointer is returned.

---

# 🚨 2. Memory Leak Analysis

The `allocation_analyzer.c` module analyzes currently tracked allocations.

The project defines:

```text
Leak Threshold = 1 MB
Analysis Interval = 5 seconds
Maximum Call Stack Depth = 16
```

These values are defined directly in the analyzer implementation.

---

## Leak Detection Flow

```text
Tracked Allocations
        │
        ▼
Scan Allocation Table
        │
        ▼
Calculate Unreleased Memory
        │
        ▼
Compare With Threshold
        │
   ┌────┴────┐
   │         │
 Below      Above
   │         │
   ▼         ▼
Continue   Warning
Tracking     │
             ▼
       Leak Information
             │
             ▼
        Call Stack
```

When the tracked unreleased memory exceeds the configured threshold, the analyzer prints a potential leak warning and associated allocation information.

> **Note:** The implementation reports **potential memory leaks** based on currently tracked allocations. It should not be interpreted as a complete formal proof that every reported allocation is a program bug.

---

# 📊 3. Memory Statistics

The analyzer maintains a `MemoryStats` structure containing:

| Metric                | Meaning                            |
| --------------------- | ---------------------------------- |
| Total Allocations     | Number of allocation operations    |
| Total Deallocations   | Number of deallocation operations  |
| Current Allocations   | Currently tracked allocation count |
| Total Bytes Allocated | Cumulative allocated memory        |
| Total Bytes Freed     | Cumulative freed memory            |
| Peak Memory Usage     | Highest observed active memory     |
| Start Time            | Analyzer start time                |
| Last Analysis Time    | Most recent analysis timestamp     |

These statistics are updated under a mutex.

---

# 📈 4. Performance Analysis

The report generator calculates runtime-based metrics including:

```text
Runtime
Allocation Rate
Deallocation Rate
Memory Allocation Rate
Peak Memory Usage
```

For example:

```text
Runtime
   +
Total Allocations
   │
   ▼
Allocation Rate

Runtime
   +
Total Deallocations
   │
   ▼
Deallocation Rate
```

The generated report also checks for allocations that remain unfreed and reports potential unfreed memory.

---

# 📄 5. Memory Reports

The project contains a dedicated `report_generator.c`.

The report includes:

```text
┌─────────────────────────────────┐
│     MEMORY ALLOCATION REPORT    │
├─────────────────────────────────┤
│ Total Allocations               │
│ Total Deallocations             │
│ Current Allocations             │
│ Total Memory Allocated          │
│ Total Memory Freed              │
│ Peak Memory Usage               │
│ Runtime                         │
│ Allocation Rate                │
│ Deallocation Rate              │
│ Memory Allocation Rate          │
│ Potential Issues               │
│ Detailed Allocation Information │
└─────────────────────────────────┘
```

The source contains text-report generation and an HTML report template.

---

# 🧠 6. Custom C++ Memory Pool

The `html_OS/MemoryPool.*` implementation provides a custom memory-pool abstraction.

The pool contains **9 block-size classes**, ranging from:

```text
16 B
32 B
64 B
128 B
256 B
512 B
1024 B
2048 B
4096 B
```

These sizes are generated as powers of two starting from 16 bytes.

---

# 🗂️ Memory Pool Architecture

```text
                 MemoryPool
                     │
       ┌─────────────┼─────────────┐
       ▼             ▼             ▼
     Pool 1        Pool 2        Pool 3
      16 B          32 B          64 B
       │             │             │
       ▼             ▼             ▼
    Free List     Free List     Free List
       │             │             │
       └─────────────┼─────────────┘
                     │
                    ...
                     │
                     ▼
                  Pool 9
                  4096 B
```

Each pool initializes storage for **1000 blocks** and maintains a free list.

---

# ⚙️ Memory Pool Allocation

When memory is requested:

```text
Requested Size
      │
      ▼
Round Up To Power Of Two
      │
      ▼
Find Suitable Pool
      │
      ▼
Check Free List
      │
      ▼
Return Available Block
```

The pool rounds requested sizes upward to a power-of-two block size before selecting the corresponding pool.

---

# 🔄 Memory Pool Example

The included C++ test program demonstrates:

```text
Request 10 bytes
      ↓
Use 16-byte pool

Request 25 bytes
      ↓
Use 32-byte pool

Request 100 bytes
      ↓
Use 128-byte pool
```

It then prints pool statistics and deallocates the allocated blocks.

---

# 🖥️ 7. Interactive Memory Management Simulator

The `html_OS/` module provides a browser-based memory-management interface.

It is designed to make OS memory-management concepts easier to visualize.

The interface includes:

* Total memory
* Used memory
* Free memory
* Allocation size
* Allocation strategy
* Allocate operation
* Deallocate operation
* Memory usage chart
* Performance analysis

These controls are present in the actual HTML interface.

---

# 🧮 Memory Model

The JavaScript simulator currently models:

```text
Total Memory = 1 MB
Page Size    = 4 KB
Segment Size = 64 KB
```

The system maintains:

* Pages
* Segments
* Processes
* Page table
* Segment table

as part of its simulation state.

---

# 📐 Memory Layout

```text
                    1 MB MEMORY
┌──────────────────────────────────────────────┐
│                                              │
│  Page  │  Page  │  Page  │  Page  │  ...   │
│  4 KB  │  4 KB  │  4 KB  │  4 KB  │        │
│                                              │
├──────────────────────────────────────────────┤
│                64 KB Segment                 │
├──────────────────────────────────────────────┤
│                64 KB Segment                 │
├──────────────────────────────────────────────┤
│                     ...                      │
└──────────────────────────────────────────────┘
```

---

# 🎯 8. Allocation Strategies

The simulator provides four allocation strategies.

## First Fit

Searches memory from the beginning and selects the first suitable free space.

```text
Memory
│
├── Used
├── Free  ← First suitable block
├── Used
└── Free
```

## Best Fit

Searches available spaces for the smallest suitable block.

```text
Free Blocks

64 B
128 B  ← Suitable
256 B
512 B
```

## Worst Fit

Selects the largest suitable available block.

```text
Free Blocks

64 B
128 B
256 B
512 B  ← Largest suitable block
```

## Buddy System

The simulator also provides a Buddy System option for memory allocation simulation.

The strategy selector in the actual interface exposes all four options.

---

# 📊 9. Memory Visualization

The simulator uses **Chart.js** for graphical visualization.

The dashboard contains a memory-usage chart and performance-analysis section.

The JavaScript state also tracks:

```text
Total Memory
Used Memory
Free Memory
Allocation Time
Deallocation Time
Fragmentation
```

and initializes the memory-usage chart.

---

# 🔄 Complete System Flow

```text
                 USER / PROGRAM
                       │
          ┌────────────┴────────────┐
          │                         │
          ▼                         ▼
   Native Memory Tracker      Web Memory Simulator
          │                         │
          ▼                         ▼
 malloc / calloc /           Allocation Request
 realloc / free                     │
          │                         ▼
          ▼                  Select Strategy
 Allocation Record                  │
          │                         ▼
          ▼                  Memory Simulation
 Hash Table                         │
          │                         ▼
          ▼                  Statistics / Charts
 Memory Analyzer
          │
          ▼
 Leak Analysis
          │
          ▼
 Reports
```

---

# 🏗️ System Architecture

```text
┌──────────────────────────────────────────────────────┐
│              REAL-TIME MEMORY PROJECT               │
└──────────────────────────┬───────────────────────────┘
                           │
          ┌────────────────┴────────────────┐
          │                                 │
          ▼                                 ▼
┌─────────────────────┐          ┌─────────────────────┐
│   memory_tracker/   │          │      html_OS/       │
│                     │          │                     │
│ memory_hook.c       │          │ MemoryPool.cpp     │
│ allocation_analyzer │          │ MemoryPool.h       │
│ report_generator    │          │ main.cpp           │
│ memory_tracker.h    │          │ index.html         │
│ Makefile            │          │ script.js          │
└──────────┬──────────┘          │ styles.css         │
           │                     └──────────┬──────────┘
           ▼                                ▼
   Native Allocation              Interactive Simulation
       Tracking                          + Charts
           │                                │
           └──────────────┬─────────────────┘
                          ▼
                 Memory Management
                    Understanding
```

---

# 📂 Project Structure

```text
Real-Time-Memory-Allocation-and-Tracker/
│
├── .vscode/
│
├── html_OS/
│   ├── MemoryPool.cpp
│   ├── MemoryPool.h
│   ├── index.html
│   ├── index1.html
│   ├── main.cpp
│   ├── script.js
│   └── styles.css
│
├── memory_tracker/
│   ├── Makefile
│   ├── allocation_analyzer.c
│   ├── memory_hook.c
│   ├── memory_tracker.h
│   └── report_generator.c
│
├── script.js
└── styles.css
```

The repository currently exposes these two main modules plus the root JavaScript/CSS files.

---

# 🛠️ Technology Stack

## Systems Programming

* C
* C++
* GCC
* Make
* POSIX Threads
* Dynamic Linking
* `dlsym`
* `execinfo`

## Web Visualization

* HTML5
* CSS3
* JavaScript
* Chart.js

## Data Structures

* Hash Tables
* Free Lists
* Memory Pools
* Page Tables
* Segment Tables
* Process Mapping

## Operating Systems Concepts

* Dynamic Memory Allocation
* Memory Deallocation
* Memory Leaks
* Memory Fragmentation
* Paging
* Segmentation
* Allocation Strategies
* Memory Pools
* Thread Synchronization

---

# 🔧 Native Tracker Build System

The `memory_tracker/Makefile` uses:

```text
Compiler:
gcc

Flags:
-Wall
-Wextra
-O2
-fPIC

Linking:
-shared
-ldl
```

The target is:

```text
libmemory_tracker.so
```

and it is built from:

```text
memory_hook.c
allocation_analyzer.c
report_generator.c
```

These details come directly from the repository's Makefile.

---

# ▶️ Build the Native Tracker

```bash
cd memory_tracker
make
```

The build generates:

```text
libmemory_tracker.so
```

To remove generated object files and the shared library:

```bash
make clean
```

The Makefile also defines `install` and `uninstall` targets for the shared library and header.

---

# 🌐 Run the Memory Simulator

Open:

```text
html_OS/index.html
```

The dashboard loads Chart.js and the project's JavaScript/CSS files.

For a simple local HTTP server:

```bash
cd html_OS
python3 -m http.server 8000
```

Then open:

```text
http://localhost:8000
```

---

# 🧪 C++ Memory Pool Test

From the `html_OS` module, the included `main.cpp` demonstrates the memory pool by:

1. Creating a `MemoryPool`
2. Printing initial pool statistics
3. Allocating 10 bytes
4. Allocating 25 bytes
5. Allocating 100 bytes
6. Printing pool statistics
7. Deallocating the allocated blocks

The source explicitly demonstrates the mapping of 10 → 16 B, 25 → 32 B and 100 → 128 B pools.

---

# 📊 Engineering Metrics

The project focuses on measuring and observing:

| Metric                 | Source            |
| ---------------------- | ----------------- |
| Allocation Count       | Native analyzer   |
| Deallocation Count     | Native analyzer   |
| Current Allocations    | Native analyzer   |
| Total Bytes Allocated  | Native analyzer   |
| Total Bytes Freed      | Native analyzer   |
| Peak Memory Usage      | Native analyzer   |
| Runtime                | Report generator  |
| Allocation Rate        | Report generator  |
| Deallocation Rate      | Report generator  |
| Memory Allocation Rate | Report generator  |
| Allocation Time        | Browser simulator |
| Deallocation Time      | Browser simulator |
| Fragmentation          | Browser simulator |

The native metrics are calculated from the analyzer/reporting code, while the browser simulator maintains its own memory/performance state.

---

# 🧠 Core Engineering Concepts

| Concept                   | Implementation                        |
| ------------------------- | ------------------------------------- |
| Dynamic Allocation        | `malloc`, `calloc`, `realloc`         |
| Deallocation              | `free`                                |
| Allocation Tracking       | Hash Table                            |
| Thread Safety             | `pthread_mutex_t`                     |
| Recursive Hook Protection | Thread-local flag                     |
| Call Stack Tracking       | `backtrace()`                         |
| Dynamic Symbol Lookup     | `dlsym()`                             |
| Memory Pool               | C++ `MemoryPool`                      |
| Pool Management           | Free Lists                            |
| Block Sizing              | Powers of Two                         |
| Memory Simulation         | JavaScript                            |
| Paging Model              | 4 KB pages                            |
| Segmentation Model        | 64 KB segments                        |
| Allocation Strategies     | First Fit, Best Fit, Worst Fit, Buddy |
| Visualization             | Chart.js                              |
| Build System              | GCC + Make                            |

---

# ⭐ Why This Project Stands Out

This is not just a frontend visualization project.

It combines multiple areas of computer science:

```text
                 COMPUTER SCIENCE
                       │
       ┌───────────────┼────────────────┐
       │               │                │
       ▼               ▼                ▼
 Operating         Systems          Data
  Systems         Programming     Structures
       │               │                │
       └───────────────┼────────────────┘
                       ▼
                Memory Management
                       │
          ┌────────────┼────────────┐
          ▼            ▼            ▼
       Tracking      Pools      Simulation
          │            │            │
          ▼            ▼            ▼
       Analysis    Free Lists    Charts
```

The strongest part of the project is the combination of:

* Low-level C memory hooks
* C++ memory-pool implementation
* Hash-table based tracking
* Thread synchronization
* Call-stack collection
* Leak analysis
* Allocation statistics
* OS memory simulation
* Interactive visualization

---

# 📚 Learning Outcomes

This project provides practical exposure to:

* Operating Systems memory management
* C systems programming
* C++ memory management
* Dynamic linking
* Function interception
* POSIX threads
* Mutex synchronization
* Hash tables
* Free-list memory management
* Memory pools
* Paging concepts
* Segmentation concepts
* Memory fragmentation
* Allocation algorithms
* Performance measurement
* Data visualization

---

# 🔮 Future Enhancements

The following are **future ideas**, not claims about the current implementation:

| Enhancement                         | Purpose                                          |
| ----------------------------------- | ------------------------------------------------ |
| 📊 Historical Memory Graphs         | Compare memory usage across runs                 |
| 🔎 Allocation Search                | Search allocations by address, size or thread    |
| 🧵 Thread-Level Analytics           | Analyze allocations by thread                    |
| 🚨 Dedicated Leak Dashboard         | Visualize potential leaks                        |
| 📁 Persistent Reports               | Store and compare generated reports              |
| ⚡ Automated Benchmarks              | Compare allocation strategies systematically     |
| 🌐 Native-to-Web Integration        | Connect native tracker output with the dashboard |
| 📈 Advanced Fragmentation Analysis  | More detailed fragmentation metrics              |
| 🧩 Additional Allocation Algorithms | Experiment with additional strategies            |
| 🖥️ Process-Level Tracking          | Separate statistics for different processes      |

---

# 🗺️ Development Roadmap

```text
              MEMORY MANAGEMENT
                      │
                      ▼
             Native Allocation Hooks
                      │
                      ▼
              Allocation Tracking
                      │
          ┌───────────┴───────────┐
          ▼                       ▼
    Leak Analysis           Memory Statistics
          │                       │
          └───────────┬───────────┘
                      ▼
                Report System
                      │
                      ▼
              C++ Memory Pool
                      │
                      ▼
            Browser Simulation
                      │
          ┌───────────┼───────────┐
          ▼           ▼           ▼
      First Fit    Best Fit    Worst Fit
                      │
                      ▼
                Buddy System
                      │
                      ▼
              Visualization
                      │
                      ▼
            Advanced Analytics
```

---

# ⚠️ Implementation Notes

The repository is currently a **learning and demonstration-oriented systems project** rather than a production-grade memory profiler.

For example, the native tracker uses a fixed 1024-slot table and directly assigns records into calculated slots; it does not implement a general collision-resolution chain for multiple records mapping to the same slot.

This is worth mentioning because it shows exactly where the project could be extended into a more robust allocator/profiler.

Similarly, the browser component is a **memory-management simulation**, not a visualization of the host operating system's actual physical RAM. Its memory model is implemented in JavaScript.

---

# 📌 Repository Modules

## `memory_tracker/`

Native C memory instrumentation and analysis.

### Main files

```text
memory_hook.c
allocation_analyzer.c
memory_tracker.h
report_generator.c
Makefile
```

Responsibilities:

```text
Memory Hooks
     ↓
Allocation Records
     ↓
Statistics
     ↓
Leak Analysis
     ↓
Reports
```

---

## `html_OS/`

C++ memory-pool implementation and browser-based memory-management interface.

### Main files

```text
MemoryPool.cpp
MemoryPool.h
main.cpp
index.html
index1.html
script.js
styles.css
```

Responsibilities:

```text
Memory Pool
     +
Memory Simulation
     +
Allocation Strategies
     +
Performance Metrics
     +
Visualization
```

---

# 🔗 Project

<p align="center">
  <a href="https://github.com/Rudrapratap0005/Real-Time-Memory-Allocation-and-Tracker">
    <img src="https://img.shields.io/badge/⭐%20View%20on%20GitHub-Real--Time%20Memory%20Tracker-black?style=for-the-badge&logo=github" alt="View on GitHub"/>
  </a>
</p>

**Repository:**
https://github.com/Rudrapratap0005/Real-Time-Memory-Allocation-and-Tracker

---

# 🤝 Contributing

Contributions and improvements are welcome.

```bash
git clone https://github.com/Rudrapratap0005/Real-Time-Memory-Allocation-and-Tracker.git
cd Real-Time-Memory-Allocation-and-Tracker
```

Create a branch:

```bash
git checkout -b feature/your-feature
```

Stage changes:

```bash
git add .
```

Commit:

```bash
git commit -m "Add your feature"
```

Push:

```bash
git push origin feature/your-feature
```

Then create a Pull Request.

---

# 📜 License

No license file is currently present in the repository.

---

<p align="center">

## 🧠 Understand Memory. Track Allocations. Analyze Performance.

### Built with C • C++ • JavaScript • Operating Systems Concepts

**Real-Time Memory Allocation & Tracker**

</p>
