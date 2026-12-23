# Deadlocks

> Sources: CodeQuoi (Mia Combeau), 2022-11-02
> Raw: [2022-11-02-threads-mutexes-concurrent-programming-in-c.md](../../raw/concurrency/2022-11-02-threads-mutexes-concurrent-programming-in-c.md)
> Updated: 2026-12-23

## Overview

A deadlock is a situation in which each thread waits for a resource held by another thread. The program stays pending forever and must be killed. Mutexes make this a common hazard of concurrent code.

## How it happens

- Thread T1 acquired mutex M1 and waits for M2, while thread T2 acquired M2 and waits for M1.
- A thread can also deadlock by waiting for a mutex it already owns.

## Example

Two threads both need `lock_1` and `lock_2` before incrementing a counter, but they request them in opposite orders: the first thread locks `lock_1` then `lock_2`, the second locks `lock_2` then `lock_1`.

Most of the time the head start of one thread avoids trouble. But when both lock their first mutex at the same time, each then waits for the mutex held by the other, and the program blocks.

## Dealing with deadlocks

The source lists several approaches:

- **Ignore them**, but only if you can prove they will never happen (for example when resource requests are very far apart in time).
- **Correct them when they happen**, for instance by killing a thread or redistributing resources.
- **Prevent and correct them** before they happen.
- **Avoid them by imposing a strict order for resource acquisition**: both threads ask for `lock_1` first, which fixes the example above.
- **Avoid them by forcing a thread to release a resource** before asking for new ones, or before renewing its request.

There is no "best" solution for all cases: the right method depends on the situation.

## Detection

The same tools used against data races help spot deadlocks and lock order violations:

- `-fsanitize=thread -g` at compilation.
- `valgrind --tool=helgrind ./philo <args>`
- `valgrind --tool=drd ./philo <args>`

Do not combine the sanitizer with valgrind, and remember to test repeatedly: such bugs often appear only after several runs.

## See Also

- [Data Races](data-races.md)
- [Mutex Lock (Linux Thread Synchronization)](mutex-lock.md)
- [Multithreading in C](multithreading-in-c.md)
