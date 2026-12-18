#include <stdio.h>
int main() {
    int n, i, t = 0, done = 0, pick, min, last = -1;
    int at[20], bt[20], rem[20], ct[20], tat[20], wt[20];
    float sumTat = 0, sumWt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("P%d arrival time and burst time: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        rem[i] = bt[i]; /* remaining = full burst */
    }

    printf("\nGantt: ");
    while (done < n) {
        pick = -1;
        min = 9999;
        for (i = 0; i < n; i++) { /* smallest remaining time */
            if (at[i] <= t && rem[i] > 0 && rem[i] < min) {
                min = rem[i];
                pick = i;
            }
        }
        if (pick == -1) { t++; continue; } /* idle */
        if (pick != last) { /* print only on a switch */
            printf("| t=%d P%d ", t, pick + 1);
            last = pick;
        }
        rem[pick]--; /* run exactly 1 time unit */
        t++;
        if (rem[pick] == 0) { /* process finished */
            ct[pick] = t;
            tat[pick] = ct[pick] - at[pick];
            wt[pick] = tat[pick] - bt[pick];
            sumTat += tat[pick];
            sumWt += wt[pick];
            done++;
        }
    }
    printf("| t=%d\n", t);

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage TAT = %.2f\n", sumTat / n);
    printf("Average WT = %.2f\n", sumWt / n);
    return 0;
}