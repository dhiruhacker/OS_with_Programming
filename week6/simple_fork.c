// simple fork example
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    printf("Before fork | My PID: %d\n", getpid());

    fork(); // Creates the clone process here

    // Prints twice because two independent processes run this
    printf("After fork  | My PID: %d\n", getpid());

    return 0;
}

