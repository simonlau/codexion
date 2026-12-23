# Data Races

> Sources: CodeQuoi (Mia Combeau), 2022-11-02
> Raw: [2022-11-02-threads-mutexes-concurrent-programming-in-c.md](../../raw/concurrency/2022-11-02-threads-mutexes-concurrent-programming-in-c.md)
> Updated: 2026-12-23

## Overview

A data race happens when a program's outcome depends on the progression or timing of uncontrollable events: threads share memory, and it is impossible to predict whether the operating system will sequence their accesses correctly. The result is unpredictable, run-dependent behavior.

## How a lost update happens

Two threads increment the same unsigned integer. The operation is really a read-modify-write:

1. Thread 1 reads the value (say 10) into its register and computes 11.
2. Before thread 1 stores the result, thread 2 also reads 10 and computes 11.
3. Both threads store 11.

Two increments produced a net gain of one. That is why an overlapping execution yields a final count that is lower than expected. The count comes out right only if one thread finishes counting before the other starts; whenever they overlap, it is wrong.

## Symptom

In the counter example, each of the two threads counts `TIMES_TO_COUNT` (21000) times, so the expected total is 2 * TIMES_TO_COUNT. Without synchronization the total varies from run to run and is usually too low. Running the program repeatedly is essential, because the first run may happen to be correct.

## Detecting data races

- Compile with ThreadSanitizer: `-fsanitize=thread -g`. The `-g` option shows the specific files and line numbers involved.
- The run reports `WARNING: ThreadSanitizer: data race`.
- Helgrind: `valgrind --tool=helgrind ./philo <args>`
- DRD: `valgrind --tool=drd ./philo <args>`

Do not combine `-fsanitize=thread` with valgrind: they do not play well together. Memory leaks should still be checked separately with `-fsanitize=address` and valgrind.

## Preventing data races

- Protect every access to shared data with a mutex: lock before reading or modifying, unlock afterwards.
- Reads of shared values belong under the lock too, not just writes.
- After all threads have been joined, shared data can be read without the mutex, because no other thread exists to race with.

## See Also

- [Mutex Lock (Linux Thread Synchronization)](mutex-lock.md)
- [Deadlocks](deadlocks.md)
- [Multithreading in C](multithreading-in-c.md)
