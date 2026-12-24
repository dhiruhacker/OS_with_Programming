# Process Creation and Synchronization Using fork() and wait()

**Course:** Operating Systems
**Lab:** Function, Process Creation, Execution and Synchronization
**Tools:** C (GCC), VS Code, Linux terminal

---

## 1. Introduction

<div align="justify">

Every program that runs on a computer is called a **process**. In this lab I made one program create three more processes at the same time, and each of these three did a small math job. The first process is called the **parent**, and the new ones are called **children**. I also made the parent wait until all the children were finished before it printed its last message. This shows how the operating system creates and controls several processes together.

</div>

---

## 2. Simple Words Used in This Lab

| Word | What it means in simple language |
|------|----------------------------------|
| Process | A program that is running right now |
| Parent | The first process, the one that creates others |
| Child | A new process created by the parent |
| `fork()` | A command that makes an exact copy of the running process |
| `wait()` | A command that makes the parent stop and wait until one child has finished |
| Scheduler | The part of the operating system that decides which process gets to use the CPU and for how long |

---

## 3. Source Code


<div align="center">
<img src="screen_shot/process_create.png" width="700">
<p>Figure 1: Source code of process_approach.c</p>
</div>

---

## What the Code Does

### 4.2 The Main Function, Step by Step

<div align="justify">

**Step 1. The parent starts.** The program begins in `main`. It prints a first message saying that the parent is about to create the children.

**Step 2. The first fork.** The line `pid1 = fork();` makes an exact copy of the running program. Now there are two processes, and both continue from the same line. The system gives each of them a different answer in `pid1`. The new copy (the child) gets the number **0**, and the original (the parent) gets a number bigger than 0, which is the child's ID. Because of this difference, the code can tell who is who.

**Step 3. The child does its job and leaves.** The line `if (pid1 == 0)` is true only for the child. So the child calls `calculate_sum(10, 5, 1)`, prints its answer, and then `return 0;` ends the child process. This `return` is very important. Without it, the child would keep going down the code and create more copies by itself.

**Step 4. The parent continues.** For the parent, `pid1` is not 0, so it skips the `if` block and moves on to the second fork. The same thing happens again, with the numbers 50 and 25, and then a third time with 100 and 200. In the end, the parent has created exactly three children.

**Step 5. The parent waits.** The parent calls `wait(NULL)` three times. Each call makes the parent stop and sleep until one child has finished. After three calls, all three children are done. Only then does the parent print the last message, "All children finished their work. Exiting."

</div>

### 4.3 The Flow of the Program

<div align="justify">

The picture below (Figure 1 from the lab sheet) shows the same story as a flow chart. The parent splits again and again, each child ends with `return 0`, and the parent joins at the end.

</div>

<div align="center">
<img src="screen_shot/process_flow.png" width="600">
<p>Figure 2: Process pipeline and synchronization model</p>
</div>

---

## 5. Compile and Run

```bash
gcc process_approach.c -o test
./test
```
<div align="center">
<img src="screen_shot/proc_out.png" width="700">
<p>Figure 3: Compiling and running the program</p>
</div>

### 5.1 Output

```
[Parent Process] Forking children to perform parallel calculations...

[Child Process 1] Math: 10 + 5 = 15
[Child Process 2] Math: 50 + 25 = 75
[Child Process 3] Math: 100 + 200 = 300

[Parent Process] All children finished their work. Exiting.
```

---

## 7. Conclusion

<div align="justify">

In this lab I used `fork()` to create three child processes, and I used `return 0` inside each child so that it ends after its own job. I used `wait()` three times so that the parent waits for all of them. I learned that the children run on their own, and that the operating system decides who goes first. So the order of their messages can change, but the parent's last message always comes after all the children are done.

</div>

---

## Where to Add Things (delete this section before submitting)

```
.
├── README.md
├── process_approach.c
└── screen_shot/

```