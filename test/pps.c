#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    int at[20], bt[20], rt[20], pr[20], wt[20], tat[20], pid[20];
    int completed = 0, time = 0;
    int idx, highest_pr;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter Arrival Time, Burst Time and Priority for P%d: ", pid[i]);
        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
        rt[i] = bt[i]; // remaining time
    }

    while(completed < n) {
        idx = -1;
        highest_pr = INT_MAX;

        for(int i = 0; i < n; i++) {
            if(at[i] <= time && rt[i] > 0) {
                if(pr[i] < highest_pr) {
                    highest_pr = pr[i];
                    idx = i;
                }
            }
        }

        if(idx == -1) {
            time++; // CPU idle
        } else {
            rt[idx]--; // execute 1 unit

            if(rt[idx] == 0) {
                completed++;
                int finish_time = time + 1;
                tat[idx] = finish_time - at[idx];
                wt[idx] = tat[idx] - bt[idx];

                avg_wt += wt[idx];
                avg_tat += tat[idx];
            }
            time++;
        }
    }

    avg_wt /= n;
    avg_tat /= n;

    printf("\nProcess\tAT\tBT\tPR\tWT\tTAT\n");
    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], pr[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);

    return 0;
}
