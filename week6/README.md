# Function Calls and Process Creation Using fork()

**Course:** Operating Systems
**Topic:** Function Calls, Arguments, Return Values and `fork()`
**Tools:** C (GCC), VS Code, Linux terminal (Kali)

---

## Contents

1. [Process creation with a single fork](#1-process-creation-with-a-single-fork)
2. [Function call with no arguments and no return value](#2-function-call-with-no-arguments-and-no-return-value)
3. [Function calls with arguments and return values](#3-function-calls-with-arguments-and-return-values)
4. [Process creation with two forks](#4-process-creation-with-two-forks)
5. [Parent and child memory separation](#5-parent-and-child-memory-separation)
6. [Conclusion](#6-conclusion)

---

## Process Creation with a Single Fork
<div align="center">
<img src="screen_shot/simple_fork.png" width="700">
<p>Figure 1: single fork program</p>
</div>

### Output

<div align="center">
<img src="screen_shot/simpel_fork_out.png" width="700">
<p>Figure 2: Output of the single fork program</p>
</div>


### What the Program Does

<div align="justify">

This program shows how a new process is created using the `fork()` system call in C. At the start, the program is a single process, and it prints its Process ID (PID) using `getpid()`. When `fork()` runs, the operating system creates a new process, called the child, which is a copy of the first one (the parent). Both processes then continue from the line right after `fork()`. Each of them has its own PID, so the second `printf()` runs two times and shows two different PIDs. In my output, `16856` is the parent and `16857` is the child. The first message ("Before fork") prints only once, because it comes before the fork.

</div>

---

## Function Call with No Arguments and No Return Value

<div align="center">
<img src="screen_shot/function_call.png" width="700">
<p>Figure 3: function call program</p>
</div>



### Output

<div align="center">
<img src="screen_shot/function_out.png" width="700">
<p>Figure 4: Output of the function call program</p>
</div>



### What the Program Does

<div align="justify">

This program shows a function that takes no input and gives no output. The function `print_msg()` only prints the message "Hello from the function!". In `main()`, I call this function two times, so the same message appears two times. The function has `void` as its return type, so it does not send any value back, and it has no parameters, so it does not receive any value. It just does its task and finishes. The benefit of a function is that I write the code once and use it as many times as I want.

</div>

---

## Function Calls with Arguments and Return Values

<div align="center">
<img src="screen_shot/arth_metric.png" width="700">
<p>Figure 5: Arithmetic function program</p>
</div>

### Output

<div align="center">
<img src="screen_shot/arth_out.png" width="700">
<p>Figure 6: Output of the arithmetic functions program</p>
</div>


### What the Program Does

<div align="justify">

This program has four functions: `add()`, `sub()`, `mul()` and `div()`. Each one takes two numbers as input, does one calculation, and returns the result to `main()`. Then `main()` shows the results using `printf()`. The program also uses `time()` before and after the multiplication to measure how long it took. The `div()` function checks if the second number is zero before dividing, so the program does not crash from a division by zero. If the second number is zero, it prints an error message and returns 0.

</div>

---

## Process Creation with Two Forks

<div align="center">
<img src="screen_shot/double_fork.png" width="700">
<p>Figure 7: Double fork program</p>
</div>

### Output

<div align="center">
<img src="screen_shot/double_out.png" width="700">
<p>Figure 8: Output of the double fork program</p>
</div>


### What the Program Does

<div align="justify">

The program starts with one process. The first `fork()` creates one child, so now there are two processes. Both of them print the "After first fork" line, which gives **2 lines**. Then both processes run the second `fork()`, and each one creates its own child. Now there are four processes in total, and all four print the "After second fork" line, which gives **4 lines**. In total, I see 2 + 4 = 6 lines of output, and each line has a unique PID. The lines can appear in a different order from one run to the next, because the operating system decides which process runs first.

</div>

### The Pattern

<div align="justify">

The number of processes after `n` fork calls is **2ⁿ**. With two forks, we get 2² = 4 processes.

</div>

| Number of forks | Total processes |
|-----------------|-----------------|
| 1 | 2 |
| 2 | 4 |
| 3 | 8 |
| 4 | 16 |

---

## Parent and Child Memory Separation

<div align="center">
<img src="screen_shot/parent.png" width="700">
<p>Figure 9: Output of the single fork program</p>
</div>

### Output

<div align="center">
<img src="screen_shot/parent_out.png" width="700">
<p>Figure 10: Output of the parent and child program</p>
</div>


### What the Program Does

<div align="justify">

This program shows that a parent and its child do not share memory. First, the variable `shared_var` is set to 100. Then `fork()` creates a child. After `fork()`, the function gives `0` to the child and the child's PID (a number bigger than 0) to the parent, so the `if` can tell them apart. The child changes **its own copy** of the variable to 200 and prints it. The parent calls `wait(NULL)`, which makes it wait until the child has finished, and then it prints its own copy. The parent still shows 100. So a change made by the child did not affect the parent.

</div>



## Conclusion

<div align="justify">

Through these experiments I learned the basics of functions in C: how to call a function, how to pass arguments to it, and how to get a return value back. I also learned how a program can create new processes using `fork()`, and how the parent and child processes then run on their own. Each process gets its own unique PID. Using more than one `fork()` increases the number of processes as 2ⁿ. I also learned about memory separation, where a change made by the child to a variable does not change the parent's variable. These exercises helped me understand how functions and processes work in Linux, and they improved my basic knowledge of C programming and operating system ideas.

</div>

---

## Where to Add Things (delete this section before submitting)

```
.
├── README.md
├── 1_simple_fork.c
├── 2_function_call.c
├── 3_arithmetic_functions.c
├── 4_double_fork.c
├── 5_parent_child.c
└── screen_shot/
```