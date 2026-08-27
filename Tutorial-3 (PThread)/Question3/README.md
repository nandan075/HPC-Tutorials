# Question 3: Dining Philosophers Problem & Deadlock Resolution

## Problem Description
The Dining Philosophers problem models resource sharing and synchronization:
* **5 philosophers** sit around a circular table.
* There are **5 chopsticks** (`chopsticks[0]` to `chopsticks[4]`).
* Each philosopher requires both the left chopstick and the right chopstick to eat:
  $$\text{Left Chopstick} = \text{id}, \quad \text{Right Chopstick} = (\text{id} + 1) \bmod 5$$

---

## 1. Deadlock Behavior (`deadlock.c`)

In the initial implementation:
```c
// Pick left chopstick
pthread_mutex_lock(&chopsticks[id]);
printf("Philosopher %d picked up left chopstick\n", id);

// Pick right chopstick
pthread_mutex_lock(&chopsticks[(id+1)%N]);
printf("Philosopher %d picked up right chopstick\n", id);
```

### Why Deadlock Happens:
If all 5 philosophers become hungry at the same time and each acquires their left chopstick:
1. **Hold and Wait**: Every philosopher holds 1 chopstick while waiting indefinitely for the adjacent chopstick.
2. **Circular Wait**: Philosopher 0 waits for 1, 1 waits for 2, ..., 4 waits for 0.
3. **Mutual Exclusion & No Preemption**: Chopsticks cannot be shared or forcibly seized.

This fulfills all four Coffman conditions, resulting in an unrecoverable system hang (**Deadlock**).

---

## 2. Deadlock Solution (`Q3_solution.c`)

### Strategy: Asymmetric Acquisition (Breaking Circular Wait)
To eliminate the circular wait dependency cycle, we enforce an asymmetric acquisition rule for the last philosopher:
* Philosophers $0, 1, 2, 3$ pick up their **left chopstick first**, then right.
* Philosopher $4$ (the last philosopher, $\text{id} = N-1$) picks up the **right chopstick first**, then left.

```c
if (id == N - 1) {
    // Last philosopher picks right chopstick first
    pthread_mutex_lock(&chopsticks[right]);
    pthread_mutex_lock(&chopsticks[left]);
} else {
    // Other philosophers pick left chopstick first
    pthread_mutex_lock(&chopsticks[left]);
    pthread_mutex_lock(&chopsticks[right]);
}
```

### Outcome:
* Circular wait is mathematically impossible.
* At any given moment, at least one philosopher is guaranteed to acquire both chopsticks, eat, and release them for their neighbors.
* Deadlock is completely prevented.

---

## How to Compile & Run (WSL / Linux)

```bash
# 1. Compile Deadlock Simulation
gcc deadlock.c -lpthread -o deadlock
./deadlock

# 2. Compile and Run Solved Implementation
gcc Q3_solution.c -lpthread -o solution
./solution
```
