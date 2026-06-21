#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 10000

int counter = 0;
pthread_mutex_t lock;

void* increment_with_mutex(void* arg) {
    pthread_mutex_lock(&lock);

    int temp = counter;
    temp++;
    counter = temp;

    pthread_mutex_unlock(&lock);

    return NULL;
}

void* increment_without_mutex(void* arg) {
    int temp = counter;

    for(volatile int i = 0; i < 1000; i++); 
    
    temp++;
    counter = temp;

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    printf("=== WITH MUTEX ===\n");

    counter = 0;
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_with_mutex, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Expected Counter: %d\n", NUM_THREADS);
    printf("Actual Counter: %d\n\n", counter);

    pthread_mutex_destroy(&lock);

    printf("=== WITHOUT MUTEX ===\n");

    counter = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_without_mutex, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Expected Counter: %d\n", NUM_THREADS);
    printf("Actual Counter: %d\n", counter);

    return 0;
}