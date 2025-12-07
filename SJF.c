#include <stdio.h>
#include <limits.h>
struct Process
{
    int pid;
    int arrival;
    int burst;
    int compt;
    int wt;
    int tat;
    int finish;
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
        p[i].finish = 0;
    }

    // gantt chart
    printf("\nGantt Chart:\n\n");
    int current_time = 0, completed = 0;
    printf("%d", current_time);
    while(completed < n)
    {
        int ind = -1;
        int minburst = INT_MAX;
        for(int i = 1; i <= n; i++)
        {
            if(!p[i].finish && p[i].arrival <= current_time)
            {
                if(minburst > p[i].burst)
                {
                    ind = i;
                    minburst = p[i].burst;
                }
            }
        }
        if(ind == -1)
        {
            current_time++;
            continue;
        }
        printf(" - P%d - ", p[ind].pid);

        p[ind].finish = 1;
        completed++;
        current_time += p[ind].burst;
        p[ind].compt = current_time;
        p[ind].tat = p[ind].compt - p[ind].arrival;
        p[ind].wt = p[ind].tat - p[ind].burst;
        printf("%d", current_time);
    }
    float avgwt = 0, avgtat = 0;
    printf("\n\nPID\tCT\tTAT\tWT\n");
    for(int i = 1; i <= n; i++)
    {
        avgwt += p[i].wt;
        avgtat += p[i].tat;
        printf("P%d\t%d\t%d\t%d\n",p[i].pid ,p[i].compt, p[i].tat, p[i].wt);
    }
    printf("\nAverage Waiting Time     = %.2f", avgwt / n);
    printf("\nAverage Turnaround Time  = %.2f\n", avgtat / n);
    return 0;
}


