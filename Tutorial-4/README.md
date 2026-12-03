# Tutorial 4: Shared Memory Parallelism with OpenMP

This directory contains C implementations exploring shared-memory concurrency, synchronization, loop scheduling, reductions, and recursive task parallelism using **OpenMP**.

---

## Directory Structure

```text
Tutorial-4/
├── Q1_1.c           # Unsynchronized shared-array update (data race demonstration)
├── Q1_2.c           # Synchronized shared-array update using #pragma omp critical
├── Q2.c             # Static loop scheduling and implicit barrier synchronization
├── Q3.c             # Monte Carlo Pi estimation with OpenMP reduction
├── Q4.c             # Recursive binary tree sum using OpenMP tasks
├── Q6.c             # Default OpenMP loop scheduling thread-to-iteration mapping
├── pi_results.csv   # Recorded Pi estimation results from Q3.c
└── README.md        # Tutorial documentation
```

---

## Program Overview

### 1. Data Race & Mutual Exclusion (`Q1_1.c` & `Q1_2.c`)
- **`Q1_1.c`**: Demonstrates a race condition when multiple threads concurrently increment shared array elements via `v[indices[i]] += 1` (`indices = {0, 1, 1, 3, 1}`) inside `#pragma omp parallel for default(none) shared(v, indices, n)` without synchronization.
- **`Q1_2.c`**: Fixes the race condition by wrapping the read-modify-write update inside `#pragma omp critical`, ensuring `v = {1, 3, 0, 1, 0}`.

### 2. Static Scheduling & Implicit Barriers (`Q2.c`)
- Runs 2 threads (`omp_set_num_threads(2)`) over two consecutive `#pragma omp for schedule(static)` loops with complementary workloads (`i * 100000` and `(n - i) * 100000` iterations for `n = 12`).
- Highlights how the implicit barrier at the end of the first `omp for` forces the faster thread to wait before entering the second loop, timed with `omp_get_wtime()`.

### 3. Monte Carlo $\pi$ Estimation (`Q3.c` & `pi_results.csv`)
- Parallelizes Monte Carlo sampling across $N \in \{10, 100, 10^4, 10^6, 10^7, 10^8, 10^9\}$ points using `#pragma omp parallel reduction(+:inside)` and `#pragma omp for schedule(static)`.
- Uses a thread-local linear congruential generator (`nextRandom(&seed)`) seeded uniquely per thread (`12345u + tid * 98765u`) to avoid contention and shared PRNG state.
- Writes `Points,EstimatedPi,AbsoluteError,TimeSeconds` to `pi_results.csv` (converging to `3.1417140760` with absolute error `0.0001214224` in `1.281000` s at $N = 10^9$).

### 4. Recursive Task Parallelism (`Q4.c`)
- Computes the sum of a 6-node binary tree (`1 + 2 + 3 + 4 + 5 + 6 = 21`) using `#pragma omp parallel`, `#pragma omp single`, `#pragma omp task shared(...) if(...)`, and `#pragma omp taskwait`.

### 5. Default Loop Scheduling (`Q6.c`)
- Uses `omp_set_num_threads(4)` and `#pragma omp parallel for` over `n = 16` iterations to print which thread executes each iteration under the default schedule.

---

## How to Compile and Run

### Linux / WSL
```bash
gcc -O2 -fopenmp Q1_1.c -o Q1_1 && ./Q1_1
gcc -O2 -fopenmp Q1_2.c -o Q1_2 && ./Q1_2
gcc -O2 -fopenmp Q2.c -o Q2 && ./Q2
gcc -O2 -fopenmp Q3.c -lm -o Q3 && ./Q3
gcc -O2 -fopenmp Q4.c -o Q4 && ./Q4
gcc -O2 -fopenmp Q6.c -o Q6 && ./Q6
```

### Windows (MinGW-w64)
```powershell
gcc -O2 -fopenmp Q1_1.c -o Q1_1.exe; .\Q1_1.exe
gcc -O2 -fopenmp Q1_2.c -o Q1_2.exe; .\Q1_2.exe
gcc -O2 -fopenmp Q2.c -o Q2.exe; .\Q2.exe
gcc -O2 -fopenmp Q3.c -lm -o Q3.exe; .\Q3.exe
gcc -O2 -fopenmp Q4.c -o Q4.exe; .\Q4.exe
gcc -O2 -fopenmp Q6.c -o Q6.exe; .\Q6.exe
```
