# Question 2: Parallel Edge Detection Using Pthreads

## Overview
Edge detection is a fundamental image processing kernel that applies a $3 \times 3$ convolution template across each pixel of an $N \times N$ image. 

In this implementation, image rows are partitioned across $p$ worker threads (row-wise domain decomposition). Each thread independently computes the Sobel edge gradient without any data races.

---

## Discussion Questions & Answers

### 1. How does increasing the number of Pthreads affect execution time?
* **Answer**: Increasing the number of Pthreads divides the total computational workload ($N - 2$ rows of $9$ multiply-add operations per pixel) evenly among multiple CPU cores. As the number of threads increases from 1 to 16, the execution time drops substantially (e.g., from `~0.295s` on 1 thread down to `~0.029s` on 16 threads for a $4096 \times 4096$ image).

### 2. Does the speedup increase linearly with the number of threads? Explain.
* **Answer**: Speedup increases close to linearly for small thread counts ($p \le 4$), but eventually deviates from ideal linear speedup ($S = p$) as thread count grows further. 
* **Reason**: 
  1. **Thread Creation and Join Overhead**: Creating and joining POSIX threads introduces a non-zero constant latency.
  2. **Memory Bandwidth Saturation**: Edge detection has high memory traffic (reading neighboring image pixels and writing output). When many cores concurrently access system RAM/caches, memory bandwidth becomes a bottleneck.
  3. **Amdahl's Law**: Any non-parallel sequential portion (memory allocation, image initialization) caps the maximum theoretical speedup.

### 3. What factors limit the achievable speedup?
* **Answer**:
  1. **Hardware Core Limit**: The physical number of CPU cores and hardware threads available on the host processor.
  2. **Memory Bus & Cache Contention**: Bandwidth limits on the L3 cache and RAM buses when all threads perform streaming reads/writes simultaneously.
  3. **Load Imbalance / Remainder Rows**: When $(N - 2)$ is not evenly divisible by $p$, some threads compute one extra row.
  4. **OS Context Switching**: Oversubscribing threads beyond physical core capacity introduces context-switching overhead.

### 4. Why can efficiency decrease as the number of threads increases?
* **Answer**: Parallel Efficiency is defined as $E_p = \frac{S_p}{p} = \frac{T_1}{p \cdot T_p}$. 
* As $p$ increases, the fixed overheads (thread creation, synchronization, cache invalidations, and memory bus contention) consume a larger percentage of total execution time relative to the smaller chunk of work per thread. Therefore, efficiency decreases progressively as $p$ scales up.

### 5. Compare the performance of the serial and Pthreads implementations.
* **Answer**:
  * **Serial Implementation**: Executes sequentially on a single core, taking $T_{\text{serial}} \approx 0.295\text{s}$ for a $4096 \times 4096$ image ($16.7$ million pixels).
  * **Pthreads Implementation**: Leverages multicore parallelism by partitioning disjoint rows to separate threads. At 16 threads, it achieves a speedup of **$\approx 10.1\times$** ($T_{\text{parallel}} \approx 0.029\text{s}$), making it more than $10\times$ faster than the serial version while producing identical, bit-exact edge-detected outputs.

---

## How to Run

### In WSL / Linux:
```bash
# 1. Compile
gcc Q2_Parallel.c -O2 -lpthread -lm -o Parallel
gcc Q2_Sequential.c -O2 -lm -o Sequential

# 2. Run
./Parallel 4096 4
./Sequential 4096
```

### In Windows PowerShell:
```powershell
# Run benchmark and generate graphs
python generate_plots.py

# Pop up graph viewer
python show_plots.py
```
