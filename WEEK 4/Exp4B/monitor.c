
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_OPEN_PORTS 5
#define NUM_THREADS 10

typedef struct {
    int available_ports;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
} PortMonitor;

PortMonitor monitor;

void open_port(int id) {
    pthread_mutex_lock(&monitor.mutex);

    while (monitor.available_ports == 0) {
        pthread_cond_wait(&monitor.condition,
                          &monitor.mutex);
    }

    monitor.available_ports--;

    printf("Port opened by Thread %d\n", id);

    pthread_mutex_unlock(&monitor.mutex);
}

void close_port(int id) {
    pthread_mutex_lock(&monitor.mutex);

    monitor.available_ports++;

    printf("Port closed by Thread %d\n", id);

    pthread_cond_signal(&monitor.condition);

    pthread_mutex_unlock(&monitor.mutex);
}

void *port_handler(void *arg) {
    int id = *(int *)arg;

    open_port(id);

    sleep(2);

    close_port(id);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_id[NUM_THREADS];

    monitor.available_ports = MAX_OPEN_PORTS;

    pthread_mutex_init(&monitor.mutex, NULL);
    pthread_cond_init(&monitor.condition, NULL);

    printf("Port Management using Monitor\n");
    printf("Maximum available ports: %d\n\n",
           MAX_OPEN_PORTS);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_id[i] = i + 1;

        pthread_create(&threads[i], NULL,
                       port_handler, &thread_id[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&monitor.mutex);
    pthread_cond_destroy(&monitor.condition);

    printf("\nAll ports closed successfully.\n");

    return 0;
}
