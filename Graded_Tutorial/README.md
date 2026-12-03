# Graded Tutorial: Distributed Matrix Multiplication with MPI

This directory contains an MPI implementation of parallel square matrix multiplication ($C = A \times B$) using **block-cyclic workload distribution** and collective variable-length scatter/gather primitives.

---

## Directory Structure

```text
Graded_Tutorial/
├── matrix.c    # MPI block-cyclic matrix multiplication across N = 10, 100, 1000
└── README.md   # Implementation overview & execution guide
```

---

## Implementation Overview (`matrix.c`)

- **Test Sizes**: Evaluates three square matrix dimensions sequentially: $10 \times 10$, $100 \times 100$, and $1000 \times 1000$.
- **Initialization & Broadcast**: Rank 0 generates input matrices $A$ and $B$ deterministically (`srand(10)`, entries in $[0, 9]$) and broadcasts both arrays to all ranks using `MPI_Bcast`.
- **Block-Cyclic Distribution (`BLOCK = 500`)**:
  - Rank 0 partitions the $N^2$ output elements into contiguous blocks of `500` elements and assigns block `b` to `owner = b % size`.
  - Computes per-rank element counts (`sendcounts`) and offsets (`displs`), reorders target element indices into `send_idx`, and broadcasts `sendcounts` to all ranks.
- **Variable-Sized Scatter & Gather**:
  - `MPI_Scatterv` distributes each rank's assigned element indices (`local_idx`).
  - Every rank computes the row/column dot products `C[row * N + col] = sum_k A[row * N + k] * B[k * N + col]` independently.
  - `MPI_Gatherv` collects computed element values back to Rank 0, which reconstructs the full result matrix $C$ (and prints the full $10 \times 10$ matrix when $N = 10$).

---

## How to Compile and Run

```bash
mpicc -O2 matrix.c -o matrix
mpirun -np 4 ./matrix
```
