# Lab Extension: Thread Synchronization and Shared Memory Hazards

---
<div align="justify">

## Part 1: Race Conditions

### Bank Account
**Objective:** Show what happens when two threads update one balance without a lock.

**Method:** The balance starts at 1000. One thread adds 10 and the other subtracts 10. These both thread iterate 100,000 times.

**Source code**

<div align=center>
<img src="./screen_shot/race_bnk.png" alt="racebank" >
<p>Figure 1:- Source code of race_bank<p>
</div>

**Explaination**
This program demonstrates multithreading and race conditions using a bank account example in C.

The program starts with a global bank balance of 1000. It creates two threads: one thread works as a depositor, and the other works as a withdrawer.

The depositor thread runs a loop 100,000 times. In each iteration, it reads the current bank balance, waits for a short time after every 1,000 iterations, and then adds 10 to the balance. Similarly, the withdrawer thread also runs 100,000 times. It reads the current bank balance, waits for a short time after every 1,000 iterations, and then subtracts 10 from the balance.

These both threads access and modify the same gloabl variable with bank_balance at the same time. Since there is not a mutex or other synchoronization mechanism to protect the shared variable so there will be occurs race condition. This means one thread may change the balance value while other use the old value.

In the main() function, two threads are created using pthread_create(). tcauses the main program to wait untill both threads have completed their work.. Finally, the program prints the final bank balance. 

**Output:**

<div align=center>
<img src="./screen_shot/race_bank_out.png" alt="racebank" >
<p>Figure 2:- Output of Race_bank<p>
</div>


### Question 2: Shared Log Buffer
**Objective:** Show data corruption in a shared array.

**Method:** Three threads each write their ID 5 times, so we expect 15 characters. Each thread reads `log_index`, writes to that position, then increases the index. A short `usleep` between the steps makes the race easy to see.

**Source code**

<div align=center>
<img src="./screen_shot/race_log.png" alt="racebank" >
<p>Figure 3:- Source code of race_log<p>
</div>

**Explanation:** This program demonstrates how multiple threads work together and how a race condition can occur. First, it includes the required header files for using threads and other functions. It creates a shared character array called `log_buffer` to store the thread IDs and an integer variable called `log_index` to keep track of the current position.

A function called `writer()` is created to perform the writing task. Each thread receives its own ID as an argument. Inside the function, a loop runs five times. In every loop, the thread reads the current value of `log_index` and stores it in a variable called `current`. Then, it waits for a short time using `usleep(100)`. After that, it writes its ID into the log buffer and increases the index by one.

In the `main()` function, three threads are created with the IDs 1, 2, and 3. The `pthread_create()` function starts all three threads and allows them to execute at the same time. After that, `pthread_join()` waits for all three threads to finish their work.

Finally, the program prints the final value of `log_index` and the contents of the log buffer. The expected index value is 15 because each of the three threads runs the loop five times.

However, because all three threads access and update the same shared variables without proper synchronization, a race condition can happen. This means two or more threads may read or change the same data at the same time, which can produce unexpected results.

**Output:**


<div align=center>
<img src="./screen_shot/race_bank_out.png" alt="racebank" >
<p>Figure 3:- Output of race_log<p>
</div>


---

## Part 2: Synchronization

### Scenario 1: Mutex
**Aim:** Fix the bank account problem.

**Method:** I lock the mutex before changing the balance and unlock it after. The code that is protected is called the **critical section**.

**Output** (run it several times):

![Scenario 1 output](screenshots/s1.png)

**Explanation:** This program demonstrates how multiple threads work together to perform deposit and withdrawal operations in a bank account. First, it includes the required header files for using standard input and output and thread operations.

A global variable called `bank_balance` is created with an initial balance of 1000. A mutex variable called `account_lock` is also created to protect the shared bank balance from being changed by multiple threads at the same time.

There are two functions in this program. The first function is called `depositor()`. It runs a loop 100,000 times and adds 10 to the bank balance in each iteration. Before changing the balance, it uses `pthread_mutex_lock()` to lock the account. After adding the money, it uses `pthread_mutex_unlock()` to release the lock.

The second function is called `withdrawer()`. It also runs a loop 100,000 times and subtracts 10 from the bank balance in each iteration. It uses the same mutex lock before changing the balance and unlocks it after completing the operation.

In the `main()` function, two threads are created. The first thread performs the deposit operation, and the second thread performs the withdrawal operation. The `pthread_mutex_init()` function initializes the mutex lock. The `pthread_create()` function starts both threads, and `pthread_join()` waits for both threads to finish their work.

After both threads complete their tasks, the program displays the final bank balance. Finally, `pthread_mutex_destroy()` is used to destroy the mutex lock because it is no longer needed.

The mutex lock helps prevent race conditions by allowing only one thread at a time to access and modify the shared bank balance. Since both threads perform the same number of deposit and withdrawal operations with the same amount, the expected final balance is 1000.
### Scenario 2: Semaphore
**Aim:** Allow only 3 database connections at the same time.

**Method:** The semaphore starts at 3. `sem_wait` takes one connection and `sem_post` returns it. Five threads try to connect, and `sleep(2)` represents database work.

**Output:**

![Scenario 2 output](screenshots/s2.png)

**Explanation:** Three threads connect at once. The other two wait until a connection is released. The program takes about 4 seconds. The order of thread numbers can change between runs.

---

## Discussion Questions

### 1. What if Thread A locks the mutex and crashes before unlocking?
It depends on the type of crash. A serious error such as a segmentation fault normally ends the whole process, so all threads stop. But if only Thread A ends (for example with `pthread_exit`) or gets stuck while holding the lock, the mutex stays locked. Thread B then waits forever in `pthread_mutex_lock`.

This is similar to a deadlock because a thread waits for a lock that will never be released. A classic deadlock is when two or more threads each hold something and wait for each other in a circle. To reduce the risk, always unlock on every path of the code. POSIX also has **robust mutexes**, which tell the next thread that the owner has died.

### 2. Does a mutex increase or decrease parallelism?
It **decreases** parallelism. Only one thread can be inside the critical section, so other threads that need it must wait, even if there are free CPU cores. This can lower CPU utilization, and locking and unlocking also adds extra work. The threads can still run in parallel outside the critical section. So critical sections should be as short as possible. We accept this cost to get a correct result.

### 3. Difference between a mutex and a semaphore
| Mutex | Semaphore |
|---|---|
| Locked or unlocked | Keeps a count |
| One thread at a time | Up to N threads at a time |
| Has an owner: only the locking thread should unlock it | No owner: any thread can call `sem_post` |
| Used to protect shared data | Used to limit resources or send signals |

If Scenario 2 used a mutex, only **one** thread could use the database at a time. The five threads would run one after another, taking about 10 seconds instead of about 4.

---

## Conclusion
Without synchronization, shared data can give wrong and unpredictable results. A mutex protects a critical section by allowing one thread at a time. A semaphore allows a fixed number of threads at a time. Both make programs safer, but waiting reduces speed, so they should be used carefully.

</div>