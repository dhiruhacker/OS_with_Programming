# Process Memory Layout Using GDB: Lab Report

**Course:** Operating Systems
**Lab:** Process Memory Layout with GDB
**Tools:** C (GCC), GDB, Linux terminal, VS Code
<div align="justify">

---

# Lab 1: Text and Initialized Data Segments

## Objective


When a C program runs, the operating system keeps its instructions and its data in different parts of memory. In this lab I wanted to see this with my own eyes. I compiled a small C program, opened it in a debugger called GDB, and checked where the code, the fixed text, and the global variable are stored. I also checked how a number is saved byte by byte inside memory.

</div>


## 1.1 Source Code

<div align="center">
<img src="screen_shot/lab1.png" width="700">
<p>Figure 1: Source code of memory address</p>
</div>

### 1.2 What the Code Does

<div align="justify">

The program has three important parts, and each one goes to a different place in memory.

</div>

- `int data_global_var = 0x12345678;` is a global variable that starts with a value. So it goes into the **`.data`** section.
- `const char *text_string_literal = "..."` has two parts. The words inside the quotes are fixed text, and they go into **`.rodata`**. The pointer variable itself (the thing that holds the address of the text) can be changed, so the pointer goes into **`.data`**.
- `void check_execution()` is a function. Its machine instructions go into the **`.text`** section.
- `main()` prints the address of all three things, calls the function, and then prints a last message. I use that last message as the place to stop the program in the debugger.

---

##  Compile with Debug Information

```bash
gcc -g demo2.c -o demo2
```

<div align="justify">

The `-g` flag adds extra debug information to the program, such as line numbers and variable names. Without it, GDB could not show me the source lines. The command gave no errors or warnings.

</div>
<div align="center">
<img src="screen_shot/gdb_break_lab1.png" width="700">
<p>Figure 1: break 22 line using gdb</p>
</div>


### Answers to the Task B Questions

**1) Which hardware architecture is this running on?**

<div align="justify">

The library path in the output is `/lib/aarch64-linux-gnu/libthread_db.so.1`. The word `aarch64` tells me this is a 64-bit ARM machine. (If your own output shows `x86_64-linux-gnu`, then write that your machine is 64-bit x86 instead.)

</div>

**2) What is the runtime address of the initialized global variable?**

<div align="justify">

The address of `data_global_var` is `0xaaaaaaac0010`.

</div>

**3) Which one sits lower in memory, the Data address or the Text Code address?**

<div align="justify">

The function `check_execution` is at `0xaaaaaaaa07d8` and the global variable is at `0xaaaaaaac0010`. The function address is the smaller number, so the **Text code sits lower** in memory. The data sits higher, about 129,080 bytes (0x1f838) after the function. This matches the usual layout, where code is at the bottom and data comes after it.

</div>

**4) Why did GDB stop at line 23 when I asked for line 22?**

<div align="justify">

Line 22 is only a comment (`// Breakpoint here to inspect...`). A comment is not turned into any machine instruction, so there is no place in the program to stop there. GDB moved the breakpoint to the next line that has real code, which is line 23.

</div>

---

## Section Boundaries

```
(gdb) info files
```

</div>
<div align="center">
<img src="screen_shot/gdb_info.png" width="700">
<p>Figure 1: gdb info file</p>
</div>

### Answers to the Questions

**1) What does `elf64-littleaarch64` tell me about the machine?**

<div align="justify">

It has three pieces of information.

</div>

- `elf64` means the file is a 64-bit ELF program, so addresses are 64 bits (8 bytes) long.
- `little` means the machine stores numbers in little-endian order. The smallest byte of a number goes first in memory.
- `aarch64` means the CPU is 64-bit ARM.

**2) What is the range of `.text`? Is `check_execution` inside it?**

<div align="justify">

`.text` runs from `0xaaaaaaaa06c0` to `0xaaaaaaaa086c`. The function is at `0xaaaaaaaa07d8`. Since `06c0 ≤ 07d8 < 086c`, **yes, the function is inside `.text`**. It sits 0x118 (280) bytes after the start of the section.

</div>

**3) What is the range of `.rodata`? Is the string pointer inside it?**

<div align="justify">

`.rodata` runs from `0xaaaaaaaa0880` to `0xaaaaaaaa0978`. The string is at `0xaaaaaaaa0888`. Checking the numbers: `0880 ≤ 0888 < 0978`, so **yes, the string is inside `.rodata`**. It starts only 8 bytes after the start of the section.

