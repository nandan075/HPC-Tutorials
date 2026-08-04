# HPC Tutorial-0: Performance Profiling and Optimization

## 📌 Project Overview
This repository contains a performance engineering analysis of sorting algorithms applied to a simulated weather dataset of **18,250 daily temperature records** (approx. 50 years of data). 

The primary objective is to investigate application performance, identify bottlenecks, and measure the impact of GCC compiler optimization levels (`-O0`, `-O2`, `-O3`) on hardware-level execution using Linux performance analysis tools.

---

## 🏗️ Repository Structure
```text
Lab01/
│── mysort.c          # Core application (Bubble Sort & Quick Sort)
│── README.md         # Project documentation
│── report.pdf        # Formal PDF engineering report
│── myreport.txt      # gprof output (Baseline -O0)
│── report_O2.txt     # gprof output (Optimization -O2)
│── report_O3.txt     # gprof output (Optimization -O3)
└── screenshots/      # Execution captures & performance plots
    │── Compliation level-1.png
    │── Compliation level-2.png
    │── Compliation level-3.png
    └── performance analysis.png
```

---

## ⚙️ Build and Profiling Instructions

### Software Requirements
- **Compiler:** GCC (GNU Compiler Collection)
- **Profiler:** GNU GPROF (`gprof`)
- **Hardware Counter Tool:** Linux `perf`

### Step-by-Step Compilation & Execution Commands

#### 1. Baseline Compilation (`-O0`)
```bash
# Compile with profiling support (-pg) and no optimization (-O0)
gcc -O0 -pg mysort.c -o mysort

# Run binary & measure execution time
./mysort
time ./mysort

# Generate GPROF profiling report
gprof mysort gmon.out > myreport.txt

# Collect hardware performance counters
perf stat ./mysort
```

#### 2. Level 2 Optimization (`-O2`)
```bash
# Compile with -O2 optimization
gcc -O2 -pg mysort.c -o mysort_O2

# Run binary
./mysort_O2
time ./mysort_O2

# Generate GPROF report
gprof mysort_O2 gmon.out > report_O2.txt

# Collect hardware stats
perf stat ./mysort_O2
```

#### 3. Level 3 Aggressive Optimization (`-O3`)
```bash
# Compile with -O3 aggressive optimization
gcc -O3 -pg mysort.c -o mysort_O3

# Run binary
./mysort_O3
time ./mysort_O3

# Generate GPROF report
gprof mysort_O3 gmon.out > report_O3.txt

# Collect hardware stats
perf stat ./mysort_O3
```

---

## 📊 Comprehensive Performance Matrix (Empirical Profiling Data)

| Metric / Hardware Counter | Baseline (`-O0`) | Level 2 (`-O2`) | Level 3 (`-O3`) |
| :--- | :---: | :---: | :---: |
| **Binary Executable** | `mysort` | `mysort_O2` | `mysort_O3` |
| **Bubble Sort Execution Time** | **0.9220 s** | **0.1100 s** | **0.1110 s** |
| **Quick Sort Execution Time** | **0.0040 s** | **0.0010 s** | **0.0020 s** |
| **Task Clock Duration** | 650.60 msec | 87.91 msec | 476.34 msec |
| **CPU Cycles** | $3.144 \times 10^9$ | $0.426 \times 10^9$ | $2.287 \times 10^9$ |
| **Instruction Count** | $10.274 \times 10^9$ | $1.345 \times 10^9$ | $1.762 \times 10^9$ |
| **Instructions Per Cycle (IPC)** | **3.27** | **3.16** | **0.77** |
| **Stalled Frontend Cycles (%)** | 121.9 M (3.88%) | 117.3 M (27.51%) | 498.1 M (21.78%) |
| **Total Branch Count** | $1.338 \times 10^9$ | $0.337 \times 10^9$ | $0.337 \times 10^9$ |
| **Branch Miss Count (%)** | 4.507 M (0.34%) | 0.322 M (0.10%) | 1.118 M (0.33%) |
| **Primary GPROF Hotspot** | `bubbleSort` (77.42%)<br>`swap` (19.35%) | `bubbleSort` (100%)<br>(`swap` inlined) | `bubbleSort` (100%)<br>(`swap` inlined) |

