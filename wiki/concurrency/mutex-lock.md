# Mutex Lock (Linux Thread Synchronization)

> Sources: GeeksforGeeks, 2025-08-25; CodeQuoi (Mia Combeau), 2022-11-02
> Raw: [2025-08-25-mutex-lock-linux-thread-synchronization.md](../../raw/concurrency/2025-08-25-mutex-lock-linux-thread-synchronization.md); [2022-11-02-threads-mutexes-concurrent-programming-in-c.md](../../raw/concurrency/2022-11-02-threads-mutexes-concurrent-programming-in-c.md)
> Updated: 2026-12-23

## Overview

A mutex (mutual exclusion) is a synchronization primitive that ensures only one thread accesses a shared resource at a time. Threads must lock the mutex before entering the critical section and unlock it after finishing, which prevents race conditions on shared data.

## The problem: unsynchronized critical sections

The critical section is the part of a program that accesses a shared resource, and only one thread should execute it at a time. Without synchronization, race conditions can produce unpredictable results — for instance, two threads updating the same counter simultaneously may yield incorrect values.

A typical demonstration has two threads incrementing a shared counter and printing job start/finish messages around a busy loop. Because both threads touch the counter at once, the output can show repeated or missing job logs:

> Job 1 started
> Job 2 started
> Job 2 finished
> Job 2 finished

## How a mutex works

- A thread locks a region of code with the mutex and executes it.
- If the scheduler performs a context switch, other threads ready to execute the same region are unblocked, but only one of them can proceed; any thread that finds the region already locked goes back to sleep.
- Context switches may keep happening, but no thread can execute the locked region until the mutex is released.
- By contract, the mutex is released by the thread that locked it (its owner).
- Note, however, that `pthread_mutex_unlock` does not check ownership: it merely sets the mutex to unlocked, so a mutex could be unlocked by a thread that never locked it. Carefully pairing lock and unlock calls is the programmer's job.
- The result: once a thread has locked a piece of code, no other thread can execute that region until it is unlocked by the owner, which synchronizes threads working on shared resources.

## Usage pattern with pthreads

- `pthread_mutex_init(&lock, NULL)` initializes the mutex; the second parameter is for attributes and `NULL` selects the defaults. It only ever returns 0.
- `pthread_mutex_lock(&lock)` acquires the mutex. If another thread already holds it, the caller is suspended until the mutex becomes available.
- `pthread_mutex_unlock(&lock)` releases it. It assumes the caller is the owner but performs no ownership check.
- `pthread_mutex_destroy(&lock)` destroys an unlocked mutex. In the LinuxThreads implementation no resources are attached to mutexes, so it mainly checks that the mutex isn't locked.

With the mutex in place around the counter and its logging, both jobs' start and finish messages appear:

> Job 1 started
> Job 1 finished
> Job 2 started
> Job 2 finished

## Protecting a shared counter

A typical pattern wraps the shared data and its mutex in a single structure:

- The structure holds a `pthread_mutex_t` and the shared value.
- Each thread locks the mutex around every increment and around every read of the value, then unlocks it.
- With two threads each counting TIMES_TO_COUNT (21000) times, the expected total is 2 * TIMES_TO_COUNT. Without protection the total is often too low; with the mutex it is correct on every run, even when the threads' executions overlap.
- Once all threads are joined, the main thread may read the value without the mutex: no other thread exists anymore, so no data race is possible.
- The mutex is destroyed at the end.

## See Also

- [Multithreading in C](multithreading-in-c.md)
- [Data Races](data-races.md)
- [Deadlocks](deadlocks.md)
- [Codexion](codexion.md)
- [Dongle Arbitration: FIFO and EDF](dongle-arbitration.md)
