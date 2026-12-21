#include <stdio.h>
#include <time.h>

int add(int a, int b) {
    return a + b;
}

int sub(int a, int b) {
    return a - b;
}

int mul(int a, int b) {
    return a * b;
}

int div(int a, int b) {
    if (b == 0) {
        printf("Error: Division by Zero!\n");
        return 0;
    }
    return a / b;
}

int main() {

    printf("Addition: %d\n", add(10, 5));
    printf("Subtraction: %d\n", sub(20, 5));

    time_t start_time = time(NULL);
    printf("Multiplication: %d\n", mul(2008555874, 500));
    time_t end_time = time(NULL);
    printf("Time taken for multiplication: %ld seconds\n", end_time - start_time);
    printf("Division: %d\n", div(1000, 10));

    return 0;
}




