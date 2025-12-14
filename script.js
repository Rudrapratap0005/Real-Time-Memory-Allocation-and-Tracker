// Memory Management System State
const MEMORY_SIZE = 1024 * 1024; // 1MB total memory
const PAGE_SIZE = 4096; // 4KB page size
const SEGMENT_SIZE = 65536; // 64KB segment size

let memorySystem = {
    pages: Array(Math.ceil(MEMORY_SIZE / PAGE_SIZE)).fill(null).map(() => ({
        isFree: true,
        processId: null,
        segmentId: null,
        startAddress: 0,
        size: PAGE_SIZE
    })),
    segments: [],
    processes: new Map(),
    pageTable: new Map(),
    segmentTable: new Map(),
    allocationStrategy: 'first-fit', // Default strategy
    performanceMetrics: {
        firstFit: { allocations: 0, time: 0, fragmentation: 0 },
        bestFit: { allocations: 0, time: 0, fragmentation: 0 },
        worstFit: { allocations: 0, time: 0, fragmentation: 0 },
        buddy: { allocations: 0, time: 0, fragmentation: 0 }
    }
};

// DOM Elements
const allocationSizeInput = document.getElementById('allocationSize');
const allocateBtn = document.getElementById('allocateBtn');
const deallocateBtn = document.getElementById('deallocateBtn');
const strategySelect = document.getElementById('allocationStrategy');
const totalMemoryElement = document.getElementById('totalMemory');
const usedMemoryElement = document.getElementById('usedMemory');
const freeMemoryElement = document.getElementById('freeMemory');
const allocationTimeElement = document.getElementById('allocationTime');
const deallocationTimeElement = document.getElementById('deallocationTime');
const fragmentationElement = document.getElementById('fragmentation');
const recommendedStrategyElement = document.getElementById('recommendedStrategy');

// Chart instances
let memoryUsageChart;
let strategyPerformanceChart;

// Initialize the UI
function initializeUI() {
    initializeCharts();
    updateStatistics();
    updateStrategyRecommendation();
}

