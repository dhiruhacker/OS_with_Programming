#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t db_pool;

void *db_client(void *arg) {
    int id = *(int *)arg;

    sem_wait(&db_pool);     /* take one connection, or wait */
    printf("Thread %d acquired DB connection.\n", id);
    sleep(2);               /* pretend to use the database */
    printf("Thread %d releasing DB connection.\n", id);
    sem_post(&db_pool);     /* give the connection back */
    return NULL;
}

int main(void) {
    pthread_t threads[5];
    int ids[5] = {1, 2, 3, 4, 5};

    sem_init(&db_pool, 0, 3);   /* 3 connections */

    for (int i = 0; i < 5; i++)
        pthread_create(&threads[i], NULL, db_client, &ids[i]);

    for (int i = 0; i < 5; i++)
        pthread_join(threads[i], NULL);

    sem_destroy(&db_pool);
    return 0;
}


