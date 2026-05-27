# Philosophers - 42 School

Philosophers is a concurrent programming project designed to resolve the classic **Dining Philosophers Problem**. Master multi-threading, shared memory synchronization, deadlock prevention, and precise timing mechanics using Mutexes.

## Features
- **Thread management** - One thread per philosopher
- **Mutex synchronization** - Protect forks and shared variables from data races
- **Real-time monitoring** - Dedicated observer thread to detect starvation instantly
- **Precise timing** - Custom `usleep` wrapper to avoid CPU over-consumption
- **Deadlock prevention** - Smart resource acquisition order
- **Clean termination** - Graceful teardown of all threads and mutexes without memory leaks

## Quick Start
```bash
make
./philo 4 410 200 200
```

## Program Arguments
```bash
./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat (optional)]
```
---

## Requirements

- **OS**: Linux / macOS
- **Compiler**: `gcc/cc` (C99+)
- **Make**: GNU Make 3.81+
- **Library**: POSIX Threads (-pthread)

```bash
# On Debian/Ubuntu - Ensure standard build tools are present
sudo apt-get install build-essential
```

## Structure
```
philosophers/
└── philo/
    ├── includes/
    │   └── philo.h         (Structures and prototypes)
    ├── src/
    │   ├── main.c          (Parsing and orchestrator)
    │   ├── init.c          (Data and mutex initialization)
    │   ├── routine.c       (Eat, sleep, think lifecycle)
    │   ├── monitor.c       (Grim reaper / death checker thread)
    │   └── utils.c         (Time tracking and safe printing)
    ├── Makefile
    └── README.md
```

## Logger Output Format
```bash
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died
```
Note: State messages must never be scrambled or overlapping with other threads.

## Testing & Standard Cases
```Bash
# Compile
make

# Test Cases
./philo 1 800 200 200      # 1 Philosopher: Should not eat and must die at 800ms.
./philo 4 410 200 200      # 4 Philosophers: Steady cycle, no one should die.
./philo 5 800 200 200      # 5 Philosophers: Uneven cycle, no one should die.
./philo 4 310 200 100      # Starvation: Someone should die.

# Clean
make clean    # Remove objects
make fclean   # Remove everything
make re       # Rebuild
```

## Expected Output

A continuous, clean terminal log tracking activities:
- Seamless transitions between eating, sleeping, and thinking.
- Immediate halt of all outputs the exact millisecond a death event is flagged.
- Strict respect of the optional meal count limitation argument if provided.

## License & Info

42 School project. Philosophers helps master Unix concurrency mechanics, race detection tools, and multi-threaded architecture workflows.
