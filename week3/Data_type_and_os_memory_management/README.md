# Data Types and OS Memory Management — Lab Report

**Course:** Operating Systems
**Lab:** 3 — Data Types and Process Memory Layout
**Language / Tools:** C (GCC), VS Code, Linux terminal

---

<div align='justify'>

## 1. Introduction

A data type is a promise. It’s a deal made between the programmer, the compiler and the operating system. This promise says three things: how bytes to set aside, how to understand those bytes and what kinds of actions can be done with them. When a variable is created, the operating system needs to give it space. Either memory or virtual memory. So the data type you pick directly shapes how memory is used.

This lab has three parts:

1. **Lab 1** checks the size of the C data types on my computer using the `sizeof()` function. It shows how much space each type takes up.

2. **Lab 2** prints the memory addresses of variables that live in areas. Data, BSS, Stack and Heap. This helps me see how the operating system organizes memory for a program.

3. **Pointer and Heap Allocation (Listing 3)** explains how a pointer stores its value on the stack, while the actual data it points to is stored in the heap. This shows how pointers work and where memory is really used.
</div>
<div align='justify'>

---

## 2. Lab 1 — Data Type Size Exploration

### 2.1 Objective

Use `sizeof()` to find out how much memory each data type uses on my system and explain why `long` can have a different size on different systems.

### 2.2 Source Code

<div align = 'center'>
<img src="/Data_type_and_os_memory_management/screen_shot/lab1.png" >
<p>Figure 1:- Source code of printing data type size </p>

</div>

### 2.3 Explanation of the Source Code

- `#include <stdio.h>` brings in `printf`, which is used to display results.
- `sizeof(type)` is evaluated by the compiler at compile time and returns the number of bytes the type occupies on the target system.
- `sizeof` returns a value of type `size_t`, so the matching format specifier is `%zu`. Using `%d` here would be incorrect and could print wrong values.
- The program prints the seven types required by the lab, plus the pointer size, since the pointer size shows whether the system is 32-bit or 64-bit.

### 2.4 Compilation and Execution
<div align="center">
<img src="/Data_type_and_os_memory_management/screen_shot/lab_out.png" >
<p>Figure 2:- Output of Data Type and its Sizes </p>
</div>

### 2.7 Why might `sizeof(long)` differ between 32-bit and 64-bit systems?

The size of `long` is not fixed in the C language. It changes depending on the data model that the compiler and operating system used. On 32-bit systems, like those using the ILP32 model, `long` is 4 bytes. That is the size as a pointer. On 64-bit Linux and macOS, which follow the LP64 model, `long` becomes 8 bytes. This lets it match the 64-bit pointer size and store memory addresses and big file offsets.. On 64-bit Windows, the LLP64 model is used, where `long` stays at 4 bytes. So the size of `long` depends not on the hardware, but also on the operating system and the compiler.

## 2.8 Observation

The sizes of `char`, `float`. Double` stay the same no matter which architecture is used.. Long` and the pointer get bigger on 64-bit systems. Because of this, programs that need to work the same across platforms should use types with fixed sizes. The best way to do this is to use `int32_t` and `int64_t` from the `<stdint.h>` header. These types guarantee sizes and help avoid problems when code runs on different systems.

---

## 3. Lab 2 — Memory Segment Address Mapping

### 3.1 Objective

Observe where different kinds of variables live in a process's address space, check the memory layout described in the handout, and measure the distance between the stack and the heap.


### 3.3 Source Code
<div align="center">
<img src="/Data_type_and_os_memory_management/screen_shot/lab2.png" alt='lab2.c' >
<p>Figure 3:- Source code of Memory segment address </p>

</div>

### 3.4 Explanation of the Source Code

- **`global_var = 150`**: a global variable with an initial value. The compiler stores the value 150 in the executable, so it lands in the **Data segment**.
- **`bss_var`**: a global variable with no initial value. It is zero-filled by the OS at program start, so it lands in the **BSS segment**. Because it has no stored value, BSS takes no space in the executable file.
- **`local_var = 30`**: a local variable inside `main()`. It is created in `main`'s stack frame and so lives on the **Stack**.
- **`static int local_static = 20`**: although declared inside a function, the `static` keyword gives it program-lifetime storage, so it goes in the **Data segment**, not the stack.
- **`malloc(sizeof(int))`**: requests 4 bytes at run time from the **Heap**. The returned address is stored in the pointer `heap_var`.
- **Pointer vs. data:** `&heap_var` is the address of the pointer itself, which is on the Stack. `heap_var` (without `&`) is the address it points to, which is on the Heap. This is the idea that "pointers bridge the stack and the heap."
- **`uintptr_t`**: an integer type wide enough to hold an address, used here so the two addresses can be subtracted safely.
- **`free(heap_var)`**: returns the memory to the allocator so the program does not leak memory.
- The `%p` format specifier prints a pointer, and each argument is cast to `(void *)` as the standard requires.

