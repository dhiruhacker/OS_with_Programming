# Classification of C Functions by Arguments and Return Values

**Course:** Operating Systems
**Lab:** C Functions, Four Types
**Tools:** C (GCC), VS Code, Linux terminal

---

## 1. Introduction

<div align="justify">

A function in C is a small block of code that does one job. Every function can be described by asking two simple questions. First, does the function take any input from the caller? Second, does the function give anything back to the caller? Since each question has a yes or no answer, we get four kinds of functions. In this lab I wrote one small program for each kind, compiled it with GCC, ran it, and checked the output. The goal is to understand how data goes into a function and how it comes out.

</div>


## Type 1: Without Arguments and Without Return Value
<div align="center">
<img src="screen_shot/task1_C_.png" width="700">
<p>Figure 1: Source code of without argument and return value</p>
</div>

###  What the Code Does

<div align="justify">

The function `print_something` has `void` in front of its name, which means it sends nothing back. It also has `void` inside the brackets, which means it receives nothing. So the function just does its work and finishes. Its work here is to print one message on the screen. The `main` function calls `print_something()` once, and after the function ends, the program continues to the next line, which is `return 0;`. This kind of function is useful for jobs that only need to perform an action, such as printing a menu or a heading.

</div>

### Compile and Run

<div align="center">
<img src="screen_shot/t1_out.png" width="700">
<p>Figure 2: Compiling and running Type 1</p>
</div>


---

## Type 2: Without Arguments but With Return Value

<div align="center">
<img src="screen_shot/task2_C_.png" width="700">
<p>Figure 3: Source code of without argument but with return value</p>
</div>

### What the Code Does

<div align="justify">

The function `get_fixed_number` has `int` in front of its name, so it must send back one whole number. It has `void` inside the brackets, so the caller gives it nothing. Inside the function, the `return 42;` line sends the number 42 back and ends the function at the same moment. In `main`, the returned number is caught and saved in the variable `n`. After that, `printf` shows the value of `n`. This kind of function is useful when a value must be made or fetched without any input, such as reading a fixed setting or getting the current time.

</div>

### Compile and Run


<div align="center">
<img src="screen_shot/t2_out.png" width="700">
<p>Figure 4: Compiling and running Type 2</p>
</div>

---

## Type 3: With Arguments and No Return Value
<div align="center">
<img src="screen_shot/task3_C_.png" width="700">
<p>Figure 5: Source code of with argument and No return value</p>
</div>

### What the Code Does

<div align="justify">

The function `print_sum` takes two whole numbers, named `a` and `b`, as input. It has `void` as the return type, so it does not send anything back. When `main` calls `print_sum(5, 3)`, the value 5 goes into `a` and the value 3 goes into `b`. The function adds them and prints the answer directly on the screen. Because the printing is done inside the function, `main` does not receive the answer. This is called a side effect, which means the function does something visible, such as printing, instead of giving a value back.

</div>

### Compile and Run


<div align="center">
<img src="screen_shot/t3_out.png" width="700">
<p>Figure 6: Compiling and running Type 3</p>
</div>


---

## Type 4: With Arguments and With Return Value

<div align="center">
<img src="screen_shot/task4_C_.png" width="700">
<p>Figure 7: Source code of with argument and return value</p>
</div>

### What the Code Does

<div align="justify">

This is the most common type of function. The function `add` takes two numbers as input and sends back one number as output. In `main`, the call `add(5, 3)` passes 5 and 3 into the function. The function adds them and returns 8, and this 8 is stored in the variable `result`. Then `printf` shows it. The big difference from Type 3 is that here the calling code gets the answer back, so it can keep using it, for example to do more math or to store it in a file. That makes this type the most reusable.

</div>

### Compile and Run


<div align="center">
<img src="screen_shot/t4_out.png" width="700">
<p>Figure 8: Compiling and running Type 4</p>
</div>

### Output

```
Result: 8
```
---

### Why the Four Types Are All Valid

<div align="justify">

None of the four types is wrong. The right choice depends on the job. If the function only needs to do an action, Type 1 is enough. If it only needs to produce a value, Type 2 fits. If it needs input and only shows a result, Type 3 works. If it needs input and the caller needs the result, Type 4 is the best. In general, Type 4 functions are the easiest to reuse and to test, because they depend only on their input and give back a clear output.

</div>

### Common Mistakes to Avoid

- **Ignoring a returned value by mistake.** If a function returns a value that the caller needs, but the caller never uses it, the result is lost.
- **Missing or extra parameters.** Calling `add(5)` when the function needs two numbers is an error, and it is only caught when the parameter list is written clearly.
- **Wrong return type.** If a function should return a value but is declared `void`, the caller cannot receive anything.
- **Forgetting the return statement.** A function with a return type like `int` must return a value on every path, otherwise the result is undefined.

---

## 8. Conclusion

<div align="justify">

In this lab I wrote and ran four small programs that show the four ways a C function can work with input and output. I saw that `void` in the return type means nothing comes back, and `void` in the brackets means nothing goes in. I also learned that arguments are copied into the function, that the `return` keyword ends the function and sends a value back, and that each call uses a stack frame with registers carrying the values. Knowing these four types helps me to design clear functions for each job and to write code that is easy to reuse.

</div>

---


**Folder layout**

```
.
├── README.md
├── type1_no_args_no_return.c
├── type2_no_args_with_return.c
├── type3_with_args_no_return.c
├── type4_with_args_with_return.c
└── screen_shot/

```

