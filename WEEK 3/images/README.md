# EXPERIMENT: CPU SCHEDULING ALGORITHMS

## AIM
To write and execute a C program to implement different CPU Scheduling Algorithms such as FCFS, SJF, Priority Scheduling, and Round Robin.

## THEORY
CPU Scheduling is the process of selecting a process from the ready queue and allocating the CPU to it. It helps in efficient CPU utilization and improves system performance.

The operating system uses different scheduling algorithms to decide the order in which processes are executed.

## ALGORITHMS IMPLEMENTED

### 1. FCFS (First Come First Serve)
- The process that arrives first is executed first.
- It follows the FIFO (First In First Out) principle.
- It is a non-preemptive scheduling algorithm.

### 2. SJF (Shortest Job First)
- The process with the shortest burst time is executed first.
- It is a non-preemptive scheduling algorithm in this program.

### 3. Priority Scheduling
- Each process is assigned a priority.
- The process with the highest priority is executed first.
- In this program, a lower priority number indicates higher priority.

### 4. Round Robin Scheduling
- Each process is given a fixed time slice called Time Quantum.
- Processes are executed in a cyclic order.
- If a process is not completed within the time quantum, it waits for its next turn.

## FORMULAS

1. **Completion Time (CT):** The time at which a process finishes execution.

2. **Turnaround Time (TAT):**

   TAT = Completion Time - Arrival Time

3. **Waiting Time (WT):**

   WT = Turnaround Time - Burst Time

4. **Average Waiting Time:**

   Average WT = Total Waiting Time / Number of Processes

5. **Average Turnaround Time:**

   Average TAT = Total Turnaround Time / Number of Processes

## SOURCE CODE

```c
#include <stdio.h>

struct Process {
    int pid;
    int burst_time;
    int arrival_time;
    int priority;
};

void calculate_avg_times(int wait_time[], int turnaround_time[], int n) {
    float total_wt = 0, total_tat = 0;
    for (int i = 0; i < n; i++) {
        total_wt += wait_time[i];
        total_tat += turnaround_time[i];
    }
    printf("\nTotal Waiting Time: %.2f", total_wt);
    printf("\nTotal Turnaround Time: %.2f", total_tat);
    printf("\nAverage Waiting Time: %.2f", total_wt / n);
    printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
}

void fcfs(struct Process p[], int n) {
    int wait_time[n], turnaround_time[n], completion_time[n];

    completion_time[0] = p[0].arrival_time + p[0].burst_time;
    wait_time[0] = 0;
    turnaround_time[0] = completion_time[0] - p[0].arrival_time;

    for (int i = 1; i < n; i++) {
        completion_time[i] = completion_time[i - 1] + p[i].burst_time;
        wait_time[i] = completion_time[i - 1] - p[i].arrival_time;
        turnaround_time[i] = wait_time[i] + p[i].burst_time;
    }

    printf("PID\tBT\tAT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].burst_time, p[i].arrival_time, wait_time[i], turnaround_time[i]);
    }
    calculate_avg_times(wait_time, turnaround_time, n);
}

void sjf(struct Process p[], int n) {
    struct Process temp;
    int wait_time[n], turnaround_time[n], completion_time[n];

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].burst_time > p[j].burst_time) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    completion_time[0] = p[0].arrival_time + p[0].burst_time;
    wait_time[0] = 0;
    turnaround_time[0] = completion_time[0] - p[0].arrival_time;

    for (int i = 1; i < n; i++) {
        completion_time[i] = completion_time[i - 1] + p[i].burst_time;
        wait_time[i] = completion_time[i - 1] - p[i].arrival_time;
        turnaround_time[i] = wait_time[i] + p[i].burst_time;
    }

    printf("\nSJF Scheduling\n");
    printf("PID\tBT\tAT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].burst_time, p[i].arrival_time, wait_time[i], turnaround_time[i]);
    }
    calculate_avg_times(wait_time, turnaround_time, n);
}

void priority_scheduling(struct Process p[], int n) {
    struct Process temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].priority > p[j].priority) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
    fcfs(p, n);
}

void round_robin(struct Process p[], int n, int quantum) {
    int remaining_bt[n], wait_time[n], turnaround_time[n], completion_time[n];
    for (int i = 0; i < n; i++) remaining_bt[i] = p[i].burst_time;
    int time = 0, done;

    printf("\nRound Robin Scheduling\n");
    printf("PID\tWT\tTAT\n");

    do {
        done = 1;
        for (int i = 0; i < n; i++) {
            if (remaining_bt[i] > 0) {
                done = 0;
                if (remaining_bt[i] > quantum) {
                    time += quantum;
                    remaining_bt[i] -= quantum;
                } else {
                    time += remaining_bt[i];
                    wait_time[i] = time - p[i].arrival_time - p[i].burst_time;
                    turnaround_time[i] = time - p[i].arrival_time;
                    printf("%d\t%d\t%d\n", p[i].pid, wait_time[i], turnaround_time[i]);
                    remaining_bt[i] = 0;
                }
            }
        }
    } while (!done);

    calculate_avg_times(wait_time, turnaround_time, n);
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    struct Process p[n];

    for (int i = 0; i < n; i++) {
        printf("Enter PID, Burst Time, Arrival Time, and Priority for Process %d: ", i + 1);
        scanf("%d %d %d %d", &p[i].pid, &p[i].burst_time, &p[i].arrival_time, &p[i].priority);
    }

    int choice, quantum;
    do {
        printf("Choose Scheduling Algorithm:\n1. FCFS\n2. SJF\n3. Priority\n4. Round Robin\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nFCFS Scheduling\n");
                fcfs(p, n);
                break;
            case 2:
                sjf(p, n);
                break;
            case 3:
                printf("\nPriority Sheduling \n");
                priority_scheduling(p, n);
                break;
            case 4:
                printf("Enter time quantum: ");
                scanf("%d", &quantum);
                round_robin(p, n, quantum);
                break;
            case 5:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 5);

    return 0;
}
```

