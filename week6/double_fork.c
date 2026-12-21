#include <stdio.h>
#include <unistd.h>

int main() {
    fork(); // First fork
    printf("After first fork  | My PID: %d\n", getpid());
    fork(); // second fork
    printf("After second fork | My PID: %d\n", getpid());
    return 0;
}