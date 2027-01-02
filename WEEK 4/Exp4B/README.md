# EXPERIMENT - 4(B)
## Control the Number of Ports Opened by the Operating System Using Monitors

### AIM
To simulate and control the number of ports opened by multiple threads in an operating system using monitor-based synchronization, ensuring mutual exclusion and preventing resource over-allocation.

ge.
8. After completing the task, the thread closes the port.
9. The available port count is increased.
10. Ten threads are created, but only five ports can be opened simultaneously.

### SOURCE CODE
Refer to `monitor.c` for the complete C implementation.

### COMPILATION

```bash
gcc monitor.c -o monitor -pthread
```

### EXECUTION

```bash
./monitor
```

### INPUT

```text
MAX_OPEN_PORTS = 5
NUM_THREADS = 10
```

### OUTPUT

```text
Port Management using Monitor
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

![Monitor Output](images/monitor.png)

### CONCLUSION

Thus, the program to control the number of ports opened by multiple threads using monitor-based synchronization was implemented and executed successfully.