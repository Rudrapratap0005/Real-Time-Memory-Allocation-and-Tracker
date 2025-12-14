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
    segmentTable: new Map()
};

// DOM Elements
const allocationSizeInput = document.getElementById('allocationSize');
const allocateBtn = document.getElementById('allocateBtn');
const deallocateBtn = document.getElementById('deallocateBtn');
const totalMemoryElement = document.getElementById('totalMemory');
const usedMemoryElement = document.getElementById('usedMemory');
const freeMemoryElement = document.getElementById('freeMemory');
const allocationTimeElement = document.getElementById('allocationTime');
const deallocationTimeElement = document.getElementById('deallocationTime');
const fragmentationElement = document.getElementById('fragmentation');

// Chart instance
let memoryUsageChart;

// Initialize the UI
function initializeUI() {
    initializeChart();
    updateStatistics();
}

// Initialize chart
function initializeChart() {
    const ctx = document.getElementById('memoryUsageChart').getContext('2d');
    memoryUsageChart = new Chart(ctx, {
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
                    max: MEMORY_SIZE / (1024 * 1024), // Convert to MB
                    title: {
                        display: true,
                        text: 'Memory Usage (MB)'
                    }
                }
            },
            plugins: {
                title: {
                    display: true,
                    text: 'Memory Usage by Pages and Segments'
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
    
    // Update fragmentation
    const fragmentation = ((totalMemory - usedMemory) / totalMemory) * 100;
    fragmentationElement.textContent = `${fragmentation.toFixed(1)}%`;
    
    // Update chart
    memoryUsageChart.data.datasets[0].data = [
        (usedPages * PAGE_SIZE) / (1024 * 1024),
        (usedSegments * SEGMENT_SIZE) / (1024 * 1024)
    ];
    memoryUsageChart.update();
}

// Find free pages for allocation
function findFreePages(size) {
    const numPages = Math.ceil(size / PAGE_SIZE);
    const freePages = [];
    
    for (let i = 0; i < memorySystem.pages.length; i++) {
        if (memorySystem.pages[i].isFree) {
            freePages.push(i);
            if (freePages.length === numPages) {
                return freePages;
            }
        }
    }
    
    return null;
}

// Create a new segment
function createSegment(size) {
    const segmentId = Date.now();
    const segment = {
        id: segmentId,
        size: size,
        pages: [],
        startAddress: memorySystem.segments.length * SEGMENT_SIZE
    };
    
    memorySystem.segments.push(segment);
    memorySystem.segmentTable.set(segmentId, segment);
    
    return segment;
}

// Handle allocation
function handleAllocation() {
    const startTime = performance.now();
    const size = parseInt(allocationSizeInput.value);
    
    if (size < 1 || size > MEMORY_SIZE) {
        alert('Please enter a size between 1 and 1MB');
        return;
    }
    
    // Find free pages
    const freePages = findFreePages(size);
    if (!freePages) {
        alert('Not enough free memory');
        return;
    }
    
    // Create new segment
    const segment = createSegment(size);
    
    // Allocate pages to segment
    freePages.forEach((pageIndex, i) => {
        const page = memorySystem.pages[pageIndex];
        page.isFree = false;
        page.processId = Date.now();
        page.segmentId = segment.id;
        page.startAddress = pageIndex * PAGE_SIZE;
        
        segment.pages.push(pageIndex);
        memorySystem.pageTable.set(pageIndex, page);
    });
    
    // Update performance metrics
    const endTime = performance.now();
    allocationTimeElement.textContent = `${(endTime - startTime).toFixed(2)} ms`;
    
    updateStatistics();
    alert(`Allocated ${size} bytes (Segment ID: ${segment.id})`);
}

// Handle deallocation
function handleDeallocation() {
    const startTime = performance.now();
    const segmentId = prompt('Enter Segment ID to deallocate:');
    if (!segmentId) return;
    
    const segment = memorySystem.segmentTable.get(parseInt(segmentId));
    if (!segment) {
        alert('Invalid Segment ID');
        return;
    }
    
    // Free all pages in the segment
    segment.pages.forEach(pageIndex => {
        const page = memorySystem.pages[pageIndex];
        page.isFree = true;
        page.processId = null;
        page.segmentId = null;
        memorySystem.pageTable.delete(pageIndex);
    });
    
    // Remove segment
    const segmentIndex = memorySystem.segments.findIndex(s => s.id === segment.id);
    if (segmentIndex !== -1) {
        memorySystem.segments.splice(segmentIndex, 1);
    }
    memorySystem.segmentTable.delete(segment.id);
    
    // Update performance metrics
    const endTime = performance.now();
    deallocationTimeElement.textContent = `${(endTime - startTime).toFixed(2)} ms`;
    
    updateStatistics();
    alert(`Deallocated segment ${segmentId}`);
}

// Event Listeners
allocateBtn.addEventListener('click', handleAllocation);
deallocateBtn.addEventListener('click', handleDeallocation);

// Initialize when the page loads
document.addEventListener('DOMContentLoaded', initializeUI); 