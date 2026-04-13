#include <stdio.h>
#include <stdlib.h>
 
#define MAX 100
 
typedef struct
{
    int pid, burst_time, waiting_time, tat;
} 
Process;
 
void print_table(Process p[], int n);
void print_gantt_chart(Process p[], int n);
 
int main()
{
    Process p[MAX];
    int i, j, n;
    int sum_waiting_time = 0, sum_tat;
    printf("Enter total number of process: \n");
    scanf("%d", &n);
    printf("Enter burst time for each process:\n");
    for(i=0; i<n; i++) 
    {
        p[i].pid = i+1;
        printf("P[%d] : ", i+1);
        scanf("%d", &p[i].burst_time);
        p[i].waiting_time = p[i].tat = 0;
    }
 
    p[0].tat = p[0].burst_time;
 
    for(i=1; i<n; i++) 
    {
        p[i].waiting_time = p[i-1].waiting_time + p[i-1].burst_time;
        p[i].tat = p[i].waiting_time + p[i].burst_time;
    }
 
    for(i=0; i<n; i++) 
    {
            sum_waiting_time += p[i].waiting_time;
            sum_tat += p[i].tat;
    }
 
    // print table
    printf("\n");
    print_table(p, n);
    printf("\n");
    printf("Total Waiting Time: %-2d\n", sum_waiting_time);
    printf("Average Waiting Time: %-2.2lf\n", (double)sum_waiting_time / (double) n);
    printf("Total Turnaround Time: %-2d\n", sum_tat);
    printf("Average Turnaround Time: %-2.2lf\n", (double)sum_tat / (double) n);

    printf("\nGANTT CHART");
    printf("\n***********\n");
    print_gantt_chart(p, n);
    return 0;
}
 
 
void print_table(Process p[], int n)
{
    int i;
 
    printf("+-----+------------+--------------+-----------------+\n");
    printf("| PID | Burst Time | Waiting Time | Turnaround Time |\n");
    printf("+-----+------------+--------------+-----------------+");
 
    for(i=0; i<n; i++) {
        printf("\n| %2d  |     %2d     |      %2d      |        %2d       |"
               , p[i].pid, p[i].burst_time, p[i].waiting_time, p[i].tat );
        printf("\n+-----+------------+--------------+-----------------+");
    }
 
}
 
 
void print_gantt_chart(Process p[], int n)
{
    int i, j;
    printf(" ");
    for(i=0; i<n; i++) 
    {
        for(j=0; j<p[i].burst_time; j++) printf("--");
        printf(" ");
    }
    printf("\n|");
 
    for(i=0; i<n; i++) 
    {
        for(j=0; j<p[i].burst_time - 1; j++) printf(" ");
        printf("P%d", p[i].pid);
        for(j=0; j<p[i].burst_time - 1; j++) printf(" ");
        printf("|");
    }
    printf("\n ");
    for(i=0; i<n; i++) 
    {
        for(j=0; j<p[i].burst_time; j++) printf("--");
        printf(" ");
    }
    printf("\n");
 
    printf("0");
    for(i=0; i<n; i++) 
    {
        for(j=0; j<p[i].burst_time; j++) printf("  ");
        if(p[i].tat > 9) printf("\b"); 
        printf("%d", p[i].tat);
    }
    printf("\n");
 
}
