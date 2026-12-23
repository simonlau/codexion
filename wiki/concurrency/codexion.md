# Codexion

> Sources: 42 School, Unknown
> Raw: [codexion-subject.md](../../raw/concurrency/codexion-subject.md)
> Updated: 2026-12-23

## Overview

Codexion is a 42 School concurrency project (subject version 1.5) written in C. One or more coders sit in a circular co-working hub around a shared Quantum Compiler, with as many USB dongles on the table as coders. Compiling quantum code requires two dongles held simultaneously, one in each hand, and every coder must compile regularly enough to avoid burning out.

## The simulation

- Coders are numbered from 1 to number_of_coders. Coder 1 sits next to coder number_of_coders; any other coder N sits between coder N - 1 and coder N + 1.
- Coders alternate between three mutually exclusive activities: compiling, debugging and refactoring.
- There is one dongle between each pair of coders, so each coder has a dongle on their left and one on their right. With only one coder, there is only one dongle on the table.
- A coder takes their left and right dongles to compile. When compilation finishes, both dongles go back on the table and debugging starts. After debugging comes refactoring, and after refactoring the coder immediately attempts to acquire dongles and compile again.
- Coders do not communicate with each other, and they do not know if another coder is about to burn out.
- The simulation stops either when a coder burns out from lack of compiling, or when every coder has compiled at least number_of_compiles_required times.

## Program arguments

All arguments are mandatory, and invalid input must be rejected (negative numbers, non-integers, or a scheduler other than fifo or edf):

`number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler`

- **number_of_coders**: the number of coders and also the number of dongles.
- **time_to_burnout** (milliseconds): a coder burns out if they did not start compiling within this delay since the beginning of their last compile or the beginning of the simulation.
- **time_to_compile** (milliseconds): compilation duration; two dongles are held throughout.
- **time_to_debug** (milliseconds): debugging duration.
- **time_to_refactor** (milliseconds): refactoring duration, followed immediately by another attempt to get dongles.
- **number_of_compiles_required**: if all coders have compiled at least this many times, the simulation stops.
- **dongle_cooldown** (milliseconds): a released dongle stays unavailable until its cooldown has passed.
- **scheduler**: `fifo` or `edf`; see [Dongle Arbitration: FIFO and EDF](dongle-arbitration.md).

## Implementation constraints

- Each coder is a thread created with pthread_create.
- Each dongle's state is protected by a mutex (pthread_mutex_t); a condition variable (pthread_cond_t) may manage waiting queues.
- Dongle cooldown is mandatory, and arbitration must be fair according to the chosen scheduler.
- The program must guarantee liveness: under EDF, no coder should starve and burn out when the parameters are feasible.
- A separate monitor thread detects burnout precisely and stops the simulation; the burnout log must be printed within 10 ms of the actual burnout.
- Logging is serialized with a mutex so that two messages never interleave on a single line.
- The code must compile with `-Wall -Wextra -Werror -pthread`.
- A priority queue (heap) must be implemented for FIFO/EDF scheduling; no standard library priority queue may be used.
- All memory must be allocated and freed properly (no leaks), global variables are forbidden, the project follows the Norm, and the Makefile provides NAME, all, clean, fclean and re. Libft is not authorized.

Allowed external functions include the pthread family (create/join, mutex, condition variables), gettimeofday, clock_gettime, usleep, write, malloc, free, printf, fprintf, strcmp, strlen, atoi and memset.

## Log format

Each coder state change is one line: `timestamp_in_ms X <event>`, where X is the coder number and the event is one of:

- `has taken a dongle`
- `is compiling`
- `is debugging`
- `is refactoring`
- `burned out`

A state message must not be mixed with another message, and the burnout message must appear no more than 10 ms after the actual burnout. Real-time measurement with gettimeofday() is acceptable and recommended for simplicity, though CPU usage time may be considered when feasible to reduce hardware impact.

## README requirements

The README.md at the repository root must open with the italicized line *This project has been created as part of the 42 curriculum by <login1>[,<login2>[,<login3>[...]]].* and include:

- **Description** of the project and its goal.
- **Instructions** for compilation, installation and execution.
- **Resources**: references on the topic plus a description of how AI was used (tasks and parts of the project).
- **Blocking cases handled**: concurrency issues addressed (deadlock prevention and Coffman's conditions, starvation prevention, cooldown handling, precise burnout detection, log serialization).
- **Thread synchronization mechanisms**: the primitives used (pthread_mutex_t, pthread_cond_t, custom event implementation) and how they coordinate dongles, logging and monitor state, with examples of race prevention and thread-safe communication.

The README must be written in English.

## See Also

- [Dongle Arbitration: FIFO and EDF](dongle-arbitration.md)
- [gettimeofday()](../c-library/gettimeofday.md)
