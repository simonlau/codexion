# Producer-Consumer Problem in C

> Sources: GeeksforGeeks, 2025-07-23
> Raw: [2025-07-23-producer-consumer-problem-in-c.md](../../raw/concurrency/2025-07-23-producer-consumer-problem-in-c.md)
> Updated: 2026-12-23

## Overview

The producer-consumer problem is a classic multi-process synchronization problem: a producer generates items into a shared fixed-size buffer used as a queue while a consumer removes them one at a time. A correct solution must stop the producer from adding to a full buffer, stop the consumer from taking from an empty buffer, and prevent both from accessing the buffer at the same time. The GeeksforGeeks article presents a sleep/notify sketch, a C/OpenMP example built on integer counters and a critical section, and a practice question about buffer count and throughput.

## The problem

Two processes (or threads) share a fixed-size buffer used as a queue:

- The **producer** generates data, puts it into the buffer, and repeats.
- The **consumer** removes and consumes data one piece at a time.

Three constraints make it non-trivial:

1. The producer cannot add data when the buffer is full.
2. The consumer cannot remove data when the buffer is empty.
3. Producers and consumers must not access the memory buffer simultaneously.

## Sleep and notification strategy

The suggested coordination is blocking and mutual:

- If the buffer is full, the producer either sleeps or discards data. When the consumer removes an item, it notifies the producer to resume filling.
- If the buffer is empty, the consumer sleeps. When the producer transfers data into the buffer, it wakes the sleeping consumer.

An inadequate implementation can deadlock when both sides wait to be awakened by each other. See [Deadlocks](deadlocks.md).

## C implementation with OpenMP

The article's approach uses parallel programming and a critical section via OpenMP: `#pragma omp critical` ensures only one thread executes the guarded code at a time, i.e. only one thread enters the critical section at a given time. It explicitly warns that `#pragma omp parallel for` can give wrong values because of synchronization issues.

Three integer counters track state instead of dedicated synchronization objects:

| Variable | Initial value | Role |
|----------|---------------|------|
| `mutex` | `1` | Acts as the mutual-exclusion flag: `1` means no one is inside the critical section. |
| `full` | `0` | Number of occupied slots. |
| `empty` | `10` | Number of free slots (buffer capacity). |
| `x` | `0` | The item value being produced/consumed. |

`producer()` decrements `mutex`, increments `full`, decrements `empty`, increments `x` and prints the produced item, then increments `mutex`. `consumer()` decrements `mutex`, decrements `full`, increments `empty`, prints the consumed item and decrements `x`, then increments `mutex`.

`main()` presents a menu (`1` for Producer, `2` for Consumer, `3` for Exit) inside the `#pragma omp critical` region:

- Choice `1` calls `producer()` only if `(mutex == 1) && (empty != 0)`; otherwise it prints `Buffer is full!`.
- Choice `2` calls `consumer()` only if `(mutex == 1) && (full != 0)`; otherwise it prints `Buffer is empty!`.
- Choice `3` exits with `exit(0)`.

The guards combine mutual exclusion and slot availability in one check, so an entry is never produced into a full buffer or consumed from an empty one while another operation holds `mutex`. This example is an interactive, menu-driven demonstration rather than two independently running producer/consumer threads. For the pthread mutex primitives behind the same idea, see [Mutex Lock (Linux Thread Synchronization)](mutex-lock.md).

## Practice: buffer count and throughput (ISRO CS 2018)

Processes P1 and P2 communicate through a set of shared buffers: P1 repeatedly obtains an empty buffer, fills it, and returns a full buffer; P2 repeatedly obtains a full buffer, empties it, and returns an empty buffer. Asked what increasing the number of buffers is likely to do:

- I. Increase the rate at which requests are satisfied (throughput).
- II. Decrease the likelihood of deadlock.
- III. Increase the ease of achieving a correct implementation.

The article's answer is **(C) I only**: increasing buffer size (or the memory allocated for buffers) does not affect the likelihood of deadlock or the ease of implementation, but a larger buffer increases throughput.

## See Also

- [Deadlocks](deadlocks.md)
- [Mutex Lock (Linux Thread Synchronization)](mutex-lock.md)
- [Multithreading in C](multithreading-in-c.md)
- [Data Races](data-races.md)
