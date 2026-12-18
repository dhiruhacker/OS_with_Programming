# OS Lab: C Structures and the Process Control Block (PCB)
<div align="justify">
This repo has my lab work on C structures. In Lab 1, There are made a simple Student struct and checked how much memory it uses. In Lab 2, There are used a struct to build a small OS Process Table, where every struct works like a Process Control Block (PCB).

## Folder Structure

```
.
├── README.md
├── student.c
├── pcb_table.c
└── screenshots/
```



# Lab 1: Student Struct
---

## Introduction

A struct in C lets us group different types of variables under one name. In this Lab 1, I made a `Student` struct that holds an id, a name and a grade. Then I created three students, printed their details with the dot operator, and checked the size of the struct using `sizeof`.

## Source Code
<div align="center">
<img src="./screen_shot/source_code.png" alt='source code', width="700">
<p>Figure 1: Source Code of student.c</p>
</div>

## What the Code Does

First, There was defined the blueprint using the `struct` keyword. It has three members: `id` (int), `name` (a char array of 20) and `grade` (char). The blueprint itself does not take any memory, it only tells the compiler how the data looks.

Inside `main` there was created three variables of this type, `s1`, `s2` and `s3`, and gave each one its own data right when declared it. The first one is the original student and the other two are the extra instances with new data.

After that, There are used the dot operator to read each member and print it. Name is printed with `%s` because it is a string, and grade is printed with `%c` because it is a single character.

At the end there is used `sizeof` to print the size of each member and the size of the whole struct. This shows the padding that the compiler adds.

## Output

<div align="center">
<img src="./screen_shot/lab1_out.png" alt='source code', width="700">
<p>Figure 2: Output of Student.c</p>
</div>

---
## Questions and Short Notes

**1. Which punctuation mark or operator is used to access a single item inside a struct variable?**

The dot operator `.` is used. For example `s1.id` gives the id of s1.

**2. How does the computer arrange the variables of a struct inside the physical RAM?**

These are stored together in one memory block in the same order in which we write inside the struct. These are given some offset from the starting of the struct. The compiler might even keep some gap between them so that each one has a good address position. In my case, the struct consists of `id` from 0 to 3, `name` from 4 to 23, `grade` at an offset 24 and finally three padding bytes.

**3. Where does the extra space come from when the struct is bigger than the sum of its variables?**

This is padding of structure. Access to the variable stored in memory becomes fast for the CPU when the address of the variable is a multiple of the size of the variable. So, the compiler adds some padding bytes to the variable to make it aligned correctly. Moreover, the size of the entire struct gets padded in such a way so that it becomes a multiple of the alignment requirement of its largest member, which is 4 in our case because of the int data type. In the original struct, the size of the variable is 5 bytes (4+1), and the size is padded to 8 bytes; hence, the padding becomes 3 bytes. In the modified struct, the size of the variable is 25 bytes (4+20+1), and the size gets padded to 28 bytes, so the padding becomes 3 bytes.

**4. Which keyword is used at the start to create a custom compound data type?**

The keyword is `struct` to used at the start to create a custom compund data type.

**5. Define name inside Student and create 2 more instances with new data.**

There was added `char name[20];` inside the `Student` struct and also created `s2` as `{102, "Sita", 'B'}` and `s3` as `{103, "Ramesh", 'C'}`. 

---

# Lab 2: OS Process Control Block (PCB) Table

## Introduction

Whenever a process is executed by the operating system, the OS maintains an information structure known as the Process Control Block `(PCB)` to keep track of the process. The information maintained by the PCB includes the Process ID `(PID)`, the state of the process, the Program Counter `(PC)` value, and a copy of the `CPU` registers. A struct in C programming language fits very well into the structure of a `PCB`.

## Source Code

<div align="center">
<img src="./screen_shot/pcb_stuct.png" alt='source code', width="700">
<p>Figure 3: Source code of PCB table</p>
</div>


## What the Code Does

First, There was defined a `struct PCB` which consists of five elements: process ID, state char, program counter, four saved CPU registers stored in an array and burst time.

Next, There are also defined an array consisting of three PCBs named `process_table` in `main()`. It is a miniature kernel process table. Process 101 is in the Running state, process 102 is in the Ready state and process 103 is in the Waiting state.

Finally, a `for` loop traverses the above array and prints process ID, state, program counter and burst time for each process. Program counter is printed in hexadecimal format using `%X` since addresses are usually printed in hexadecimal format.

