#include <stdio.h>

struct Process
{
    int pid;
    int arrival;
    int burst;
    int remaining;
    int priority;
    int completion;
    int turnaround;
    int waiting;
};

int main()
{
    int n, timeQuantum;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        printf("Arrival time of P%d: ", i + 1);
        scanf("%d", &p[i].arrival);
        printf("Burst time of P%d: ", i + 1);
        scanf("%d", &p[i].burst);
        printf("Priority of P%d (lower number = higher priority): ", i + 1);
        scanf("%d", &p[i].priority);
        p[i].remaining = p[i].burst;
        p[i].completion = 0;
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &timeQuantum);

    int currentTime = 0, completed = 0;
    printf("\nGantt Chart:\n");
    printf("--------------------------------------------------\n");
    printf("%d", currentTime);

    while (completed < n)
    {
        int idx = -1;
        int highestPriority = 99999;

        // Find the highest-priority ready process
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= currentTime && p[i].remaining > 0)
            {
                if (p[i].priority < highestPriority)
                {
                    highestPriority = p[i].priority;
                    idx = i;
                }
                else if (p[i].priority == highestPriority)
                {
                    if (p[i].arrival < p[idx].arrival)
                    {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1)
        {
            // CPU idle
            currentTime++;
            continue;
        }

        int exec = (p[idx].remaining < timeQuantum) ? p[idx].remaining : timeQuantum;
        printf(" -- P%d -- ", p[idx].pid);
        currentTime += exec;
        p[idx].remaining -= exec;

        if (p[idx].remaining == 0)
        {
            p[idx].completion = currentTime;
            completed++;
        }

        printf("%d", currentTime);
    }

    printf("\n--------------------------------------------------\n");

    float avgWT = 0, avgTAT = 0;
    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");

    for (int i = 0; i < n; i++)
    {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
               p[i].completion, p[i].turnaround, p[i].waiting);
        avgWT += p[i].waiting;
        avgTAT += p[i].turnaround;
    }

    avgWT /= n;
    avgTAT /= n;

    printf("\nAverage Waiting Time     = %.2f", avgWT);
    printf("\nAverage Turnaround Time  = %.2f\n", avgTAT);

    return 0;
}