## SAMPLE INPUT

```text
Enter number of processes: 3

Process 1: 1 5 0 2
Process 2: 2 3 0 1
Process 3: 3 1 0 3
```

Here:
- PID = Process ID
- BT = Burst Time
- AT = Arrival Time
- Last value = Priority

## SAMPLE OUTPUT

### 1. FCFS Scheduling

```text
FCFS Scheduling
PID     BT      AT      WT      TAT
1       5       0       0       5
2       3       0       5       8
3       1       0       8       9

Total Waiting Time: 13.00
Total Turnaround Time: 22.00
Average Waiting Time: 4.33
Average Turnaround Time: 7.33
```

### 2. SJF Scheduling

```text
SJF Scheduling
PID     BT      AT      WT      TAT
3       1       0       0       1
2       3       0       1       4
1       5       0       4       9

Total Waiting Time: 5.00
Total Turnaround Time: 14.00
Average Waiting Time: 1.67
Average Turnaround Time: 4.67
```

### 3. Priority Scheduling

```text
Priority Scheduling
PID     BT      AT      WT      TAT
2       3       0       0       3
1       5       0       3       8
3       1       0       8       9

Total Waiting Time: 11.00
Total Turnaround Time: 20.00
Average Waiting Time: 3.67
Average Turnaround Time: 6.67
```
### 4. Round Robin Scheduling

Time Quantum = 2

```text
Round Robin Scheduling
PID     WT      TAT
3       4       5
2       5       8
1       4       9

Total Waiting Time: 13.00
Total Turnaround Time: 22.00
Average Waiting Time: 4.33
Average Turnaround Time: 7.33
```

## COMPILATION AND EXECUTION

**Step 1: Compile the C program**

```bash
gcc exp3.c -o exp3
```

**Step 2: Execute the program**

```bash
./exp3
```
##OUTPUTS:

![output](images/FCFS.png)
![output](images/SJF.png)
![output](images/Priority.png)
![output](images/RR.png)

## RESULT
Thus, the C program to implement FCFS, SJF, Priority Scheduling, and Round Robin CPU Scheduling Algorithms was written and executed successfully.

## CONCLUSION
Different CPU Scheduling Algorithms were implemented and their waiting time and turnaround time were calculated to understand how the CPU allocates execution time to different processes.