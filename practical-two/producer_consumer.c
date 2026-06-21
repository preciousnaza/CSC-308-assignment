#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define ITEMS_TO_PRODUCE 10

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

sem_t empty;
sem_t full;
sem_t mutex;

void* producer(void* arg) {
for (int i = 1; i <= ITEMS_TO_PRODUCE; i++) {


    sem_wait(&empty);
    sem_wait(&mutex);

    buffer[in] = i;
    printf("Produced: %d at position %d\n", i, in);

    in = (in + 1) % BUFFER_SIZE;

    sem_post(&mutex);
    sem_post(&full);

    sleep(1);
}

return NULL;


}

void* consumer(void* arg) {
int item;


for (int i = 1; i <= ITEMS_TO_PRODUCE; i++) {

    sem_wait(&full);
    sem_wait(&mutex);

    item = buffer[out];
    printf("Consumed: %d from position %d\n", item, out);

    out = (out + 1) % BUFFER_SIZE;

    sem_post(&mutex);
    sem_post(&empty);

    sleep(2);
}

return NULL;


}

int main() {
pthread_t prod, cons;


sem_init(&empty, 0, BUFFER_SIZE);
sem_init(&full, 0, 0);
sem_init(&mutex, 0, 1);

pthread_create(&prod, NULL, producer, NULL);
pthread_create(&cons, NULL, consumer, NULL);

pthread_join(prod, NULL);
pthread_join(cons, NULL);

sem_destroy(&empty);
sem_destroy(&full);
sem_destroy(&mutex);

printf("\nProducer-Consumer simulation completed successfully.\n");

return 0;


}
