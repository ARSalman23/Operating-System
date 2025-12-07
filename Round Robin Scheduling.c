#include <stdio.h>

struct Process
{
    int pid;
    int arrival;
    int burst;
    int remaining;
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
        int done = 1;
        for (int i = 0; i < n; i++)
        {
            if (p[i].remaining > 0 && p[i].arrival <= currentTime)
            {
                done = 0;
                int exec = (p[i].remaining < timeQuantum) ? p[i].remaining : timeQuantum;
                printf(" -- P%d -- ", p[i].pid);
                currentTime += exec;
                p[i].remaining -= exec;

                if (p[i].remaining == 0)
                {
                    p[i].completion = currentTime;
                    completed++;
                }

                printf("%d", currentTime);
            }
        }

        if (done)
        {
            currentTime++;
        }
    }

    printf("\n--------------------------------------------------\n");

    float avgWT = 0, avgTAT = 0;
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    for (int i = 0; i < n; i++)
    {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].completion,
               p[i].turnaround, p[i].waiting);
        avgWT += p[i].waiting;
        avgTAT += p[i].turnaround;
    }

    avgWT /= n;
    avgTAT /= n;

    printf("\nAverage Waiting Time     = %.2f", avgWT);
    printf("\nAverage Turnaround Time  = %.2f\n", avgTAT);

    return 0;
}
