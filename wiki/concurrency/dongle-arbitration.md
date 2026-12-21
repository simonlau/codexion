# Dongle Arbitration: FIFO and EDF

> Sources: 42 School, Unknown
> Raw: [codexion-subject.md](../../raw/concurrency/codexion-subject.md)
> Updated: 2026-12-21

## Overview

In [Codexion](codexion.md), USB dongles are scarce shared resources: a coder needs two of them at once to compile. Each dongle's state is protected by a mutex, and when several coders request the same dongle it must grant access according to the configured scheduler, either `fifo` or `edf`. Arbitration must be fair, and a released dongle stays unavailable until its cooldown has passed.

## Request policies

### FIFO

First In, First Out: the dongle is granted to the coder whose request arrived first.

### EDF

Earliest Deadline First, with `deadline = last_compile_start + time_to_burnout`: the dongle is served to the coder with the earliest burnout deadline.

Because of timestamp precision, equal deadlines may rarely occur in practice. A tie-breaker rule is required so the EDF policy stays fully deterministic even in edge cases.

## Cooldown

Dongle cooldown is mandatory: after a coder releases a dongle, it cannot be taken again until `dongle_cooldown` milliseconds have elapsed.

## Liveness

The program must guarantee that no coder is starved of dongles and burns out under EDF scheduling, provided the parameters are feasible.

## Burnout deadline

The deadline driving EDF comes from `time_to_burnout`: a coder burns out if they did not start compiling within that delay since the beginning of their last compile or the beginning of the simulation. A separate monitor thread detects burnout precisely, stops the simulation, and ensures the burnout log is printed within 10 ms of the actual burnout.

## Implementation notes

- Each dongle's state is guarded by a pthread_mutex_t; a pthread_cond_t may be used to manage waiting queues.
- The waiting queue is a priority queue implemented as a heap; no standard library priority queue may be used.

## See Also

- [Codexion](codexion.md)
