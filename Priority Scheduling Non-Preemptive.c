#include <stdio.h>
#include <limits.h>

struct Process
{
    int pid;
    int arrival;
    int burst;
    int priority;
    int completion;
    int turnaround;
    int waiting;
    int finished;
};

int main()
{
    int n; scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        scanf("%d", &p[i].arrival);
        scanf("%d", &p[i].burst);
        //lower number = higher priority
        scanf("%d", &p[i].priority);
        p[i].finished = 0;
    }

    int completed = 0, currentTime = 0;

    printf("\nGantt Chart:\n");
    printf("--------------------------------------------------\n");
    printf("%d", currentTime);

    while (completed < n)
    {
        int idx = -1;
        int highestPriority = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (!p[i].finished && p[i].arrival <= currentTime)
            {
                if (p[i].priority < highestPriority)
                {
                    highestPriority = p[i].priority;
                    idx = i;
                }
                else if (p[i].priority == highestPriority)
                {
                    // tie breaker: earlier arrival
                    if (p[i].arrival < p[idx].arrival)
                    {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1)
        {
            currentTime++;
            continue;
        }

        printf(" -- P%d -- ", p[idx].pid);
        currentTime += p[idx].burst;
        p[idx].completion = currentTime;
        p[idx].turnaround = p[idx].completion - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        p[idx].finished = 1;
        completed++;

        printf("%d", currentTime);
    }

    printf("\n--------------------------------------------------\n");

    float avgWT = 0, avgTAT = 0;

    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].arrival,
               p[i].burst,
               p[i].priority,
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

/*
6
3 5 2
2 4 1
5 1 3
4 7 4
1 6 3
0 2 5
*/

