//
// Created by bripl on 5/1/2026.
//
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <time.h>
#define TIMEOUT 3
#define SLEEPTIME 500

pthread_mutex_t *sticks;
int nThreads;
time_t *progress;
pthread_mutex_t progress_lock;

// Non-critical section
void thinking();

// Acquire lock
void pickUpChopsticks(int threadIndex);

// Critical section
void eating();

// Release lock
void putDownChopsticks(int threadIndex);

void *philosopher(void *pVoid);

void update_progress(void);

int main(int argc, char *argv[]) {
    int i;
    if (argc != 2) {
        printf("Incorrect number of args");
        return 1;
    }
    srand(time(NULL));
    nThreads = atoi(argv[1]);
    sticks = malloc(sizeof(pthread_mutex_t) * nThreads);
    progress = malloc(sizeof(time_t) * nThreads);
    pthread_mutex_init(&progress_lock, NULL);
    pthread_t threads[nThreads];
    int indexes[nThreads];

    for (i = 0; i < nThreads; i++) {
        pthread_mutex_init(&sticks[i], NULL);
    }

    for (i = 0; i < nThreads; i++) {
        progress[i] = time(NULL);
    }

    for (i = 0; i < nThreads; i++) {
        indexes[i] = i;
        pthread_create(&threads[i], NULL, philosopher, &indexes[i]);
    }

    int finished = 0;
    time_t now;
    while (!finished) {
        usleep(500);
        now = time(NULL);
        finished = 1;
        for (i = 0; i < nThreads; i++) {
            if (pthread_tryjoin_np(threads[i], NULL) != 0) {
                finished = 0;
            }
            pthread_mutex_lock(&progress_lock);
            time_t last = progress[i];
            pthread_mutex_unlock(&progress_lock);
            if (now - last > TIMEOUT) {
                printf("Deadlock detected. Exiting...%d\n", i);
                finished = 1;
            }
        }
    }


    free(sticks);
    return 0;
}

void update_progress(const int threadIndex) {
    pthread_mutex_lock(&progress_lock);
    progress[threadIndex] = time(NULL);
    pthread_mutex_unlock(&progress_lock);
}

void pickUpChopsticks(int threadIndex) {
    int left_i = threadIndex, right_i = (threadIndex+1)%nThreads;
    while (1) {
        pthread_mutex_lock(&sticks[left_i]);
        if (pthread_mutex_trylock(&sticks[right_i]) == 0) {
            break;
        }
        pthread_mutex_unlock(&sticks[left_i]);
        usleep(50);
    }
}

void putDownChopsticks(int threadIndex) {
    int left_i = threadIndex, right_i = (threadIndex+1)%nThreads;

    pthread_mutex_unlock(&sticks[left_i]);
    pthread_mutex_unlock(&sticks[right_i]);
}




void *philosopher(void *pVoid) {
    const int threadIndex = *(int *)pVoid;
    printf("Philosopher %d is thinking\n", threadIndex);
    thinking();
    printf("Philosopher %d ends thinking\n", threadIndex);
    pickUpChopsticks(threadIndex);
    printf("Philosopher %d is eating\n", threadIndex);
    eating();
    update_progress(threadIndex);
    printf("Philosopher %d ends eating\n", threadIndex);
    putDownChopsticks(threadIndex);
    return NULL;
}

void thinking() {
    const int r = rand() % SLEEPTIME + 1;
    usleep(r);
}
void eating() {
    const int r = rand() % SLEEPTIME + 1;
    usleep(r);
}