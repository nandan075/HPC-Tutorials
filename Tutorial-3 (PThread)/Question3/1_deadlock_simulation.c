#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5

pthread_mutex_t chopsticks[NUM_PHILOSOPHERS];
pthread_t philosophers[NUM_PHILOSOPHERS];

void *philosopher_naive(void *arg) {
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % NUM_PHILOSOPHERS;

    printf("[Philosopher %d] Thinking...\n", id);
    usleep(rand() % 100000); // Thinking for a bit

    printf("[Philosopher %d] Hungry! Trying to pick up LEFT chopstick %d...\n", id, left);
    pthread_mutex_lock(&chopsticks[left]);
    printf("[Philosopher %d] Acquired LEFT chopstick %d.\n", id, left);

    // Introducing a deliberate delay creates simultaneous hold-and-wait condition
    usleep(100000); // 100ms pause

    printf("[Philosopher %d] Trying to pick up RIGHT chopstick %d...\n", id, right);
    pthread_mutex_lock(&chopsticks[right]); // Will deadlock when all 5 hold their left chopstick!
    printf("[Philosopher %d] Acquired RIGHT chopstick %d -> EATING...\n", id, right);

    usleep(200000); // Eating

    pthread_mutex_unlock(&chopsticks[right]);
    pthread_mutex_unlock(&chopsticks[left]);
    printf("[Philosopher %d] Finished eating and put down chopsticks.\n", id);

    return NULL;
}

int main() {
    int ids[NUM_PHILOSOPHERS];
    printf("=========================================================\n");
    printf(" Question 3: Dining Philosophers (Deadlock Simulation)\n");
    printf("=========================================================\n");
    printf("Each philosopher picks up left chopstick first, then right.\n");
    printf("Notice how execution halts in a DEADLOCK state!\n\n");

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_init(&chopsticks[i], NULL);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        ids[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher_naive, &ids[i]);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(philosophers[i], NULL);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_destroy(&chopsticks[i]);
    }

    return 0;
}
