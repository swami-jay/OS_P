#include <stdio.h>
int main() {
    int n, i, t = 0, done = 0, pick, best;
    int at[20], bt[20], pr[20], ct[20], tat[20], wt[20];
    int fin[20] = {0};
    float sumTat = 0, sumWt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("P%d arrival, burst, priority: ", i + 1);
        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
    }

    while (done < n) {
        pick = -1;
        best = 9999; /* smaller number = higher priority */
        for (i = 0; i < n; i++) {
            if (fin[i] == 0 && at[i] <= t && pr[i] < best) {
                best = pr[i];
                pick = i;
            }
        }
        if (pick == -1) { t++; continue; } /* idle */
        printf("t=%d: P%d runs (priority %d)\n", t, pick + 1, pr[pick]);
        t = t + bt[pick]; /* non-preemptive: run fully */
        ct[pick] = t;
        tat[pick] = ct[pick] - at[pick];
        wt[pick] = tat[pick] - bt[pick];
        sumTat += tat[pick];
        sumWt += wt[pick];
        fin[pick] = 1;
        done++;
    }

    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], pr[i], ct[i], tat[i], wt[i]);

    printf("\nAverage TAT = %.2f\n", sumTat / n);
    printf("Average WT = %.2f\n", sumWt / n);
    return 0;
}