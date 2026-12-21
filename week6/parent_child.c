#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int shared_var = 100;
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        shared_var = 200;
        printf("Child: %d\n", shared_var);
    } else {
        // Parent process
        wait(NULL);
        printf("Parent: %d\n", shared_var);
    }
    return 0;
}