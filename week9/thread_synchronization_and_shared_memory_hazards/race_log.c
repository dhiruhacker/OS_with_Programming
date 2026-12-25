#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

char log_buffer[50];
int log_index = 0;

void *writer(void *arg) {
    char id = *(char *)arg;

    for (int i = 0; i < 5; i++) {
        int current = log_index;    /* 1. read the index */
        usleep(100);                /* small delay so the race is easy to see */
        log_buffer[current] = id;   /* 2. write my ID */
        log_index = current + 1;    /* 3. increase the index */
    }
    return NULL;
}

int main(void) {
    pthread_t threads[3];
    char ids[3] = {'1', '2', '3'};  /* simple thread IDs */

    for (int i = 0; i < 3; i++)
        pthread_create(&threads[i], NULL, writer, &ids[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);

    printf("Final log_index: %d (expected 15)\n", log_index);
    printf("Log buffer: %s\n", log_buffer);
    return 0;
}



