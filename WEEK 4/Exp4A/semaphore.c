
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_PORTS 5
#define NUM_THREADS 10

sem_t port_semaphore;

void *open_port(void *arg) {
    int thread_id = *(int *)arg;

    sem_wait(&port_semaphore);

    printf("Port opened by Thread %d\n", thread_id);
    sleep(2);

    printf("Port closed by Thread %d\n", thread_id);

    sem_post(&port_semaphore);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_id[NUM_THREADS];

    sem_init(&port_semaphore, 0, MAX_PORTS);

    printf("Port Management using Semaphore\n");
    printf("Maximum available ports: %d\n\n", MAX_PORTS);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_id[i] = i + 1;

        pthread_create(&threads[i], NULL,
                       open_port, &thread_id[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&port_semaphore);

    printf("\nAll ports closed successfully.\n");

    return 0;
}