---

## 🖼️ Visual Artifacts & Terminal Captures

### Performance Analysis
![Performance Analysis](screenshots/performance%20analysis.png)

### Baseline Compilation (`-O0`)
![Compilation Level 1](screenshots/Compliation%20level-1.png)

### Optimization Level 2 (`-O2`)
![Compilation Level 2](screenshots/Compliation%20level-2.png)

### Optimization Level 3 (`-O3`)
![Compilation Level 3](screenshots/Compliation%20level-3.png)

---

## ❓ Analytical Questions & Answers

### Question 1: Which sorting algorithm performed better? Explain your observation.
**Answer:**  
**Quick Sort** performed significantly better than Bubble Sort across all compilation levels.
- **Empirical Evidence:** At baseline `-O0`, Quick Sort executed in **0.0040 seconds** compared to Bubble Sort's **0.9220 seconds** (**230.5x speedup**). At `-O2`, Quick Sort finished in 1 millisecond (**0.0010s**).
- **Theoretical Basis:** Bubble Sort has quadratic time complexity $O(N^2)$, performing $\approx 166.5 \text{ million}$ comparison/swap operations for $N = 18,250$. Quick Sort operates with linearithmic complexity $O(N \log N)$, requiring only $N \log_2(N) \approx 258,000$ operations.

---

### Question 2: Which function consumed the maximum execution time?
**Answer:**  
In the unoptimized baseline (`-O0`), `bubbleSort()` consumed **77.42%** of total CPU runtime, and `swap()` consumed **19.35%** (combined 96.77%). At `-O2` and `-O3`, GCC inlined `swap()` directly into `bubbleSort()`, causing `bubbleSort()` to account for 100% of CPU profiling samples. In contrast, `quickSort()` and `partition()` executed too fast (<0.004s) to register significant CPU sample hits.

---

### Question 3: How does execution time change with increasing input size?
**Answer:**  
- **Bubble Sort ($O(N^2)$):** Exhibits steep quadratic growth. Doubling the dataset quadruples execution time. For $N = 100,000$, Bubble Sort requires ~19.5s, and for $N = 1,000,000$, it takes over **32 minutes**.
- **Quick Sort ($O(N \log N)$):** Scales near-linearly. At $N = 1,000,000$, Quick Sort completes in **0.28 seconds**, making it fully scalable for large datasets.

---

### Question 4: How did compiler optimizations (-O2 and -O3) improve performance?
**Answer:**  
1. **Instruction Reduction:** Compiling with `-O2` reduced instruction count from $10.274 \times 10^9$ to $1.345 \times 10^9$ (**86.9% reduction in instructions**), cutting Bubble Sort runtime from 0.9220s to 0.1100s (**8.38x speedup**).
2. **Function Inlining:** `swap()` function call overhead was eliminated through inlining at `-O2`.
3. **Branch Prediction:** Branch mispredictions dropped from 0.34% ($4.51\text{M}$) down to 0.10% ($0.32\text{M}$) at `-O2`.
4. **`-O3` Behavior:** At `-O3`, aggressive vectorization/unrolling increased total instructions ($1.76\text{B}$) and frontend stalls (21.78%), reducing IPC to 0.77. Thus, `-O2` proved optimal for this implementation.

---

### Question 5: Which algorithm would you recommend for large datasets? Justify your answer.
**Answer:**  
**Recommendation:** **Quick Sort** (or hybrid variants such as Introsort or Timsort).  
**Justification:**
1. **Time Complexity:** $O(N \log N)$ average complexity vs $O(N^2)$ guarantees scalable execution time.
2. **Instruction Efficiency:** Requires thousands of executed instructions instead of billions.
3. **Branch Predictability:** Low branch misprediction rate ensures optimal hardware execution pipelining.
