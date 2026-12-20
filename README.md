# c-systems-programming
 
Hands-on C programs for Linux/POSIX systems programming: processes, threads, synchronization primitives, and file I/O. Each topic is a set of small, self-contained programs written to be compiled and run from the command line.
 
Everything here uses the raw OS APIs (`fork`, `pthread_*`, `sem_*`, `open`/`read`/`write`) with no frameworks, and every call checks its return value.
 
## Topics
 
| # | Topic | Key APIs | Status |
| --- | --- | --- | --- |
| 01 | Processes | `fork`, `wait`/`waitpid`, `exec*`, `pipe`, `dup2` | Planned |
| 02 | Pthreads basics | `pthread_create`, `pthread_join`, `pthread_exit` | Planned |
| 03 | Mutexes and races | `pthread_mutex_*` | Planned |
| 04 | Condition variables | `pthread_cond_*`, producer/consumer | Planned |
| 05 | Semaphores | `sem_init`, `sem_wait`, `sem_post` | Planned |
| 06 | Barriers | `pthread_barrier_*` | Parallel merge sort done |
| 07 | File I/O | `open`/`read`/`write`/`lseek`, `fopen`/`fread`/`fwrite` | Planned |
| 08 | Mixed mock tasks | all of the above | Planned |
 
## Featured: parallel merge sort with barriers
 
`06-barriers/merge_sort_barriers.c` sorts N random integers using T threads, following the shape of an external merge sort:
 
1. Generate N random ints, write them to a binary file, and load them back into RAM.
2. **Round 0:** each of the T threads sorts one chunk of N/T values.
3. **Merge rounds:** the number of active threads halves each round. Each remaining thread merges two adjacent sorted runs into one run twice as long.
4. Each round ends with a `pthread_barrier_t` sized to that round's thread count, so no thread starts round r+1 until every thread has finished round r. Threads that are no longer needed simply return.
5. The result is verified two ways: it is sorted, and it matches a `qsort` of the original values.
 
```bash
cd 06-barriers
gcc -O2 -Wall -Wextra -pthread -o merge_sort_barriers merge_sort_barriers.c
./merge_sort_barriers            # default: N=16, 4 threads (prints before/after)
./merge_sort_barriers 1048576 32 # 1M ints, 32 threads
```
 
`THREADS` must be a power of two and must divide `N`.
 
Example output:
 
```
Before: 460300693 13356859 76505552 131983566 ...
After:  13356859 38852003 76505552 131983566 ...
N=16 threads=4 rounds=3 | sorted: YES | matches original values: YES
```
 
## Building
 
Every program builds with the same flags:
 
```bash
gcc -O2 -Wall -Wextra -pthread -o <name> <name>.c
```
 
`-pthread` is needed for threads, semaphores and barriers. For race detection, rebuild with `-fsanitize=thread` or run under `valgrind --tool=helgrind`.
 
## Layout
 
```
.
├── 01-processes/
├── 02-pthreads/
├── 03-mutex/
├── 04-condvar/
├── 05-semaphores/
├── 06-barriers/
├── 07-file-io/
├── 08-mocks/
└── README.md
```
 
## Conventions
 
- Check the return value of every system call and library call (`fork`, `open`, `malloc`, `fopen`, `read`/`write`).
- Pthread functions return an error number; system calls return -1 and set `errno`.
- Condition variable waits are always inside a `while` loop.
- Each thread gets its own argument storage, never the address of a loop variable.
- Each program has a small input mode for hand-checking and a larger one for stress testing, and verifies its output against a simple serial version.
 
## Requirements
 
- Linux (or any POSIX system with pthread barriers; macOS lacks `pthread_barrier_t`)
- GCC or Clang
 
