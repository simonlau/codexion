# gettimeofday()

> Sources: dgookin (C For Dummies Blog), 2020-07-11
> Raw: [2020-07-11-gettimeofday-function.md](../../raw/c-library/2020-07-11-gettimeofday-function.md)
> Updated: 2026-12-23

## Overview

`gettimeofday()` is a system function declared in `sys/time.h` that fills two structures with the current time of day: seconds and microseconds since January 1, 1970, plus time-zone details. Dan Gookin's C For Dummies post walks through the structures, the return convention, and two example programs — first printing the raw fields, then converting the seconds with `localtime()` into a readable clock time.

## Signature and structures

The article gives the signature as:

```c
int gettimeofday( struct timeval *, struct tzp *);
```

The two output structures are:

- `struct timeval` — `time_t tv_sec`, the number of seconds elapsed since January 1, 1970, and `suseconds_t tv_usec`, a microsecond value the computer knows but that is not included in `time_t`.
- The time-zone structure (declared as `struct timezone` in the examples) — `int tz_minuteswest`, the number of minutes west of GMT for the system's current time zone, and `tz_dsttime`, an integer indicating the number of hours to adjust for daylight saving time. The article notes these time-zone details are not readily available from other time functions.

Arguments are pointers to structures; if declared as pointers they must point to valid addresses. Both pointers may be `NULL`, in which case the function does not fill them.

## Return value and settimeofday()

`gettimeofday()` returns `0` on success and `-1` on failure, setting `errno` when it fails. Its companion `settimeofday()` takes the same arguments to set the time, but can be called only by the superuser, which is why the post focuses on the read-only function.

## Printing the raw values

The first example declares `struct timeval tv;` and `struct timezone tz;`, calls `gettimeofday(&tv, &tz);`, and prints `tv.tv_sec` with `%lu`, `tv.tv_usec`, `tz.tz_minuteswest` and `tz.tz_dsttime` with `%d`. Sample output from the post:

```text
Seconds since 1/1/1970: 1593275915
Microseconds: 613564
Minutes west of Greenwich: 480
Daylight Saving Time adjustment: 1
```

## Converting seconds with localtime()

To make the raw `time_t` readable, the second example adds `<time.h>`, passes `&tv.tv_sec` to `localtime()`, and prints `tm_hour`, `tm_min`, `tm_sec` plus `tv.tv_usec` to get HH:MM:SS with microseconds. It converts `tz.tz_minuteswest` to hours with `zone = tz.tz_minuteswest/60`, subtracts `24` when `zone > 12` to handle zones east of GMT, and prints the result with `%+d` so a `+` or `–` sign prefixes the value. Sample output:

```text
It's 10:15:23.952229
Time zone: GMT +8
Daylight Saving Time adjustment: 1
```

In the comments, Chris Webb points out that converting `time_t` with `gmtime` or `localtime` yields a `tm` struct with 9 ints covering hours, minutes, seconds, day, month, year and so on; Gookin replies that he once had to reverse-calculate a `time_t` value for a specific day.

## See Also

- [Codexion](../concurrency/codexion.md) — allows `gettimeofday()` for real-time measurement and burnout logging.
