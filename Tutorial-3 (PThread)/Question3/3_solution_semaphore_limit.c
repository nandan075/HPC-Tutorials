#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5
#define EAT_ITERATIONS 3

pthread_mutex_t chopsticks[NUM_PHILOSOPHERS];
sem_t dining_room_capacity; // Limit concurrent diners to (NUM_PHILOSOPHERS - 1) = 4
pthread_t philosophers[NUM_PHILOSOPHERS];

void *philosopher_semaphore(void *arg) {
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % NUM_PHILOSOPHERS;

    for (int iter = 1; iter <= EAT_ITERATIONS; iter++) {
        // Thinking
        printf("[Philosopher %d] Thinking (Round %d/%d)...\n", id, iter, EAT_ITERATIONS);
        usleep(50000 + rand() % 50000);

        // Wait for permission to enter dining room (max 4 diners allowed at once)
        sem_wait(&dining_room_capacity);

        // Pick up chopsticks
        pthread_mutex_lock(&chopsticks[left]);
        pthread_mutex_lock(&chopsticks[right]);

        // Eating
        printf(">> [Philosopher %d] EATING with chopsticks %d & %d (Round %d/%d) <<\n", 
               id, left, right, iter, EAT_ITERATIONS);
        usleep(100000 + rand() % 50000);

        // Release chopsticks
        pthread_mutex_unlock(&chopsticks[right]);
        pthread_mutex_unlock(&chopsticks[left]);

        // Leave dining room
        sem_post(&dining_room_capacity);

        printf("[Philosopher %d] Done eating round %d, left dining room.\n\n", id, iter);
    }

    return NULL;
}

int main() {
    int ids[NUM_PHILOSOPHERS];
    printf("====================================================================\n");
    printf(" Question 3: Dining Philosophers (Solution 2: Concurrency Limiting)\n");
    printf("====================================================================\n");
    printf("Strategy: Counting semaphore limits max active diners to 4.\n");
    printf("Pigeonhole Principle guarantees at least 1 philosopher can always eat!\n\n");

    // Initialize counting semaphore to 4
    sem_init(&dining_room_capacity, 0, NUM_PHILOSOPHERS - 1);

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_init(&chopsticks[i], NULL);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        ids[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher_semaphore, &ids[i]);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(philosophers[i], NULL);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_destroy(&chopsticks[i]);
    }
    sem_destroy(&dining_room_capacity);

    printf("====================================================================\n");
    printf(" SUCCESS: All philosophers dined happily without deadlock or starvation!\n");
    printf("====================================================================\n");
    return 0;
}
