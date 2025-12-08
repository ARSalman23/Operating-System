#include <stdio.h>
#include <limits.h>

struct Process
{
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
};

int main()
{
    int n;
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        scanf("%d", &p[i].arrival);
        scanf("%d", &p[i].burst);
        p[i].remaining = p[i].burst;
    }

    int completed = 0, currentTime = 0, prev = -1;

    printf("\nGantt Chart:\n");
    printf("--------------------------------------------------\n");
    printf("%d", currentTime);

    while (completed < n)
    {
        int idx = -1;
        int minRem = INT_MAX;

        // Find process with shortest remaining time
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= currentTime && p[i].remaining > 0)
            {
                if (p[i].remaining < minRem)
                {
                    minRem = p[i].remaining;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            currentTime++;
            continue;
        }

        if (prev != idx)
        {
            printf(" -- P%d -- ", p[idx].pid);
            prev = idx;
        }

        p[idx].remaining--;
        currentTime++;

        if (p[idx].remaining == 0)
        {
            p[idx].completion = currentTime;
            completed++;
        }

        printf("%d", currentTime);
    }

    printf("\n--------------------------------------------------\n");

    float avgWT = 0, avgTAT = 0;

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
    {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].arrival,
               p[i].burst,
               p[i].completion,
               p[i].turnaround,
               p[i].waiting);

        avgWT += p[i].waiting;
        avgTAT += p[i].turnaround;
    }

    avgWT /= n;
    avgTAT /= n;

    printf("\nAverage Waiting Time     = %.2f", avgWT);
    printf("\nAverage Turnaround Time  = %.2f\n", avgTAT);

    return 0;
}
