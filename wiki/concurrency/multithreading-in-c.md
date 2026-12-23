# Multithreading in C

> Sources: GeeksforGeeks, 2026-07-06; Stack Overflow (leeeroy, C. K. Young, Dmitry), 2010-01-24; CodeQuoi (Mia Combeau), 2022-11-02; GeeksforGeeks, 2025-07-11
> Raw: [2026-07-06-multithreading-in-c.md](../../raw/concurrency/2026-07-06-multithreading-in-c.md); [2010-01-24-significance-of-pthread-flag.md](../../raw/concurrency/2010-01-24-significance-of-pthread-flag.md); [2022-11-02-threads-mutexes-concurrent-programming-in-c.md](../../raw/concurrency/2022-11-02-threads-mutexes-concurrent-programming-in-c.md); [2025-07-11-thread-functions-in-c-c.md](../../raw/concurrency/2025-07-11-thread-functions-in-c-c.md)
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

POSIX provides the thread API in `<pthread.h>`; GeeksforGeeks shows compiling with `gcc -pthread file.c` or `gcc -lpthread file.c` (see the linking discussion below for why `-pthread` is the portable choice).

| Function | Purpose |
|----------|---------|
| `pthread_create(thread, attr, routine, arg)` | Creates and starts a thread. `thread` points to a `pthread_t` that receives the new ID, `attr` sets thread properties (`NULL` for defaults), `routine` is the function the thread runs (must return `void*` and take `void*`), and `arg` is a single argument (`NULL` if none; a struct or pointer passes multiple values). |
| `pthread_join(thread, retval)` | Blocks the calling thread until the given thread terminates; `retval` optionally receives the thread's exit status (`NULL` to ignore it). Returns `0` on success, `EDEADLK` when joining itself, and `ESRCH` for an invalid or non-existent thread ID. |
| `pthread_detach(thread)` | Tells the OS it can reclaim the thread's resources as soon as it finishes; a detached thread can no longer be joined. Returns `0` on success, `ESRCH` if no thread has that ID, and `EINVAL` if the thread is already detached. |
| `pthread_exit(value)` | Explicitly terminates the calling thread without affecting other threads; `value` is the pointer returned to a joining thread (`NULL` if none), and nothing after the call executes. |
| `pthread_cancel(thread)` | Requests cancellation of a thread. The thread must be in a cancelable state and check periodically for cancellation to exit safely. |
| `pthread_self()` | Returns the `pthread_t` ID of the calling thread, useful for identifying or storing it. |
| `pthread_equal(t1, t2)` | Compares two thread IDs to check whether they refer to the same thread. |

> **Status: Disputed**
> Within GeeksforGeeks (2025-07-11), the summary table and function description say `pthread_equal()` returns non-zero when two IDs are the same and zero otherwise, while the function's "Return value" bullets state the opposite (`0` for equal, non-zero for different). The worked example prints "The threads are different." for two distinct IDs, matching the table's non-zero-means-equal description.

A few lifecycle consequences follow from the API:

- Without `pthread_join()` (or `pthread_detach()`), the main thread may end before the threads it created, leading to unexpected behaviour.
- `pthread_cancel()` sends a request; actual termination depends on the target's cancelable state and whether it handles cancellation.
- `pthread_exit()` optionally hands a value back to a thread waiting in `pthread_join()`.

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
- **Condition variables** let threads wait for specific conditions. The pthread family includes `pthread_cond_init()` and `pthread_cond_destroy()` for lifecycle, `pthread_cond_wait()` to block until the variable is signaled, `pthread_cond_signal()` to wake one waiting thread, and `pthread_cond_broadcast()` to wake all waiting threads.
- **Barriers** synchronize multiple threads at predefined points.
- **Read-write locks** permit multiple readers and a single writer.

For mutex functions (`pthread_mutex_init`, `lock`, `unlock`, `destroy`), see [Mutex Lock (Linux Thread Synchronization)](mutex-lock.md).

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
