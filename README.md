*This project has been created as part of the 42 curriculum by kadas.*

---

# 🍝 Philosophers

> One or more philosophers sit at a round table. There is a large bowl of spaghetti in the middle. Philosophers alternate between eating, thinking, and sleeping — but they might die if they wait too long.

---

## 📖 Description

The **Dining Philosophers Problem** is a classic computer science concurrency problem originally formulated by **Edsger W. Dijkstra** in 1965. It illustrates the challenges of allocating shared resources among multiple concurrent processes without causing **deadlocks**, **race conditions**, or **starvation**.

In this problem, a number of philosophers sit around a circular table. Between each pair of adjacent philosophers lies a single fork. To eat, a philosopher must acquire both the fork to their left and the fork to their right. After eating, they put both forks down and begin sleeping, then thinking, before trying to eat again.

### Project Goals

This 42 project implements a solution to the Dining Philosophers problem with the following constraints and objectives:

- **POSIX Threads (`pthreads`)** — Each philosopher is represented by an independent thread, running concurrently alongside all others.
- **Mutex-protected forks** — Each fork on the table is protected by a `pthread_mutex_t`, ensuring that no two philosophers can hold the same fork simultaneously and preventing data races.
- **Deadlock prevention** — The implementation uses strategies to ensure the system never reaches a state where all philosophers are waiting indefinitely.
- **Starvation prevention** — Care is taken to ensure that no philosopher is perpetually denied access to the resources they need to eat.
- **Timing precision** — The simulation respects strict timing constraints (`time_to_die`, `time_to_eat`, `time_to_sleep`) using `gettimeofday` and carefully tuned sleep intervals to avoid both busy-waiting and timing drift.

---

## ⚙️ Technical Overview

| Component | Implementation |
|---|---|
| Concurrency model | POSIX Threads (`pthread_create`, `pthread_join`) |
| Shared resource protection | Mutexes (`pthread_mutex_lock`, `pthread_mutex_unlock`) |
| Time tracking | `gettimeofday()` |
| Death detection | Dedicated monitor thread |
| Fork assignment | Each fork shared between two adjacent philosophers |

### Thread Architecture

```
main thread
├── philosopher thread 0   (eats / sleeps / thinks)
├── philosopher thread 1
├── philosopher thread N-1
└── monitor thread         (checks death conditions & meal counts)
```

Each philosopher thread loops through the cycle: **pick up forks → eat → put down forks → sleep → think → repeat**, until either a philosopher dies or all philosophers have eaten the required number of times.

---

## 🛠️ Instructions

### Compilation

```bash
# Compile the project
make

# Remove object files
make clean

# Remove object files and binary
make fclean

# Recompile from scratch
make re
```

### Execution

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Argument | Description |
|---|---|
| `number_of_philosophers` | Number of philosophers (and forks) at the table |
| `time_to_die` | Time in ms before a philosopher dies if they haven't started eating |
| `time_to_eat` | Time in ms it takes for a philosopher to eat |
| `time_to_sleep` | Time in ms a philosopher spends sleeping |
| `[number_of_times_each_philosopher_must_eat]` | *(Optional)* Simulation ends when all philosophers have eaten this many times |

### Examples

```bash
# 5 philosophers, dies after 800ms, eats for 200ms, sleeps for 200ms
./philo 5 800 200 200

# 4 philosophers, each must eat at least 5 times
./philo 4 410 200 200 5

# Edge case: single philosopher (can never eat — only one fork)
./philo 1 800 200 200

# Stress test: large table
./philo 100 800 200 200
```

### Expected Output Format

```
timestamp_in_ms  philosopher_id  action
```

Where `action` is one of:
- `has taken a fork`
- `is eating`
- `is sleeping`
- `is thinking`
- `died`

---

## 🎓 Learning Outcomes

Working through this project develops practical understanding of:

- **Thread lifecycle management** — creating, synchronizing, and joining threads with `pthread_create` and `pthread_join`.
- **Mutual exclusion** — using `pthread_mutex_lock` / `pthread_mutex_unlock` to protect shared state and prevent data races.
- **Concurrency hazards** — identifying and mitigating deadlocks, livelocks, and starvation in a multi-threaded environment.
- **Precise timing** — working with millisecond-level timing using `gettimeofday` and calibrating `usleep` calls to avoid drift.
- **Defensive programming** — writing thread-safe code where ordering and timing of operations directly affects program correctness.

---

## 📚 Resources

### Foundational References

- **Edsger W. Dijkstra** — Original formulation of the Dining Philosophers Problem (1965), introduced as part of his work on semaphores and concurrent programming. His paper *"Cooperating Sequential Processes"* (1965) laid the groundwork for modern concurrency theory.
- [Dijkstra's EWD archive](https://www.cs.utexas.edu/~EWD/) — Collection of his original manuscripts and notes, hosted by the University of Texas.

### POSIX Threads Documentation

- [POSIX Threads Programming — Lawrence Livermore National Laboratory](https://hpc-tutorials.llnl.gov/posix/) — Comprehensive guide to pthreads, covering thread creation, synchronization, mutexes, and best practices.
- [The Open Group Base Specifications — Threads](https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/pthread.h.html) — Official POSIX specification for `pthread.h`.

### Relevant Man Pages

```bash
man pthread_create       # Create a new thread
man pthread_join         # Wait for thread termination
man pthread_mutex_init   # Initialize a mutex
man pthread_mutex_lock   # Lock a mutex
man pthread_mutex_unlock # Unlock a mutex
man pthread_mutex_destroy
man gettimeofday         # Get current time with microsecond precision
man usleep               # Suspend execution for microsecond intervals
```

### Additional Reading

- [Wikipedia — Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Wikipedia — Deadlock](https://en.wikipedia.org/wiki/Deadlock)
- [Wikipedia — Race Condition](https://en.wikipedia.org/wiki/Race_condition)
- [Beej's Guide to C Programming](https://beej.us/guide/bgc/) — Solid reference for C fundamentals used throughout the project.

---

### 🤖 AI Tools Disclaimer

During the development of this project, AI tools (such as ChatGPT and Claude) were used in the following limited and supplementary ways:

- **Conceptual explanations** — Clarifying the theory behind deadlock prevention strategies and mutex semantics.
- **Debugging assistance** — Helping interpret subtle race condition symptoms and suggesting areas of the code to inspect.
- **Documentation lookup** — Quickly surfacing relevant man page entries and POSIX specifications.

> ⚠️ **All implementation logic — including the thread architecture, synchronization strategy, timing mechanism, and overall program structure — was designed and written manually.** AI tools were never used to generate solution code. The goal of this project is to develop a genuine, personal understanding of concurrent programming in C.

---

*42 School — Philosophers Project*