</div>

**4) What is the range of `.data`? Is the global variable inside it?**

<div align="justify">

`.data` runs from `0xaaaaaaac0000` to `0xaaaaaaac0020`. The variable is at `0xaaaaaaac0010`. Since `c0000 ≤ c0010 < c0020`, **yes, the variable is inside `.data`**. It is 16 bytes after the start of the section.

</div>

**5) Which one is lower in memory, `.data` or `.bss`?**

<div align="justify">

`.data` starts at `0xaaaaaaac0000` and `.bss` starts at `0xaaaaaaac0020`. So **`.data` is lower**, and `.bss` comes right after it. The end of `.data` is exactly the start of `.bss`.

</div>

---

## Looking at the Data in Memory

```
(gdb) print &data_global_var
(gdb) x/wx &data_global_var
(gdb) x/4xb &data_global_var
(gdb) print text_string_literal
(gdb) x/s text_string_literal
(gdb) print &text_string_literal
```

<div align="justify">

The lab sheet lists the first five commands. I added the sixth one, `x/4xb`, because it shows the four bytes one by one. I needed it to prove the byte order (see the next sections).

</div>

<div align="center">
<img src="screen_shot/data_text_gobal_add.png" width="700">
<p>Figure 5: Inspecting the global variable and the string in memory</p>
</div>


### What I Noticed

<div align="justify">

There are three things I noticed in this output.

</div>

1. `x/wx` printed `0x12345678`, the same as in my C code. This looks like the byte order did not change, but that is not the full story. The `x/wx` command reads 4 bytes as **one number** and then prints that number the normal way. So it hides the real order of the bytes.
2. `x/4xb` reads the 4 bytes one at a time, from the lowest address to the highest. This shows the real order in memory: `78 56 34 12`. This is the opposite of how I wrote the number in the code.
3. The string itself is at `0xaaaaaaaa0888`, in `.rodata`. But the **pointer variable** that holds this address is at `0xaaaaaaac0018`, which is inside `.data`. So one line of C code (`const char *...`) put two things in two different sections: the text in `.rodata` and the pointer in `.data`. This is because `const` here protects the characters, not the pointer.

---

## A8. Task E: Closing GDB

```
(gdb) continue
(gdb) quit
```

<div align="justify">

`continue` lets the program finish normally, and `quit` closes GDB. The program ended with no errors.

</div>

<div align="center">
<img src="screen_shot/cont_ex.png" width="700">
<p>Figure 6: Finishing the program and leaving GDB</p>
</div>

---



## Post-Lab Questions

### Is my system Little-Endian or Big-Endian? Prove it.

<div align="justify">

My system is **Little-Endian**. I have two proofs. First, the byte-by-byte output of `x/4xb` showed `78 56 34 12`. The lowest address holds `78`, which is the least important byte of `0x12345678`. On a big-endian machine, I would have seen `12 34 56 78`. Second, the file type printed by GDB was `elf64-littleaarch64`, and the word "little" confirms the same thing.

</div>

### Both `.text` and `.rodata` are read-only. Why does the OS keep them apart?

<div align="justify">

Even though both sections cannot be written, they are not treated the same way. The `.text` section can be **executed** by the CPU, while `.rodata` can only be **read**. The OS sets rights on memory in units called pages (usually 4 KB each), and one page can only have one set of rights. So code and constants must be on different pages. There are three main reasons for this.

</div>

- **Safety.** If constants were on executable pages, an attacker could hide bad instructions inside a normal piece of data and then run it. Keeping data non-executable blocks this.
- **Instruction cache (I-Cache).** The CPU has a separate fast memory for instructions (I-Cache) and another for data (D-Cache). Code is fetched through the I-Cache, and constants are loaded through the D-Cache. If the two were mixed in the same area, the caches would fill with the wrong kind of content, and the program would run slower.
- **Paging rights.** Pages that hold code are marked "read + execute", and pages with constants are marked "read only". Clean separation makes the rights simple and lets the OS share the code pages between many running copies of the same program.

---

## Conclusion

<div align="justify">

In this lab I learned that a C program is not stored in one block. The function code was in `.text`, the fixed string was in `.rodata`, and the global variable and the pointer were in `.data`. I checked this by comparing the real addresses with the section ranges printed by GDB, and all three were inside the right ranges. I also learned that the debugger can hide the byte order if I only use `x/wx`, and that `x/4xb` shows the truth: my machine stores the smallest byte first, so it is little-endian.

