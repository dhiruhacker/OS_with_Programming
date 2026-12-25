#include <stdio.h>
#include <pthread.h>

int bank_balance = 1000;
pthread_mutex_t account_lock;

void *depositor(void *arg) {
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&account_lock);
        bank_balance += 10;                 /* critical section */
        pthread_mutex_unlock(&account_lock);
    }
    return NULL;
}

void *withdrawer(void *arg) {
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&account_lock);
        bank_balance -= 10;                 /* critical section */
        pthread_mutex_unlock(&account_lock);
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    pthread_mutex_init(&account_lock, NULL);
    pthread_create(&t1, NULL, depositor, NULL);
    pthread_create(&t2, NULL, withdrawer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final Balance: %d\n", bank_balance);
    pthread_mutex_destroy(&account_lock);
    return 0;
}


