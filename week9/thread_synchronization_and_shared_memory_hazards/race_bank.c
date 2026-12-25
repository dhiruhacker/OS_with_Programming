#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int bank_balance = 1000;

void *depositor(void *arg) {
    for (int i = 0; i < 100000; i++) {
        int temp = bank_balance;          /* 1. read */
        if (i % 1000 == 0) usleep(100);   /* small pause to show the race */
        bank_balance = temp + 10;          /* 2. add and write */
    }
    return NULL;
}

void *withdrawer(void *arg) {
    for (int i = 0; i < 100000; i++) {
        int temp = bank_balance;          /* 1. read */
        if (i % 1000 == 0) usleep(100);   /* small pause to show the race */
        bank_balance = temp - 10;          /* 2. subtract and write */
    }
    return NULL;
}

int main(void) {
    pthread_t a, b;

    pthread_create(&a, NULL, depositor, NULL);
    pthread_create(&b, NULL, withdrawer, NULL);

    pthread_join(a, NULL);
    pthread_join(b, NULL);

    printf("Final Balance: %d\n", bank_balance);
    return 0;
}