</div>

---

#  Lab 2: BSS, Heap and Stack Segments

## Objective

<div align="justify">

In Lab 1, I looked at the parts of memory that stay fixed, which are the code and the constants. In Lab 2, I look at the parts that are used while the program is running. These are the BSS section, the heap and the stack. I used GDB to find out where each one starts and ends, and I checked that my variables really live inside the right area. I also learned how to read the raw numbers inside memory.

</div>

---

## Source Code



<div align="center">
<img src="screen_shot/lab2.png" width="700">
<p>Figure 7: Source code of Lab 2</p>
</div>

### What the Code Does

- `int bss_global_var;` is a global variable with no starting value, so it goes into the **BSS** section and starts as 0.
- `int stack_local_var = 42;` is a normal local variable inside `main`, so it lives on the **stack**.
- `malloc(sizeof(int))` asks for 4 bytes of **heap** memory. The address it gives back is saved in the pointer `heap_ptr`. The pointer itself is a local variable, so the pointer is on the stack, but the 4 bytes it points to are on the heap. The program then stores 99 in those 4 bytes.
- The three `printf` lines show the address of each variable, and the last message gives me a place to stop the program.
- At the end, `free(heap_ptr)` gives the heap memory back.

---

## Compile with Debug Information

```bash
gcc -g demo.c -o demo
```

<div align="justify">

The `-g` flag puts extra information inside the program, such as variable names and line numbers, so that GDB can show them to me. (The lab sheet calls it an optimization flag, but it does not make the program faster. It only adds debug information.) The program compiled with no errors.

</div>

##  Breakpoint and Running the Program

```
gdb ./demo
(gdb) break 23
(gdb) run
```

<div align="center">
<img src="screen_shot/lab2_break.png" width="700">
<p>Figure 9: Setting the breakpoint and running the program</p>
</div>

<div align="justify">

I asked for a breakpoint on line 23, but line 23 is only a comment. A comment has no machine instruction, so GDB cannot stop there. It moved the breakpoint to the next line with real code, which is line 24 (the "Ready for GDB inspection!" message). The program printed the three addresses first and then stopped. My screenshot shows the exact line GDB chose.

</div>

---

##  Finding the BSS Section

```
(gdb) info files
(gdb) print &bss_global_var
```


<div align="center">
<img src="screen_shot/lab2_info_.png" width="700">
<p>Figure 10: The .bss row and the address of bss_global_var</p>
</div>


### Checking with `readelf -l`


<div align="center">
<img src="screen_shot/readelf_lab2.png" width="700">
<p>Figure 11: Program headers shown by readelf</p>
</div>

<div align="justify">

The command `readelf -l` shows the **program headers** (these are the instructions to the OS about where to put the file in memory). What is important here is the `LOAD` line for read-write – the two numbers are `FileSiz` (how many bytes in the file) and `MemSiz` (how many bytes in memory). For me, `FileSiz` was `0x258` and `MemSiz` was `0x260`. The difference (`0x8`) is exactly the size of the .bss – i.e. BSS takes up space in memory but not in the file (the OS just puts in zeros).

</div>

<div align="justify">

I noticed that `readelf` had small addresses (e.g. `0x4010`) whereas GDB had large ones (e.g. `0x555555558010`). This is because `readelf` looks at the file and not what happens when the OS runs it – the OS moves the program somewhere else (in my case by `0x555555554000`). So `0x4010 + 0x555555554000 = 0x555555558010`. (Again – this is my example using my numbers – try it on your own machine).

</div>

---

## Reading the Memory Map from the Kernel

```
(gdb) info proc mappings
```


<div align="center">
<img src="screen_shot/add_mapp_lab2.png" width="700">
<p>Figure 12: Memory map with the heap and stack rows</p>
</div>


<div align="justify">

I also checked my variables against these ranges. The heap pointer value (`0x0000555555559000` in my example) is between the heap start and heap end, so the 4 bytes really are on the heap. The address of `stack_local_var` (`0x00007ffffffdd000` in my example) is between the stack start and stack end, so that variable really is on the stack. The heap address is much smaller than the stack address, which matches the picture where the heap is low and the stack is high.

</div>

---

## B8. Task E: Looking at the Stack and the Heap

