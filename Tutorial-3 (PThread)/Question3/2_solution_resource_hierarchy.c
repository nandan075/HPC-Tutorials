#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5
#define EAT_ITERATIONS 3

pthread_mutex_t chopsticks[NUM_PHILOSOPHERS];
pthread_t philosophers[NUM_PHILOSOPHERS];

void *philosopher_hierarchy(void *arg) {
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % NUM_PHILOSOPHERS;

    // Resource hierarchy solution: Always pick lower-numbered chopstick first
    int first = (left < right) ? left : right;
    int second = (left < right) ? right : left;

    for (int iter = 1; iter <= EAT_ITERATIONS; iter++) {
        // Thinking
        printf("[Philosopher %d] Thinking (Round %d/%d)...\n", id, iter, EAT_ITERATIONS);
        usleep(50000 + rand() % 50000);

        // Hungry: Pick lower numbered chopstick first, then higher numbered
        printf("[Philosopher %d] Hungry! Picking Chopstick %d first...\n", id, first);
        pthread_mutex_lock(&chopsticks[first]);

        printf("[Philosopher %d] Picking Chopstick %d second...\n", id, second);
        pthread_mutex_lock(&chopsticks[second]);

        // Eating
        printf(">> [Philosopher %d] EATING with chopsticks %d & %d (Round %d/%d) <<\n", 
               id, first, second, iter, EAT_ITERATIONS);
        usleep(100000 + rand() % 50000);

        // Put down chopsticks in reverse order
        pthread_mutex_unlock(&chopsticks[second]);
        pthread_mutex_unlock(&chopsticks[first]);

        printf("[Philosopher %d] Done eating round %d, released chopsticks %d & %d.\n\n", 
               id, iter, first, second);
    }

    return NULL;
}

int main() {
    int ids[NUM_PHILOSOPHERS];
    printf("====================================================================\n");
    printf(" Question 3: Dining Philosophers (Solution 1: Resource Hierarchy)\n");
    printf("====================================================================\n");
    printf("Strategy: Philosophers always lock lower-numbered chopstick first.\n");
    printf("This breaks the circular wait condition -> 100%% DEADLOCK-FREE!\n\n");

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_init(&chopsticks[i], NULL);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        ids[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher_hierarchy, &ids[i]);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(philosophers[i], NULL);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_destroy(&chopsticks[i]);
    }

    printf("====================================================================\n");
    printf(" SUCCESS: All 5 philosophers finished eating without any deadlock!\n");
    printf("====================================================================\n");
    return 0;
}
