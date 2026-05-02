#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

void *philosopherThread(void* pVoid);

void creatPhilosophers( int nThreads);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Requires a integer parameter");
    }

    const int nThreads = atoi(argv[1]);
    printf("Bryan Palomo Assignment 4: # of threads = %d", nThreads);

    creatPhilosophers(nThreads);

    return 0;
}


void *philosopherThread(void* pVoid) {
    printf("This is philosopher %d\n", *(int*) pVoid);
    return NULL;
}

void creatPhilosophers(const int nThreads) {
    int i;
    pthread_t thread_pool[nThreads];
    int thread_ids[nThreads];

    for (i = 0; i < nThreads; i++) {
        thread_ids[i] = i;
        if (pthread_create(&thread_pool[i], NULL, philosopherThread, &thread_ids[i]) != 0) {
            printf("Error creating thread\n");
            exit(1);
        }
    }
    for (i = 0; i < nThreads; i++) {
        pthread_join(thread_pool[i], NULL);
    }
    printf("%d threads have completed successfully!", nThreads);
}