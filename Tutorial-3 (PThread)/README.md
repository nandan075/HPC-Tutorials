# Tutorial 3: Shared Memory Parallel Programming with POSIX Threads (Pthreads)

This directory contains solutions, implementations, benchmark scripts, and visual performance analyses for **Tutorial 3 (Pthreads)**.

---

## Directory Structure

```
Tutorial-3 (PThread)/
├── Question1/                      # Monte Carlo Pi Estimation
│   ├── Q1_Parallel.c               # Multithreaded Monte Carlo simulation using Pthreads
│   ├── Q1_Sequential.c             # Serial Monte Carlo baseline
│   ├── benchmark_results.csv       # Benchmark metrics (Points, Threads, Time, Speedup, Efficiency)
│   ├── generate_plots.py           # Automated benchmarking & matplotlib plot generator
│   ├── show_plots.py               # Graphical preview tool
│   ├── plots/                      # Generated visualization charts
│   └── README.md                   # Detailed analysis & theoretical discussion
│
├── Question2/                      # Parallel Image Edge Detection (Sobel Filter)
│   ├── Parallel.c                  # Multithreaded domain-decomposed 3x3 convolution
│   ├── Sequential.c                # Serial Sobel filter implementation
│   ├── benchmark_results.csv       # Benchmarking output on 4096x4096 images
│   ├── generate_plots.py           # Automated benchmarking & plot generator
│   ├── show_plots.py               # Graphical preview tool
│   ├── plots/                      # Performance scaling charts
│   └── README.md                   # Questions, answers & scaling analysis
│
└── Question3/                      # The Dining Philosophers Problem & Deadlock Resolution
    ├── deadlock.c                  # Problem simulation demonstrating circular wait deadlock
    ├── solution.c                  # Deadlock-free solution using asymmetric chopstick ordering
    └── README.md                   # Theoretical breakdown of Coffman conditions & solution
```

---

## Summary of Questions

### Question 1: Monte Carlo Pi Estimation
- **Concept**: Estimating $\pi$ by generating random coordinate points inside a bounding square and calculating the fraction enclosed within an inscribed unit circle.
- **Key Features**: Thread-safe pseudo-random generation with `rand_r()`, per-thread seed isolation, dynamic domain workload distribution.
- **Analysis**: Explores convergence error ($\propto 1/\sqrt{N}$) vs total samples $N$, speedup scaling across 1 to 16 threads, and parallel efficiency.

### Question 2: Parallel Edge Detection
- **Concept**: $3 \times 3$ Sobel convolution mask applied across a high-resolution $4096 \times 4096$ pixel grayscale image matrix.
- **Key Features**: Row-wise domain decomposition across $p$ worker threads, race-free parallel memory reads/writes.
- **Analysis**: Examines execution time reduction, memory bandwidth saturation limits, and Amdahl's Law constraints on multicore architectures.

### Question 3: Dining Philosophers Synchronization
- **Concept**: Classical concurrency problem modeling synchronization and resource contention among 5 competing processes.
- **Deadlock Condition**: Symmetrical left-then-right acquisition causes circular wait, meeting all 4 Coffman conditions.
- **Implemented Fix**: Asymmetric resource acquisition (last philosopher acquires right then left) breaking the circular wait condition.
