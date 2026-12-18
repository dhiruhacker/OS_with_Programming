
#include <stdio.h>

// Structure definition
struct PCB {
    int process_id;
    int priority;
    char process_state;
    int memory_size;
};

int main() {

    // Print the size of the PCB structure
    printf("Size of struct PCB: %zu bytes\n", sizeof(struct PCB));

    return 0;
}