## Output
<div align="center">
<img src="./screen_shot/pcb_source_out.png" alt='source code', width="700">
<p>Figure 4: Output of PCB table</p>
</div>


## Observations

- PID 101 is in the Running state (`X`) and its program counter is 0x4000.
- PID 102 is in the Ready state (`R`), so it is waiting for the CPU.
- PID 103 is in the Waiting state (`W`), so it is waiting for an I/O operation to finish.

## Discussion and Verification Questions

**1. Memory alignment and padding: what is the theoretical size of `struct PCB`?**

Here is how the compiler lays out the struct (on a normal 64-bit Linux system where `int` is 4 bytes):

| Member | Size | Offset |
|---|---|---|
| `int pid` | 4 bytes | 0 |
| `char state` | 1 byte | 4 |
| padding | 3 bytes | 5 to 7 |
| `int pc` | 4 bytes | 8 |
| `int cpu_registers[4]` | 16 bytes | 12 |
| `int burst_time` | 4 bytes | 28 |

The members add up to 29 bytes, but the total size is 32 bytes. The 3 extra bytes are padding.

The padding comes after the 1-byte `state`. The next member `pc` is an `int` and it must start at an address that is a multiple of 4, so the compiler skips 3 bytes. The `cpu_registers` array is made of ints, so it also needs 4-byte alignment, but it already lands on offset 12, so it needs no padding. The final size of 32 is a multiple of 4, so no padding is needed at the end. This way the CPU can fetch each int in one aligned word fetch, which is faster. let `PCB` check this by printing `sizeof(struct PCB)`:

## Source Code

<div align="center">
<img src="./screen_shot/pcb_size_source.png" alt='source code', width="700">
<p>Figure 5: source code of PCB size checking</p>
</div>

## Output

<div align="center">
<img src="./screen_shot/size_checking_pcb.png" alt='source code', width="700">
<p>Figure 6: Output of PCB size checking</p>
</div>




**2. Context switching: what are `pc` and `cpu_registers` used for, and what happens when the OS switches from PID 101 to PID 102?**

The `pc` holds the address of the next instruction to be executed by the process. The `cpu_registers` holds the value of the registers at the time of execution of the process. These enable the OS to suspend the process and resume it later from where it was suspended without causing any change.

When the OS swaps from PID 101 to PID 102:

1. The current state of 101 (the `pc` and `cpu_registers`) is saved into the 101 entry of the process table.
2. The state of 101 is set to `R` (or to `W` if the process was suspended due to I/O).
3. The saved `pc` (0x5000) and `cpu_registers` of 102 are loaded into the CPU registers.
4. The state of 102 is set to `X`, and the CPU continues executing 102 from 0x5000.

**3. Process state transitions: what happens if PID 101 asks for an I/O operation?**

When 101 makes a request to read a file from the disk, a system call is made and the operating system initiates the disk request. Disk operations are slow, and 101 cannot do anything productive while the data is being fetched. Hence the state of the 101 process changes from `X` to `W`, and the context is saved. The purpose behind this is to save CPU cycles since a waiting process does not require the CPU.

Then the scheduler tries to find out whether any of the processes have a state `R`. In the above table, only PID 102 is in state `R`, while PID 103 is in state `W`, and hence PID 102 would be the choice. At a later point, once the disk is done with its operation, an interrupt is generated and 101 changes from `W` to `R`.

**4. Process table architecture: why is a fixed static array not enough in a real OS?**

A static array such as process_table[3] has a fixed size which is determined at compile-time. The actual operating system generates and destroys processes constantly (e.g. via fork and exit), so the number of active processes changes constantly. An array can either be too small, preventing the operating system from generating new processes, or be too big, wasting huge amounts of memory. Removing a process from the middle of the array also leaves gaps.

In contrast, the Linux kernel implements dynamic data structures. Each process gets a task_struct which is allocated dynamically as the process is created and de-allocated as the process ends. These are linked via a circular doubly-linked list, making addition and removal operations fast. Additionally, Linux utilizes additional data structures (such as the PID hash table and the IDR tree) in order to access the process by its PID efficiently.

---

## Conclusion

Lab 1 taught me how to declare a struct, instantiate it, use the dot operator to access fields, and why a struct may be larger than the aggregate of all its elements due to padding. Lab 2 applied this concept in constructing a simple process table, wherein each struct represented a PCB. This gave me insights into the data structures kept by the OS about processes and their applications in context switching.
</div>