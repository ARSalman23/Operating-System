#include <stdio.h>
struct Process
{
    int pid;
    int arrival;
    int burst;
    int compt;
    int wt;
    int tat;
};
int main()
{
    int n;
    scanf("%d", &n);
    struct Process p[n + 1];
    for(int i = 1; i <= n; i++)
    {
        p[i].pid = i;
        scanf("%d", &p[i].arrival);
        scanf("%d", &p[i].burst);
    }
    for(int i = 1; i <= n; i++)
    {
        for(int j = i + 1; j <= n; j++)
        {
            if(p[i].arrival > p[j].arrival)
            {
                // swap(p[i], p[j]);
                struct Process t = p[i];
                p[i] = p[j];
                p[j] = t;
            }
        }
    }
    // gantt chart
    printf("\nGantt Chart:\n\n");
    int current_time = 0;
    printf("%d", current_time);
    for(int i = 1; i <= n; i++)
    {
        if(p[i].arrival > current_time)
        {
            current_time = p[i].arrival;
            printf(" - idle - %d", current_time);
        }
        printf(" - P%d - ", p[i].pid);
        current_time += p[i].burst;
        p[i].compt = current_time;
        printf("%d", current_time);
    }
    float avgwt = 0, avgtat = 0;
    printf("\n\nPID\tCT\tTAT\tWT\n");
    for(int i = 1; i <= n; i++)
    {
        p[i].tat = p[i].compt - p[i].arrival;
        p[i].wt = p[i].tat - p[i].burst;
        avgwt += p[i].wt;
        avgtat += p[i].tat;
        printf("P%d\t%d\t%d\t%d\n",p[i].pid ,p[i].compt, p[i].tat, p[i].wt);
    }
    printf("\nAverage Waiting Time     = %.2f", avgwt / n);
    printf("\nAverage Turnaround Time  = %.2f\n", avgtat / n);
    return 0;
}

