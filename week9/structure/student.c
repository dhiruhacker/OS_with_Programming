#include <stdio.h>

// Blueprint for a custom student record
struct Student {
    int id;
    char name[20];
    char grade;
};

int main() {
    // 1. Create and initialize three instances of the struct
    struct Student s1 = {101, "Aarav", 'A'};
    struct Student s2 = {102, "Sita", 'B'};
    struct Student s3 = {103, "Ramesh", 'C'};

    // 2. Read the values using the dot operator
    printf("--- Student s1 Details ---\n");
    printf("ID: %d\n", s1.id);
    printf("Name: %s\n", s1.name);
    printf("Grade: %c\n", s1.grade);

    printf("--- Student s2 Details ---\n");
    printf("ID: %d\n", s2.id);
    printf("Name: %s\n", s2.name);
    printf("Grade: %c\n", s2.grade);

    printf("--- Student s3 Details ---\n");
    printf("ID: %d\n", s3.id);
    printf("Name: %s\n", s3.name);
    printf("Grade: %c\n", s3.grade);

    // 3. Memory architecture proof
    printf("Size of int id: %zu bytes\n", sizeof(s1.id));
    printf("Size of char name[20]: %zu bytes\n", sizeof(s1.name));
    printf("Size of char grade: %zu bytes\n", sizeof(s1.grade));
    // Sum of variables = 4 + 20 + 1 = 25. The extra 3 bytes is structure padding
    printf("Total Struct Size: %zu bytes\n", sizeof(s1));


    return 0;
}



