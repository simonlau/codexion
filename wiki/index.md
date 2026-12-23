# Knowledge Base Index

## c-library

C library and system functions, their headers, structures and usage.

| Article | Summary | Updated |
|---------|---------|---------|
| [gettimeofday()](c-library/gettimeofday.md) | `sys/time.h` time-of-day function: `timeval` and `timezone` fields, return value, and converting `tv_sec` with `localtime()`. | 2026-12-23 |

## concurrency

Concurrent systems: threads, shared resources, scheduling and synchronization.

| Article | Summary | Updated |
|---------|---------|---------|
| [Codexion](concurrency/codexion.md) | 42 School concurrency project: coders, USB dongles, burnout deadlines and implementation rules. | 2026-12-21 |
| [Dongle Arbitration: FIFO and EDF](concurrency/dongle-arbitration.md) | How dongles arbitrate competing requests under FIFO/EDF, with cooldown and liveness constraints. | 2026-12-21 |
| [Multithreading in C](concurrency/multithreading-in-c.md) | pthreads basics: threads vs processes, the core API, -pthread vs -lpthread, common concurrency issues and synchronization mechanisms. | 2026-12-23 |
| [Mutex Lock (Linux Thread Synchronization)](concurrency/mutex-lock.md) | How a mutex serializes critical sections, with the pthread init/lock/unlock/destroy pattern. | 2026-12-23 |
| [Data Races](concurrency/data-races.md) | Lost updates on shared memory, how to detect them with sanitizers and valgrind, and how to prevent them. | 2026-12-23 |
| [Deadlocks](concurrency/deadlocks.md) | When threads wait on each other's locks forever, and the strategies for avoiding or handling it. | 2026-12-23 |
| [Producer-Consumer Problem in C](concurrency/producer-consumer-problem-in-c.md) | Fixed-size shared buffer, full/empty conditions, sleep-and-notify, and a C/OpenMP critical-section example. | 2026-12-23 |

## data-structures

Classic data structures and their C implementations.

| Article | Summary | Updated |
|---------|---------|---------|
| [Priority Queue in C](data-structures/priority-queue-in-c.md) | Heap-backed priority queue: operations, C implementation, complexity and applications. | 2026-12-21 |
