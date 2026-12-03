# High Performance Computing (HPC) Tutorials & Lab Practicals

[![C / C++](https://img.shields.io/badge/Language-C%20%2F%20C%2B%2B-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![POSIX Threads](https://img.shields.io/badge/Concurrency-Pthreads-orange.svg)](https://man7.org/linux/man-pages/man7/pthreads.7.html)
[![OpenMP](https://img.shields.io/badge/Parallelism-OpenMP-red.svg)](https://www.openmp.org/)
[![MPI](https://img.shields.io/badge/Distributed-MPI-teal.svg)](https://www.mpi-forum.org/)
[![Profiling](https://img.shields.io/badge/Profiling-Gprof%20%7C%20Linux%20Perf-brightgreen.svg)](https://perf.wiki.kernel.org/)
[![Simulator](https://img.shields.io/badge/Simulation-BookSim%202.0-purple.svg)](https://github.com/booksim/booksim2)
[![Python](https://img.shields.io/badge/Visualization-Python%20%7C%20Matplotlib-yellow.svg)](https://matplotlib.org/)

A comprehensive collection of practical implementations, hardware-level profiling reports, network-on-chip simulations, shared-memory concurrency benchmarks (Pthreads & OpenMP), and distributed-memory message passing programs (MPI) developed for the High Performance Computing (HPC) curriculum.

---

## 📂 Repository Structure

```
HPC-Tutorials/
├── README.md                           # Main repository documentation
├── .gitignore                          # Git tracking ignore patterns
│
├── Tutorial-0/                         # Performance Profiling & Compiler Optimization
│   ├── mysort.c                        # Sorting kernels (Bubble Sort & Quick Sort)
│   ├── report.pdf                      # Formal engineering profiling report
│   ├── myreport.txt                    # Gprof output (-O0 baseline)
│   ├── report_O2.txt                   # Gprof output (-O2 optimization)
│   ├── report_O3.txt                   # Gprof output (-O3 vectorization)
│   ├── screenshots/                    # Linux perf and gprof execution captures
│   └── README.md                       # Comprehensive profiling matrix & analysis
│
├── Tutorial-1/                         # Network-on-Chip (NoC) Interconnection Simulation
│   └── booksim2/                       # BookSim 2.0 cycle-accurate network simulator
│       ├── src/                        # Simulator source, routing algorithms & topologies
│       │   ├── mesh_latency_plot.png   # Mesh topology packet latency curves
│       │   ├── torus_latency_plot.png  # Torus topology packet latency curves
│       │   ├── noc_latency_comparison.png # Interconnection comparison
│       │   └── plot_results.py         # Latency vs injection rate plotter
│       └── README.md                   # Simulation setup & reference
│
├── Tutorial-3 (PThread)/               # Shared Memory Parallel Programming (POSIX Threads)
│   ├── Question1/                      # Monte Carlo Pi Estimation
│   │   ├── Q1_Parallel.c               # Multithreaded Monte Carlo kernel (Pthreads)
│   │   ├── Q1_Sequential.c             # Serial baseline implementation
│   │   ├── benchmark_results.csv       # Convergence & thread scaling dataset
│   │   ├── generate_plots.py           # Automated benchmark & matplotlib generator
│   │   ├── show_plots.py               # Graphical viewer tool
│   │   ├── plots/                      # Scaling & error convergence charts
│   │   └── README.md                   # Theoretical derivation & discussion answers
│   │
│   ├── Question2/                      # Parallel Image Edge Detection (Sobel Filter)
│   │   ├── Q2_Parallel.c               # Row-decomposed 3x3 convolution kernel
│   │   ├── Q2_Sequential.c             # Serial Sobel filter implementation
│   │   ├── benchmark_results.csv       # Multicore speedup data on 4096x4096 images
│   │   ├── generate_plots.py           # Automated benchmarking & plot generator
│   │   ├── show_plots.py               # Graphical viewer tool
│   │   ├── plots/                      # Speedup & efficiency visualizations
│   │   └── README.md                   # Discussion questions & hardware bottleneck analysis
│   │
│   └── Question3/                      # The Dining Philosophers Problem & Synchronization
│       ├── deadlock.c                  # Base simulation illustrating circular wait deadlock
│       ├── Q3_solution.c               # Deadlock-free solution using asymmetric lock ordering
│       └── README.md                   # Coffman condition breakdown & mathematical proof
│
├── Tutorial-4/                         # Shared Memory Parallelism with OpenMP
│   ├── Q1_1.c                          # Unsynchronized shared-array update (data race demo)
│   ├── Q1_2.c                          # Race condition resolution using #pragma omp critical
│   ├── Q2.c                            # Static loop scheduling & implicit barrier analysis
│   ├── Q3.c                            # Monte Carlo Pi estimation with OpenMP reduction
│   ├── Q4.c                            # Recursive binary tree sum using OpenMP tasks
│   ├── Q6.c                            # Default OpenMP loop scheduling thread mapping
│   ├── pi_results.csv                  # Empirical Pi convergence & runtime dataset
│   └── README.md                       # OpenMP programs overview & run instructions
│
├── Tutorial-5/                         # Distributed Memory Programming with MPI
│   ├── Problem_01.c                    # MPI initialization & rank/size reporting
│   ├── Problem_02.c                    # Blocking point-to-point benchmark (MPI_Send/Recv)
│   ├── Problem_03.c                    # Non-blocking overlap benchmark (MPI_Isend/Irecv)
│   ├── Problem_04.c                    # Deadlock-free ring exchange (MPI_Sendrecv)
│   ├── Problem_05.c                    # 2x2 grid neighbor exchange (MPI_Irecv/Isend/Waitall)
│   └── README.md                       # MPI communication patterns & run guide
│
└── Graded_Tutorial/                    # Distributed Matrix Multiplication with MPI
    ├── matrix.c                        # Block-cyclic MPI matrix multiplication (10, 100, 1000)
    └── README.md                       # Block-cyclic algorithm & execution details
```

---

## 🔬 Tutorials Overview & Highlights

### 🔹 [Tutorial 0: Performance Profiling & Optimization](Tutorial-0/)
Investigates CPU execution dynamics, hardware performance counters, and compiler optimization impacts (`-O0`, `-O2`, `-O3`) on sorting algorithms with a dataset of 18,250 records.
* **Tools**: GNU Compiler (`gcc`), GNU Profiler (`gprof`), Linux Hardware Performance Counters (`perf stat`).
* **Key Findings**: 
  * `-O2` reduced instruction count from $10.27 \times 10^9$ to $1.34 \times 10^9$ (**86.9% reduction**), yielding an **8.38× speedup** on Bubble Sort.
  * Function inlining eliminated call overhead and reduced branch mispredictions to 0.10%.
  * Quick Sort ($O(N \log N)$) outperformed Bubble Sort ($O(N^2)$) by over **230×**.

---

### 🔹 [Tutorial 1: Interconnection Networks with BookSim 2.0](Tutorial-1/booksim2/)
Cycle-accurate simulation of Network-on-Chip (NoC) architectures to evaluate packet latency and throughput across diverse network topologies.
* **Topologies**: 2D Mesh, 2D Torus, Flattened Butterfly, Dragonfly.
* **Metrics**: Zero-load latency, saturation throughput, packet delay under uniform and non-uniform traffic patterns.

---

### 🔹 [Tutorial 3: Shared Memory Concurrency with Pthreads](Tutorial-3%20(PThread)/)
Explores parallel algorithm design, thread management, domain decomposition, and synchronization primitives.

1. **Question 1 — Monte Carlo $\pi$ Estimation**:
   * Independent parallel sampling using thread-safe `rand_r()` with distinct per-thread seeds.
   * Validates statistical error convergence scaling as $O(1/\sqrt{N})$ up to $N = 10^9$ points.
   * Evaluates speedup and parallel efficiency across 1 to 16 threads.

2. **Question 2 — Parallel Edge Detection (Sobel $3\times 3$ Convolution)**:
   * Row-wise domain decomposition of large image matrices ($4096 \times 4096$ pixels).
   * Attains over **$10\times$ speedup** on 16 threads ($0.295\text{s} \to 0.029\text{s}$).
   * Explores memory bus bandwidth limits and Amdahl's Law constraints.

3. **Question 3 — Dining Philosophers & Deadlock Resolution**:
   * Demonstrates how symmetrical lock acquisition fulfills all 4 Coffman conditions, causing a circular wait deadlock.
   * Resolves deadlock using **asymmetric resource acquisition** (the last philosopher acquires the right chopstick first).

---

### 🔹 [Tutorial 4: Shared Memory Parallelism with OpenMP](Tutorial-4/)
Demonstrates directive-based shared-memory parallelism in C using OpenMP constructs for synchronization, scheduling, reductions, and tasking.
* **Race Conditions & Mutual Exclusion (`Q1_1.c`, `Q1_2.c`)**: Contrasts unsynchronized shared-array increments against `#pragma omp critical`.
* **Scheduling & Barriers (`Q2.c`, `Q6.c`)**: Examines `#pragma omp for schedule(static)`, implicit barrier synchronization between complementary loops, and default loop iteration mapping across 4 threads.
* **Monte Carlo $\pi$ Reduction (`Q3.c`, `pi_results.csv`)**: Uses thread-local PRNG state with `#pragma omp parallel reduction(+:inside)`, achieving an error of `0.0001214224` at $N = 10^9$ samples in `1.281000` s.
* **Recursive Tasking (`Q4.c`)**: Computes a binary tree sum in parallel using `#pragma omp single`, `#pragma omp task`, and `#pragma omp taskwait`.

---

### 🔹 [Tutorial 5: Distributed Memory Programming with MPI](Tutorial-5/)
Explores distributed-memory message passing across multiple MPI processes using blocking, non-blocking, and structured neighbor communication.
* **Process Initialization (`Problem_01.c`)**: Reports rank and total process count in `MPI_COMM_WORLD`.
* **Blocking vs. Non-Blocking Benchmarks (`Problem_02.c`, `Problem_03.c`)**: Compares `MPI_Send`/`MPI_Recv` against `MPI_Isend`/`MPI_Irecv` + `MPI_Wait` overlapped with `dummy_computation()` across **1 MB**, **10 MB**, and **50 MB** integer payloads.
* **Ring Exchange (`Problem_04.c`)**: Uses `MPI_Sendrecv` for deadlock-free cyclic communication around a logical ring.
* **2D Grid Exchange (`Problem_05.c`)**: Implements $2 \times 2$ nearest-neighbor (`up`, `down`, `left`, `right`) communication using non-blocking `MPI_Irecv`, `MPI_Isend`, and `MPI_Waitall`.

---

### 🔹 [Graded Tutorial: Distributed Matrix Multiplication with MPI](Graded_Tutorial/)
Implements distributed square matrix multiplication ($C = A \times B$) across $N \in \{10, 100, 1000\}$ using **block-cyclic decomposition** (`BLOCK = 500`).
* **Communication Pattern**: Broadcasts input matrices $A$, $B$, and `sendcounts` via `MPI_Bcast`, distributes cyclically assigned element indices via `MPI_Scatterv`, and collects computed entries with `MPI_Gatherv` to reconstruct $C$ on Rank 0.

---

## 🛠️ Prerequisites & Setup

### Environment Requirements
* **Operating System**: Linux or Windows Subsystem for Linux (WSL / Ubuntu) (MinGW-w64 also supported for OpenMP)
* **C/C++ Toolchain**: `gcc` / `g++` (supporting C99/C11, C++11, and `-fopenmp`)
* **MPI Implementation**: OpenMPI or MPICH (`mpicc`, `mpirun`)
* **Libraries**: `pthread` (POSIX Threads), `m` (Math library), `gomp` (OpenMP)
* **Profiling Utilities**: `gprof`, `linux-tools` (`perf`)
* **Python Visualization**: Python 3.8+ with `matplotlib`, `pandas`, `numpy`

### Installing Dependencies (Ubuntu / Debian / WSL)
```bash
sudo apt update
sudo apt install build-essential gprof linux-tools-generic openmpi-bin libopenmpi-dev python3 python3-pip -y
pip3 install matplotlib pandas numpy
```

---

## 🚀 Quick Execution Guide

### Running Tutorial 0 (Profiling)
```bash
cd Tutorial-0
gcc -O2 -pg mysort.c -o mysort_O2
./mysort_O2
gprof mysort_O2 gmon.out > report_O2.txt
perf stat ./mysort_O2
```

### Running Tutorial 3 (Pthreads)

#### Question 1 (Monte Carlo $\pi$)
```bash
cd "Tutorial-3 (PThread)/Question1"
gcc Q1_Parallel.c -O2 -lpthread -lm -o Parallel
./Parallel 100000000 8

# Run automated scaling benchmarks & generate plots
python3 generate_plots.py
```

#### Question 2 (Edge Detection)
```bash
cd "Tutorial-3 (PThread)/Question2"
gcc Q2_Parallel.c -O2 -lpthread -lm -o Parallel
./Parallel 4096 8

# Run automated scaling benchmarks & generate plots
python3 generate_plots.py
```

#### Question 3 (Dining Philosophers)
```bash
cd "Tutorial-3 (PThread)/Question3"

# 1. Run Deadlock Simulation
gcc deadlock.c -lpthread -o deadlock
./deadlock

# 2. Run Deadlock-Free Solution
gcc Q3_solution.c -lpthread -o solution
./solution
```

### Running Tutorial 4 (OpenMP)
```bash
cd Tutorial-4

gcc -O2 -fopenmp Q1_1.c -o Q1_1 && ./Q1_1
gcc -O2 -fopenmp Q1_2.c -o Q1_2 && ./Q1_2
gcc -O2 -fopenmp Q2.c -o Q2 && ./Q2
gcc -O2 -fopenmp Q3.c -lm -o Q3 && ./Q3
gcc -O2 -fopenmp Q4.c -o Q4 && ./Q4
gcc -O2 -fopenmp Q6.c -o Q6 && ./Q6
```

### Running Tutorial 5 (MPI)
```bash
cd Tutorial-5

mpicc -O2 Problem_01.c -o Problem_01 && mpirun -np 4 ./Problem_01
mpicc -O2 Problem_02.c -o Problem_02 && mpirun -np 2 ./Problem_02
mpicc -O2 Problem_03.c -o Problem_03 && mpirun -np 2 ./Problem_03
mpicc -O2 Problem_04.c -o Problem_04 && mpirun -np 4 ./Problem_04
mpicc -O2 Problem_05.c -o Problem_05 && mpirun -np 4 ./Problem_05
```

### Running Graded Tutorial (MPI Matrix Multiplication)
```bash
cd Graded_Tutorial

mpicc -O2 matrix.c -o matrix
mpirun -np 4 ./matrix
```

---

## 📜 Author & License
* **Repository**: [nandan075/HPC-Tutorials](https://github.com/nandan075/HPC-Tutorials)
* **License**: Open-source educational repository for High Performance Computing coursework.
