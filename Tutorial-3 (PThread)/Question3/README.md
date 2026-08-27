# Question 3: Dining Philosophers Problem

## Problem Description
The **Dining Philosophers Problem** (introduced by Edsger Dijkstra) is a classic synchronization challenge:
* **5 philosophers** sit around a circular table with **5 chopsticks** (shared resources).
* Each philosopher alternates between **Thinking** and **Eating**.
* To eat, a philosopher requires **both** the left chopstick and the right chopstick.
* Chopsticks are shared with neighboring philosophers:
  $$\text{Left Chopstick} = i, \quad \text{Right Chopstick} = (i + 1) \bmod 5$$

---

## 1. Deadlock Simulation (`1_deadlock_simulation.c`)
* **Behavior**: Each philosopher picks up the left chopstick first, then the right chopstick.
* **Why Deadlock Occurs**: If all 5 philosophers become hungry simultaneously and each picks up their left chopstick:
  * Every philosopher holds 1 chopstick and waits for their neighbor's chopstick.
  * Satisfies all 4 Coffman conditions: Mutual Exclusion, Hold and Wait, No Preemption, and **Circular Wait**.
  * The system enters an unrecoverable **Deadlock** (infinite hang).

---

## 2. Solution 1: Resource Hierarchy / Asymmetric Ordering (`2_solution_resource_hierarchy.c`)
* **Strategy**: Impose a global total order on chopsticks ($0 < 1 < 2 < 3 < 4$).
* Each philosopher always requests the **lower-numbered chopstick first**, followed by the higher-numbered chopstick:
  $$\text{First} = \min(\text{left}, \text{right}), \quad \text{Second} = \max(\text{left}, \text{right})$$
* **Result**:
  * Philosophers 0, 1, 2, 3 pick left first ($i < i+1$).
  * Philosopher 4 picks right first ($\min(4, 0) = 0$).
  * This breaks the **Circular Wait** condition, guaranteeing that at least one philosopher can acquire both chopsticks and eat.

---

## 3. Solution 2: Concurrency Limiting via Semaphore (`3_solution_semaphore_limit.c`)
* **Strategy**: Limit the maximum number of philosophers allowed to sit/dine concurrently to **4** using a counting semaphore initialized to $4$ (`sem_init(&dining_room_capacity, 0, 4)`).
* **Proof (Pigeonhole Principle)**: With 5 chopsticks and at most 4 philosophers attempting to eat simultaneously, at least one philosopher is mathematically guaranteed to obtain both chopsticks.
* **Result**: Complete elimination of deadlock and starvation.

---

## How to Compile & Run (in WSL / Linux)

```bash
# 1. Deadlock Simulation (Demonstrates system hang)
gcc 1_deadlock_simulation.c -lpthread -o 1_deadlock_simulation
./1_deadlock_simulation

# 2. Solution 1 (Resource Hierarchy)
gcc 2_solution_resource_hierarchy.c -lpthread -o 2_solution_resource_hierarchy
./2_solution_resource_hierarchy

# 3. Solution 2 (Counting Semaphore)
gcc 3_solution_semaphore_limit.c -lpthread -o 3_solution_semaphore_limit
./3_solution_semaphore_limit
```
