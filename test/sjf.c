#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    int at[20], bt[20], wt[20], tat[20], pid[20];
    int completed[20] = {0};
    int time = 0, completed_count = 0;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", pid[i]);
        scanf("%d %d", &at[i], &bt[i]);
    }

    while(completed_count < n) {
        int idx = -1;
        int min_bt = INT_MAX;

        for(int i = 0; i < n; i++) {
            if(at[i] <= time && completed[i] == 0) {
                if(bt[i] < min_bt) {
                    min_bt = bt[i];
                    idx = i;
                }
            }
        }

        if(idx == -1) {
            time++;   // CPU idle
        } else {
            wt[idx] = time - at[idx];
            time += bt[idx];
            tat[idx] = wt[idx] + bt[idx];
            completed[idx] = 1;
            completed_count++;

            avg_wt += wt[idx];
            avg_tat += tat[idx];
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
