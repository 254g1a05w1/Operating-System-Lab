
# EXPERIMENT - 4(A)
## Control the Number of Ports Opened by the Operating System Using Semaphore

### AIM
To simulate and control the number of ports opened by the operating system using a semaphore, ensuring that only a fixed number of threads can access the ports concurrently.

### SOURCE CODE
Refer to `semaphore.c` for the complete C program.

### COMPILATION

```bash
gcc semaphore.c -o semaphore -pthread
```

### EXECUTION

```bash
./semaphore
```

### INPUT

```text
MAX_PORTS = 5
NUM_THREADS = 10
```

### OUTPUT

```text
Port Management using Semaphore
Maximum available ports: 5

Port opened by Thread 1
Port opened by Thread 2
Port opened by Thread 3
Port opened by Thread 4
Port opened by Thread 5

Port closed by Thread 1
Port closed by Thread 2
Port closed by Thread 3
Port closed by Thread 4
Port closed by Thread 5

Port opened by Thread 6
Port opened by Thread 7
Port opened by Thread 8
Port opened by Thread 9
Port opened by Thread 10

Port closed by Thread 6
Port closed by Thread 7
Port closed by Thread 8
Port closed by Thread 9
Port closed by Thread 10

All ports closed successfully.
```

### OUTPUT SCREENSHOT

![Semaphore Output](images/semaphore.png)

### CONCLUSION

Thus, the program to control the number of ports opened by the operating system using a counting semaphore was implemented and executed successfully.