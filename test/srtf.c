#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    int at[20], bt[20], rt[20], wt[20], tat[20], pid[20];
    int completed = 0, time = 0;
    int min_rt, idx;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", pid[i]);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i]; // remaining time
    }

    while(completed < n) {
        min_rt = INT_MAX;
        idx = -1;

        for(int i = 0; i < n; i++) {
            if(at[i] <= time && rt[i] > 0 && rt[i] < min_rt) {
                min_rt = rt[i];
                idx = i;
            }
        }

        if(idx == -1) {
            time++; // CPU idle
        } else {
            rt[idx]--;   // execute 1 unit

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

    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);

    return 0;
}