// Initialize charts
function initializeCharts() {
    const memoryCtx = document.getElementById('memoryUsageChart').getContext('2d');
    const strategyCtx = document.getElementById('strategyPerformanceChart').getContext('2d');

    memoryUsageChart = new Chart(memoryCtx, {
        type: 'bar',
        data: {
            labels: ['Pages', 'Segments'],
            datasets: [{
                label: 'Used Memory',
                data: [0, 0],
                backgroundColor: [
                    'rgba(37, 99, 235, 0.5)',
                    'rgba(34, 197, 94, 0.5)'
                ],
                borderColor: [
                    'rgb(37, 99, 235)',
                    'rgb(34, 197, 94)'
                ],
                borderWidth: 1
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            scales: {
                y: {
                    beginAtZero: true,
                    max: MEMORY_SIZE / (1024 * 1024),
                    title: {
                        display: true,
                        text: 'Memory Usage (MB)'
                    }
                }
            },
            plugins: {
                title: {
                    display: true,
                    text: 'Memory Usage Distribution'
                }
            }
        }
    });

    strategyPerformanceChart = new Chart(strategyCtx, {
        type: 'bar',
        data: {
            labels: ['First Fit', 'Best Fit', 'Worst Fit', 'Buddy'],
            datasets: [
                {
                    label: 'Average Allocation Time (ms)',
                    data: [0, 0, 0, 0],
                    backgroundColor: 'rgba(37, 99, 235, 0.5)',
                    borderColor: 'rgb(37, 99, 235)',
                    borderWidth: 1
                },
                {
                    label: 'Fragmentation (%)',
                    data: [0, 0, 0, 0],
                    backgroundColor: 'rgba(34, 197, 94, 0.5)',
                    borderColor: 'rgb(34, 197, 94)',
                    borderWidth: 1
                }
            ]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            scales: {
                y: {
                    beginAtZero: true,
                    title: {
                        display: true,
                        text: 'Value'
                    }
                }
            },
            plugins: {
                title: {
                    display: true,
                    text: 'Strategy Performance Comparison'
                },
                tooltip: {
                    callbacks: {
                        label: function(context) {
                            let label = context.dataset.label || '';
                            if (label) {
                                label += ': ';
                            }
                            if (context.datasetIndex === 0) {
                                label += context.raw.toFixed(2) + ' ms';
                            } else {
                                label += context.raw.toFixed(1) + '%';
                            }
                            return label;
                        }
                    }
                }
            }
        }
    });
}

// Update statistics
function updateStatistics() {
    const usedPages = memorySystem.pages.filter(page => !page.isFree).length;
    const usedSegments = memorySystem.segments.length;
    
    const usedMemory = (usedPages * PAGE_SIZE) + (usedSegments * SEGMENT_SIZE);
    const totalMemory = MEMORY_SIZE;
    
    totalMemoryElement.textContent = `${(totalMemory / (1024 * 1024)).toFixed(2)} MB`;
    usedMemoryElement.textContent = `${(usedMemory / (1024 * 1024)).toFixed(2)} MB`;
    freeMemoryElement.textContent = `${((totalMemory - usedMemory) / (1024 * 1024)).toFixed(2)} MB`;
    
    const fragmentation = calculateFragmentation();
    fragmentationElement.textContent = `${fragmentation.toFixed(1)}%`;
    
    memoryUsageChart.data.datasets[0].data = [
        (usedPages * PAGE_SIZE) / (1024 * 1024),
        (usedSegments * SEGMENT_SIZE) / (1024 * 1024)
    ];
    memoryUsageChart.update();
}

// Calculate fragmentation
function calculateFragmentation() {
    const totalMemory = MEMORY_SIZE;
    const usedMemory = memorySystem.pages.filter(page => !page.isFree).length * PAGE_SIZE;
    return ((totalMemory - usedMemory) / totalMemory) * 100;
}

// First Fit Allocation
function firstFit(size) {
    const startTime = performance.now();
    let freePages = [];
    
    for (let i = 0; i < memorySystem.pages.length; i++) {
        if (memorySystem.pages[i].isFree) {
            freePages.push(i);
            if (freePages.length * PAGE_SIZE >= size) {
                const endTime = performance.now();
                memorySystem.performanceMetrics.firstFit.time += (endTime - startTime);
                memorySystem.performanceMetrics.firstFit.allocations++;
                memorySystem.performanceMetrics.firstFit.fragmentation = calculateFragmentation();
                return freePages;
            }
        } else {
            freePages = [];
        }
    }
    return null;
}

// Best Fit Allocation
function bestFit(size) {
    const startTime = performance.now();
    let bestFitPages = null;
    let bestFitSize = Infinity;
    let currentPages = [];
    
    for (let i = 0; i < memorySystem.pages.length; i++) {
        if (memorySystem.pages[i].isFree) {
            currentPages.push(i);
            const currentSize = currentPages.length * PAGE_SIZE;
            
            if (currentSize >= size && currentSize < bestFitSize) {
                bestFitPages = [...currentPages];
                bestFitSize = currentSize;
            }
        } else {
            currentPages = [];
        }
    }
    
    const endTime = performance.now();
    memorySystem.performanceMetrics.bestFit.time += (endTime - startTime);
    memorySystem.performanceMetrics.bestFit.allocations++;
    memorySystem.performanceMetrics.bestFit.fragmentation = calculateFragmentation();
    
    return bestFitPages;
}

// Worst Fit Allocation
function worstFit(size) {
    const startTime = performance.now();
    let worstFitPages = null;
    let worstFitSize = 0;
    let currentPages = [];
    
    for (let i = 0; i < memorySystem.pages.length; i++) {
        if (memorySystem.pages[i].isFree) {
            currentPages.push(i);
            const currentSize = currentPages.length * PAGE_SIZE;
            
            if (currentSize >= size && currentSize > worstFitSize) {
                worstFitPages = [...currentPages];
                worstFitSize = currentSize;
            }
        } else {
            currentPages = [];
        }
    }
    
    const endTime = performance.now();
    memorySystem.performanceMetrics.worstFit.time += (endTime - startTime);
    memorySystem.performanceMetrics.worstFit.allocations++;
    memorySystem.performanceMetrics.worstFit.fragmentation = calculateFragmentation();
    
    return worstFitPages;
}

// Buddy System Allocation
function buddyAllocation(size) {
    const startTime = performance.now();
    const blockSize = Math.pow(2, Math.ceil(Math.log2(size)));
    let freePages = [];
    
    for (let i = 0; i < memorySystem.pages.length; i++) {
        if (memorySystem.pages[i].isFree) {
            freePages.push(i);
            if (freePages.length * PAGE_SIZE >= blockSize) {
                const endTime = performance.now();
                memorySystem.performanceMetrics.buddy.time += (endTime - startTime);
                memorySystem.performanceMetrics.buddy.allocations++;
                memorySystem.performanceMetrics.buddy.fragmentation = calculateFragmentation();
                return freePages;
            }
        } else {
            freePages = [];
        }
    }
    return null;
}

// Update strategy recommendation
function updateStrategyRecommendation() {
    const metrics = memorySystem.performanceMetrics;
    let bestStrategy = 'first-fit';
    let bestScore = 0;
    
    for (const [strategy, data] of Object.entries(metrics)) {
        if (data.allocations > 0) {
            const avgTime = data.time / data.allocations;
            const score = 1 / (avgTime * (1 + data.fragmentation / 100));
            
            if (score > bestScore) {
                bestScore = score;
                bestStrategy = strategy;
            }
        }
    }
    
    recommendedStrategyElement.textContent = bestStrategy.replace('-', ' ').toUpperCase();
    
    // Update strategy performance chart
    strategyPerformanceChart.data.datasets[0].data = [
        metrics.firstFit.allocations > 0 ? metrics.firstFit.time / metrics.firstFit.allocations : 0,
        metrics.bestFit.allocations > 0 ? metrics.bestFit.time / metrics.bestFit.allocations : 0,
        metrics.worstFit.allocations > 0 ? metrics.worstFit.time / metrics.worstFit.allocations : 0,
        metrics.buddy.allocations > 0 ? metrics.buddy.time / metrics.buddy.allocations : 0
    ];
    
    strategyPerformanceChart.data.datasets[1].data = [
        metrics.firstFit.fragmentation,
        metrics.bestFit.fragmentation,
        metrics.worstFit.fragmentation,
        metrics.buddy.fragmentation
    ];
    
    strategyPerformanceChart.update();
}

// Handle allocation
function handleAllocation() {
    const size = parseInt(allocationSizeInput.value);
    if (size < 1 || size > MEMORY_SIZE) {
        alert('Please enter a size between 1 and 1MB');
        return;
    }
    
    let freePages;
    const strategy = strategySelect.value;
    
    switch (strategy) {
        case 'first-fit':
            freePages = firstFit(size);
            break;
        case 'best-fit':
            freePages = bestFit(size);
            break;
        case 'worst-fit':
            freePages = worstFit(size);
            break;
        case 'buddy':
            freePages = buddyAllocation(size);
            break;
    }
    
    if (!freePages) {
        alert('Not enough free memory');
        return;
    }
    
    const segment = createSegment(size);
    freePages.forEach((pageIndex, i) => {
        const page = memorySystem.pages[pageIndex];
        page.isFree = false;
        page.processId = Date.now();
        page.segmentId = segment.id;
        page.startAddress = pageIndex * PAGE_SIZE;
        
        segment.pages.push(pageIndex);
        memorySystem.pageTable.set(pageIndex, page);
    });
    
    updateStatistics();
    updateStrategyRecommendation();
    alert(`Allocated ${size} bytes (Segment ID: ${segment.id}) using ${strategy} strategy`);
}

// Handle deallocation
function handleDeallocation() {
    const segmentId = prompt('Enter Segment ID to deallocate:');
    if (!segmentId) return;
    
    const segment = memorySystem.segmentTable.get(parseInt(segmentId));
    if (!segment) {
        alert('Invalid Segment ID');
        return;
    }
    
    segment.pages.forEach(pageIndex => {
        const page = memorySystem.pages[pageIndex];
        page.isFree = true;
        page.processId = null;
        page.segmentId = null;
        memorySystem.pageTable.delete(pageIndex);
    });
    
    const segmentIndex = memorySystem.segments.findIndex(s => s.id === segment.id);
    if (segmentIndex !== -1) {
        memorySystem.segments.splice(segmentIndex, 1);
    }
    memorySystem.segmentTable.delete(segment.id);
    
    updateStatistics();
    updateStrategyRecommendation();
    alert(`Deallocated segment ${segmentId}`);
}

// Event Listeners
allocateBtn.addEventListener('click', handleAllocation);
deallocateBtn.addEventListener('click', handleDeallocation);
strategySelect.addEventListener('change', () => {
    memorySystem.allocationStrategy = strategySelect.value;
});

// Initialize when the page loads
document.addEventListener('DOMContentLoaded', initializeUI); 