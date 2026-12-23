# Multithreading in C

> Sources: GeeksforGeeks, 2026-07-06; Stack Overflow (leeeroy, C. K. Young, Dmitry), 2010-01-24; CodeQuoi (Mia Combeau), 2022-11-02
> Raw: [2026-07-06-multithreading-in-c.md](../../raw/concurrency/2026-07-06-multithreading-in-c.md); [2010-01-24-significance-of-pthread-flag.md](../../raw/concurrency/2010-01-24-significance-of-pthread-flag.md); [2022-11-02-threads-mutexes-concurrent-programming-in-c.md](../../raw/concurrency/2022-11-02-threads-mutexes-concurrent-programming-in-c.md)
> Updated: 2026-12-23

## Overview

Multithreading divides a process into several threads that execute concurrently, letting a program do multiple tasks at once inside a single process. Threads are lightweight execution units, and they share the process's resources while still running independently. In C, the POSIX Threads (pthread) library provides the API for creating, managing, synchronizing and terminating them.

## Threads vs processes

A thread is an independent sequence of execution within a process. Unlike separate processes, threads share the same memory space and operating system resources:

- Each thread keeps its own program counter, registers and stack.
- Threads share code, data, files and signals; the heap and open file descriptors are shared too.
- Threads are peers, not a parent-child hierarchy: any thread can wait for or kill any other, and only the "main" thread is special for existing first.
- Creating a thread is faster than creating a process.
- Multiple threads can execute concurrently.

## The pthread API

Using pthreads means including `<pthread.h>`; when required, the program is compiled with `gcc program.c -lpthread` to link the library.

| Function | Purpose |
|----------|---------|
| `pthread_create(thread, attr, routine, arg)` | Creates and starts a thread. `thread` stores the new thread ID, `attr` holds attributes (`NULL` for defaults), `routine` is the function the thread runs, and `arg` is passed to it. |
| `pthread_join(thread, retval)` | Blocks the calling thread until the given thread terminates. |
| `pthread_detach(thread)` | Tells the OS it can reclaim the thread's resources as soon as it finishes; a detached thread can no longer be joined or killed. |
| `pthread_exit(value)` | Explicitly terminates the calling thread; nothing after the call executes. |
| `pthread_cancel(thread)` | Requests cancellation of a thread. Actual termination depends on whether the target is cancellable and handles cancellation. |
| `pthread_self()` | Returns the ID of the calling thread, useful for identifying or storing it. |

## Compiling and linking: -pthread vs -lpthread

- `-pthread` is a compiler-driver option, not only a linker flag. GCC's manual says it "Adds support for multithreading with the pthreads library" and that it "sets flags for both the preprocessor and linker".
- `-lpthread` only links the pthreads library at the linking stage.
- On the accepted answer's machine, `gcc -dumpspecs | grep pthread` reveals specs that compile files with `-D_REENTRANT` and link them with `-lpthread`. Other platforms may differ, so `-pthread` is the portable choice.
- With GNU libc, `_REENTRANT` changes how some libc headers behave; for example, `errno` becomes a call to a function returning a thread-local location.
- Practical takeaway: pass `-pthread` at both compile and link time instead of hand-mixing `-lpthread`.

## Common multithreading issues

- **Race conditions**: multiple threads access shared data simultaneously, producing unpredictable results (for example, two threads updating the same counter variable). See [Data Races](data-races.md).
- **Deadlocks**: threads wait indefinitely for resources held by each other (thread A waits on a resource held by thread B, while B waits on one held by A). See [Deadlocks](deadlocks.md).
- **Starvation**: a thread is continuously denied access to resources (for example, a low-priority thread waiting indefinitely while high-priority threads keep executing).

## Synchronization mechanisms

Thread synchronization ensures safe access to shared resources. Common mechanisms:

- **Mutexes** allow only one thread to access a resource at a time.
- **Semaphores** control access using counters.
- **Condition variables** let threads wait for specific conditions.
- **Barriers** synchronize multiple threads at predefined points.
- **Read-write locks** permit multiple readers and a single writer.

## Trade-offs

Advantages:

- Improves application performance and CPU utilization.
- Gives better responsiveness and a better user experience.
- Shares and uses system resources efficiently.
- Scales better when handling multiple concurrent tasks.

Disadvantages:

- Program design and implementation become more complex.
- Shared resources require careful synchronization.
- Concurrency issues such as race conditions and deadlocks appear.
- Thread creation, scheduling and management add overhead.

## See Also

- [Codexion](codexion.md)
- [Dongle Arbitration: FIFO and EDF](dongle-arbitration.md)
- [Data Races](data-races.md)
- [Deadlocks](deadlocks.md)
