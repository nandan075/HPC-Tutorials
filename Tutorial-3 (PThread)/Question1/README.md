# Question 1: Monte Carlo Pi Estimation Using Pthreads

## Overview
The Monte Carlo method estimates the mathematical constant $\pi$ by generating random points in a $2 \times 2$ bounding square $[-1, 1] \times [-1, 1]$ centered at the origin, and counting how many points fall inside the inscribed unit circle ($x^2 + y^2 \le 1$).

The ratio of points inside the circle ($M$) to total points generated ($N$) approximates the ratio of their areas:
$$\frac{\text{Area of Circle}}{\text{Area of Square}} = \frac{\pi r^2}{(2r)^2} = \frac{\pi}{4} \implies \pi \approx 4 \times \frac{M}{N}$$

In this implementation, POSIX Threads (Pthreads) are used to parallelize the point generation across multiple worker threads using thread-safe random number generation (`rand_r()`) with unique per-thread seeds.

---

## Discussion Questions & Experimental Analysis

### 1. How does the number of points affect the accuracy of the $\pi$ estimate?
* **Answer**: As the number of sample points $N$ increases from $10$ to $10^9$, the estimated value of $\pi$ converges progressively closer to the true value ($\pi \approx 3.1415926535...$).
* **Theoretical Basis**: By the Central Limit Theorem and the Law of Large Numbers for Monte Carlo integration, the statistical error scales as:
  $$\text{Error} \propto \frac{1}{\sqrt{N}}$$
  Increasing the number of points by a factor of 100 reduces the expected error by approximately $10\times$.

### 2. How does the number of threads affect execution time?
* **Answer**: Distributing the $N$ random trials across $p$ threads reduces execution time significantly up to the physical core count of the host CPU. For instance, generating $10^8$ points drops from $\approx 0.81\text{s}$ on 1 thread to $\approx 0.08\text{s}$ on 16 threads.

### 3. Does speedup scale linearly with thread count?
* **Answer**: For lower thread counts ($p \le 8$), speedup scales nearly linearly because Monte Carlo simulation is an "embarrassingly parallel" workload (each thread performs purely independent calculations without inter-thread communication or synchronization during the generation phase).
* **Deviations at High Thread Counts**: For $p > 8$, speedup begins to sub-linearly level off due to:
  1. Thread creation and join overheads.
  2. CPU hardware thread concurrency limits (e.g., hyperthreading vs physical cores).
  3. Memory and cache bus contention during synchronization/aggregation.

### 4. What is the parallel efficiency and why does it decrease?
* **Answer**: Parallel Efficiency is defined as $E_p = \frac{S_p}{p} = \frac{T_1}{p \cdot T_p}$.
* While efficiency remains high ($> 85\%$) for moderate thread counts, it gradually decreases at higher thread counts as the constant thread management overhead constitutes a larger fraction of the per-thread workload.

---

## How to Run

### In WSL / Linux:
```bash
# 1. Compile
gcc Q1_Parallel.c -O2 -lpthread -lm -o Parallel
gcc Q1_Sequential.c -O2 -lm -o Sequential

# 2. Run
./Parallel <number_of_points> <number_of_threads>
# Example:
./Parallel 100000000 8
```

### In Windows PowerShell:
```powershell
# Run benchmark and generate graphs
python generate_plots.py

# Pop up graph viewer
python show_plots.py
```
