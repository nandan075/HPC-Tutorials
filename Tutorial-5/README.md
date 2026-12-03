# Tutorial 5: Distributed Memory Programming with MPI

This directory contains C implementations using the **Message Passing Interface (MPI)** covering process initialization, blocking vs. non-blocking point-to-point communication, deadlock-free ring exchange, and 2D Cartesian neighbor communication.

---

## Directory Structure

```text
Tutorial-5/
├── Problem_01.c   # MPI process initialization and rank/size reporting
├── Problem_02.c   # Blocking point-to-point communication benchmark (MPI_Send / MPI_Recv)
├── Problem_03.c   # Non-blocking communication & overlap benchmark (MPI_Isend / MPI_Irecv)
├── Problem_04.c   # Deadlock-free ring communication using MPI_Sendrecv
├── Problem_05.c   # 2x2 grid nearest-neighbor exchange using MPI_Irecv / MPI_Isend / MPI_Waitall
└── README.md      # Tutorial documentation
```

---

## Program Overview

### Problem 1: MPI Initialization & World Rank (`Problem_01.c`)
- Initializes the MPI runtime (`MPI_Init`), queries `MPI_COMM_WORLD` rank and communicator size (`MPI_Comm_rank`, `MPI_Comm_size`), prints a greeting from each rank, and shuts down cleanly (`MPI_Finalize`).

### Problem 2: Blocking Point-to-Point Communication (`Problem_02.c`)
- Benchmarks blocking `MPI_Send` and `MPI_Recv` between Rank 0 and Rank 1 across three integer array sizes: **1 MB** (`250,000` ints), **10 MB** (`2,500,000` ints), and **50 MB** (`12,500,000` ints), averaged over 3 trials per size.
- Synchronizes each trial with `MPI_Barrier`, measures round-trip + computation time using `MPI_Wtime()`, and executes `dummy_computation()` sequentially after blocking communication completes.

### Problem 3: Non-Blocking Communication & Computation Overlap (`Problem_03.c`)
- Mirrors the `Problem_02.c` benchmark (`1 MB`, `10 MB`, `50 MB`, 3 trials) using `MPI_Isend` and `MPI_Irecv`.
- Overlaps `dummy_computation()` while the asynchronous transfers are in flight before synchronizing with `MPI_Wait`, allowing direct comparison against the blocking baseline in Problem 2.

### Problem 4: Ring Communication (`Problem_04.c`)
- Forms a logical ring across all `size` processes where each rank computes `next = (rank + 1) % size` and `previous = (rank - 1 + size) % size`.
- Uses `MPI_Sendrecv` to simultaneously send its rank forward and receive from its predecessor without risk of circular-wait deadlock.

### Problem 5: 2D Grid Neighbor Exchange (`Problem_05.c`)
- Maps `size == 4` processes onto a $2 \times 2$ grid (`row = rank / 2`, `column = rank % 2`) and identifies valid `up`, `down`, `left`, and `right` neighbors.
- Posts non-blocking `MPI_Irecv` and `MPI_Isend` operations for all valid neighbors and completes all transfers together via `MPI_Waitall`.

---

## How to Compile and Run

```bash
# Problem 1
mpicc -O2 Problem_01.c -o Problem_01
mpirun -np 4 ./Problem_01

# Problem 2 (Blocking Send/Recv benchmark)
mpicc -O2 Problem_02.c -o Problem_02
mpirun -np 2 ./Problem_02

# Problem 3 (Non-blocking Isend/Irecv benchmark)
mpicc -O2 Problem_03.c -o Problem_03
mpirun -np 2 ./Problem_03

# Problem 4 (Ring Sendrecv)
mpicc -O2 Problem_04.c -o Problem_04
mpirun -np 4 ./Problem_04

# Problem 5 (2x2 Grid Neighbor Exchange — requires exactly 4 processes)
mpicc -O2 Problem_05.c -o Problem_05
mpirun -np 4 ./Problem_05
```
