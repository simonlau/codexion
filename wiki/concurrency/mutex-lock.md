# Mutex Lock (Linux Thread Synchronization)

> Sources: GeeksforGeeks, 2025-08-25
> Raw: [2025-08-25-mutex-lock-linux-thread-synchronization.md](../../raw/concurrency/2025-08-25-mutex-lock-linux-thread-synchronization.md)
> Updated: 2026-12-21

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
- Only the thread that locked the mutex can release it.
- The result: once a thread has locked a piece of code, no other thread can execute that region until it is unlocked by the owner, which synchronizes threads working on shared resources.

## Usage pattern with pthreads

- `pthread_mutex_init(&lock, NULL)` initializes the mutex at the start of the program.
- `pthread_mutex_lock(&lock)` is called before touching the shared resource.
- `pthread_mutex_unlock(&lock)` is called when the critical section ends.
- `pthread_mutex_destroy(&lock)` releases the mutex once all threads are done.

With the mutex in place around the counter and its logging, both jobs' start and finish messages appear:

> Job 1 started
> Job 1 finished
> Job 2 started
> Job 2 finished

## See Also

- [Multithreading in C](multithreading-in-c.md)
- [Codexion](codexion.md)
- [Dongle Arbitration: FIFO and EDF](dongle-arbitration.md)
