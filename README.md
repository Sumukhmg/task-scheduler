# Lock-Free Work-Stealing Task Scheduler in C

A high-performance multithreaded task scheduler implemented in **C using POSIX threads**.
The runtime supports **work-stealing scheduling, lock-free task queues, CPU affinity, and futures/promises** for asynchronous task results.

The scheduler is capable of executing **millions of tasks per second** while demonstrating core systems programming concepts such as concurrency, atomic operations, and runtime scheduling.

---

# Features

* Thread pool execution model
* Lock-free **Chase–Lev work-stealing deque**
* Dynamic load balancing through work stealing
* CPU affinity for worker threads
* Futures/promises for asynchronous task results
* Parallel task execution
* Benchmarking and performance measurement
* Scalable runtime architecture

---

# Architecture

The scheduler follows a **work-stealing runtime model** commonly used in modern parallel runtimes such as:

* Intel Threading Building Blocks (TBB)
* Java ForkJoinPool
* Cilk runtime

Each worker owns a **local double-ended queue (deque)**.

Worker behavior:

1. Execute tasks from its own deque (fast path)
2. If empty, **steal tasks from other workers**
3. Execute the stolen task

Architecture overview:

```
                 Scheduler
                     |
      -----------------------------------
      |                |                |
   Worker 0         Worker 1         Worker 2
   Local Queue      Local Queue      Local Queue
      |                |                |
      -----------------------------------
                Work Stealing
```

This design minimizes contention and improves scalability.

---

# Project Structure

task-scheduler/
│
├── benchmarks/
│   ├── benchmark.c
│   └── scaling.png
│
├── src/
│   ├── main.c
│   ├── scheduler.c
│   ├── scheduler.h
│   ├── worker.c
│   ├── worker.h
│   ├── work_steal_deque.c
│   ├── work_steal_deque.h
│   ├── future.c
│   ├── future.h
│   ├── task.c
│   └── task.h
│
├── Makefile
└── README.md

---

# Build

Compile the project:

```
make
```

Clean build artifacts:

```
make clean
```

---

# Running the Scheduler Demo

```
./scheduler
```

Example output:

```
Result 0
Result 1
Result 4
Result 9
Result 16
Result 25
Result 36
Result 49
Result 64
Result 81
```

The program schedules tasks that compute squares using asynchronous futures.

---

# Benchmark

Run the benchmark:

```
./benchmark
```

Example output:

```
Scaling Benchmark
1 workers: 12614635.50 tasks/sec
2 workers: 9633725.75 tasks/sec
4 workers: 3217068.48 tasks/sec
8 workers: 1624449.92 tasks/sec
```

This benchmark schedules **1,000,000 tasks** and measures scheduler throughput.

---

# Performance Scaling

| Workers | Throughput      |
| ------- | --------------- |
| 1       | 12.6M tasks/sec |
| 2       | 9.6M tasks/sec  |
| 4       | 3.2M tasks/sec  |
| 8       | 1.6M tasks/sec  |

The scheduler achieves high throughput with lightweight tasks, demonstrating the efficiency of the lock-free scheduling design.

---

# Key Concepts Demonstrated

This project demonstrates several important systems programming concepts:

### Multithreading

Worker threads execute tasks concurrently using POSIX threads.

### Work-Stealing Scheduling

Idle workers steal tasks from other workers' queues to maintain load balance.

### Lock-Free Data Structures

The scheduler uses a **Chase–Lev deque** implemented with atomic operations.

### Memory Ordering

Correct synchronization is achieved through atomic instructions and memory fences.

### CPU Affinity

Workers can be pinned to specific CPU cores to reduce context switching.

### Futures / Promises

Tasks can return results asynchronously using futures.

---

# Technologies Used

* C
* POSIX Threads (pthreads)
* C11 Atomics
* GCC
* Linux scheduling primitives

---

# Example Use Cases

* Parallel task runtimes
* High-performance computing frameworks
* Job schedulers
* Asynchronous task execution engines
* Systems programming research

---

# Future Improvements

Possible extensions:

* Task dependency graphs (DAG scheduling)
* Dynamic worker scaling
* NUMA-aware scheduling
* Lock-free memory pools
---


