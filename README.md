# Philosophers

> The classic **dining philosophers** concurrency problem, solved in C with **threads and mutexes** — philosophers eat, think, and sleep around a shared table without deadlocks, data races, or starving. A 1337 (42 Network) project.

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![Threads](https://img.shields.io/badge/pthreads-%26%20mutexes-FF7139?style=flat-square)
![1337](https://img.shields.io/badge/1337-42%20Network-000000?style=flat-square)

## Overview

A number of philosophers sit around a round table. Between each pair is a single fork, and a philosopher needs **both neighboring forks** to eat. They alternate between **eating**, **sleeping**, and **thinking**. The program must keep everyone alive: if a philosopher goes too long without eating, they die — and the simulation reports it immediately.

The real challenge is **concurrency**: coordinating shared resources (the forks) so that the threads never deadlock, never corrupt shared state, and report events with precise timing.

## Rules simulated

- Each philosopher is a **thread**; each fork is a **mutex**.
- A philosopher must pick up both forks to eat, then release them.
- If a philosopher doesn't start eating within `time_to_die` ms of their last meal, they die.
- The program prints timestamped state changes: *taking a fork*, *eating*, *sleeping*, *thinking*, *died*.
- Optionally stops once every philosopher has eaten a required number of times.

## Build & run

```bash
git clone https://github.com/mouhcine-anter/-philosophers.git philosophers
cd philosophers/philo
make
```
```text
# ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [must_eat_count]
./philo 5 800 200 200
./philo 4 410 200 200
./philo 1 800 200 200     # single philosopher: can never get two forks, dies
```
Output (timestamp in ms, philosopher id, action):
```text
0 1 has taken a fork
0 1 is eating
200 1 is sleeping
...
```

## What I learned

- Writing correct **multithreaded** code with `pthread_create` / `pthread_join`.
- Protecting shared state with **mutexes** and avoiding **deadlocks** (fork ordering, timing).
- Preventing **data races** on shared counters and the "last meal" timestamps.
- Precise **millisecond timing** and a monitor that detects death without false positives.

## Tech

`C` · `pthreads` · `mutexes` · `Make`

---

**Author:** Mouhcine Anter
[LinkedIn](https://www.linkedin.com/in/mouhcine-anter-bb9b712b6/) · [GitHub](https://github.com/mouhcine-anter)

<sub>Built as part of the 1337 (42 Network) curriculum.</sub>