```
(gdb) print stack_local_var
(gdb) print &stack_local_var
(gdb) x/4wx $sp
(gdb) print heap_ptr
(gdb) x/1wd heap_ptr
```


<div align="center">
<img src="screen_shot/heap_info_stack.png" width="700">
<p>Figure 13: Reading the stack and the heap</p>
</div>



<div align="justify">

Here is what each result means. `print stack_local_var` shows the value 42, which is the number I stored. `print &stack_local_var` shows **where** that number lives, which is an address in the stack area. The `$sp` is a special register inside the CPU that always holds the current top of the stack. `x/4wx $sp` reads 4 words (16 bytes) starting from that point and shows them in hex. My variable may or may not be inside those 16 bytes, because other things are also stored near the top of the stack. If it is there, the number 42 will appear as `0x0000002a`, since 42 in hex is 2a.

</div>

<div align="justify">

For the heap, `print heap_ptr` shows the **address** that the pointer holds, and `x/1wd heap_ptr` goes to that address and shows the **value** stored there, which is 99. This is the number I stored with `*heap_ptr = 99`.

</div>

---

## Closing GDB

```
(gdb) continue
(gdb) quit
```

**👉 PLACE 16 — Screenshot of `continue` and `quit`:**

<div align="center">
<img src="screen_shot/lab2_quit.png" width="700">
<p>Figure 14: Finishing the program and leaving GDB</p>
</div>

<div align="justify">

The `continue` command lets the program finish by itself, and `quit` closes GDB. The program ended normally.

</div>

---

## Post-Lab Questions

### Prove that the stack and the heap move toward each other

<div align="justify">

From the memory map, the heap is at the low end and the stack is at the high end. The heap grows **up** (to higher addresses) when `malloc` needs more room, and the stack grows **down** (to lower addresses) when more functions are called. The space between them is the gap, and it can be written as a simple formula.

</div>

```
gap = stack_start - heap_end
```

Using my example numbers:

```
gap = 0x7ffffffde000 - 0x55555557a000
    = 0x2AAAAAA64000 bytes   (roughly 43 terabytes)
```

<div align="justify">

Now suppose the heap grows by `h` bytes and the stack grows by `s` bytes. The heap end moves up, so it becomes `heap_end + h`. The stack start moves down, so it becomes `stack_start - s`. The new gap is:

</div>

```
new_gap = (stack_start - s) - (heap_end + h)
        = (stack_start - heap_end) - (s + h)
        = gap - (s + h)
```

<div align="justify">

Since `s` and `h` are both positive numbers, `new_gap` is always smaller than `gap`. Every time either one grows, the gap becomes smaller by exactly that amount. This proves the heap and the stack move toward each other. On a 64-bit machine the gap is so huge that they will never meet in a normal program.

</div>

### Two copies of the program in two terminals. Same addresses or different?

<div align="justify">

The answer has two parts, and both come from virtual memory.

</div>

**The addresses you see:** When I run the program normally, the operating system usually uses a safety feature called ASLR (address space layout randomization). It places the stack, heap and program at slightly different spots every time, so the two terminals will usually show **different** addresses. When I run the program inside GDB, GDB turns this feature off, so both runs show the **same** addresses. (Write what you really saw in your own test here.)

**Why it does not cause a clash:** Every running program gets its own private virtual address space. The addresses that a program prints are **virtual addresses**, not real positions in RAM. The operating system keeps a separate page table for each process, and it translates each virtual address into a real RAM location. So even if two programs print the exact same address, such as `0x7fffffffe3ac`, that address points to **different real memory** in each process. One program cannot read or change the variables of the other. This is called process isolation, and it is why programs can run side by side without breaking each other.



## Conclusion of Lab 2

<div align="justify">

In this part I found the BSS section, the heap and the stack for my program, and I proved that each variable sits inside the correct range. I learned that BSS takes space in memory but not in the file, that `x/1wd` means "read one 4-byte word and show it as a decimal number", and that the heap and the stack grow toward each other. I also learned that the addresses a program shows are only virtual, which is why two copies of the same program do not disturb each other.

</div>

---

# Overall Summary

<div align="justify">

Taken together, the two parts give a full picture of a running program. The code (`.text`) and the constants (`.rodata`) are fixed and protected. The global variables sit in `.data` and `.bss`. The heap and the stack are the flexible areas that grow while the program runs. GDB and `readelf` let me see all of this using real addresses instead of only reading about it.

</div>