### 3.5 Compilation and Execution
<div align="center">
<img src="/Data_type_and_os_memory_management/screen_shot/lab2_out.png" alt="lab2_out" >
<p>Figure 4:- Output of Variable address Mapping </p>
</div>

### 3.8 Analysis (Lab Questions)

**Which segment has the highest addresses?**
The **Stack** has the highest addresses (for example `0x7ffd...`). It sits at the top of the user address space and grows downward.

**Which segment has the lowest addresses?**
The **Data/BSS** segments have the lowest addresses (for example `0x404...`, or `0x55...` for a position-independent executable), just above the program's text segment.

**What is the address difference between stack and heap?**
In my run, the stack address minus the heap address was `<fill from your output>` bytes. The gap is very large because the heap grows upward from the low end of memory and the stack grows downward from the high end, with a large unused region between them.

### 3.9 Observation 


In this experiment I saw that variables are placed in different regions of memory depending on how they are declared. Global and static variables (Data/BSS) had the lowest addresses, the heap block was above them, and the stack variables were at the highest addresses, which matches the layout in Fig. 1 of the handout. I also saw that the pointer `heap_var` lives on the stack while the memory it points to lives on the heap. Running the program several times gave different stack and heap addresses, which is due to ASLR (Address Space Layout Randomization), a security feature that randomizes the layout on each run.

---

## 4. Pointer and Memory Allocation (Stack vs. Heap)

### 4.1 Objective

Show that a pointer and the data it points to are stored in two different places: the pointer variable itself is on the **stack**, while the memory it refers to is allocated on the **heap**.

### 4.2 Source Code

<div align="center">
<img src="/Data_type_and_os_memory_management/screen_shot/lab3.png" alt='lab3' >
<p>Figure 5:- Source code of Pointer program </p> </div>


### 4.3 Explanation of the Source Code

- **`int *forheap;`** declares a pointer to an `int`. The pointer is an ordinary local variable (8 bytes on a 64-bit system), so it is created on the **stack**. At this point it holds no valid address, so it must not be used yet.
- **`malloc(sizeof(int))`** asks the OS and C library for 4 bytes on the **heap** and returns the address of that block. The `(int *)` cast converts the generic `void *` result into an `int *`. This line must come *before* the pointer is used. Writing through `forheap` before `malloc` would store data at an unknown address and is likely to crash the program with a segmentation fault.
- **`if (forheap == NULL)`** checks that the allocation succeeded. `malloc` returns `NULL` when memory is not available.
- **`*forheap = 30;`** is the dereference operator. It writes the value 30 into the heap block that the pointer refers to.
- **`&forheap`** is the address of the pointer variable itself, which is a stack address. **`forheap`** (without `&`) is the value stored inside the pointer, which is the heap address. This difference is the main point of the program.
- **`*forheap`** reads back the value stored at the heap address, which prints 30.
- **`free(forheap);`** gives the memory back to the allocator. The handout's version leaves this out, but unreleased heap memory causes a memory leak in longer programs, so I added it.

### 4.4 Compilation and Execution
<div align="center">
<img src="/Data_type_and_os_memory_management/screen_shot/lab3_out.png" alt='lab3_out' >
<p>Figure 5:- Source code of Pointer program </p> </div>



### 4.7 Observation


From this program I learned that a pointer and its target are two separate objects in different memory regions. The pointer was on the stack and the data I stored was on the heap, so the two addresses printed were very different. I also learned that `malloc` must be called before the pointer is dereferenced, and that heap memory should be released with `free`.

---

## 5. Conclusion

<div align='justify'>These two labs showed me how data types and the way the OS handles memory fit. Lab 1 made it clear that the size of data types depends on the system. This is really true for `long` and pointers, which shift between 32-bit and 64-bit machines. Lab 2 showed that the OS gives every process a virtual address space. That space is split into Data, BSS, Heap and Stack. The stack sits at the global data sits at the bottom. The pointer program then brought both ideas together. A pointer variable lives on the stack. Points to memory that is allocated on the heap. The stack is handled for you,. The heap is something you have to manage yourself.
</div>

---

## 6. Repository Structure

```
./Data_type_and_os_memory_management
├── README.md                 <- this report
├── type_size.c               <- Lab 1 source code
├── obj_variable_add.c        <- Lab 2 source code
├── pointer_&_memory_allo.c   <- Pointer and heap program
└── screen_shot/
    ├── lab1_.png         <- screenshot: source code of Lab1
    ├── lab_out.png       <- screenshot: output of lab1
    ├── lab2_.png         <- screenshot: Source code of lab2
    ├── lab2_out.png      <- screenshot: Lab 2 output
    ├── lab3_.png         <- screenshot: Source code of lab 3
    └── lab3_out.png      <- screenshot: pointer program output
```
</div>