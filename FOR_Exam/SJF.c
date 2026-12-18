#include <stdio.h>
int main() {
    int n, i, t = 0, done = 0, pick, min;
    int at[20], bt[20], ct[20], tat[20], wt[20], fin[20] = {0};
    float sumTat = 0, sumWt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("P%d arrival time and burst time: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
    }

    while (done < n) {
        pick = -1;
        min = 9999;
        for (i = 0; i < n; i++) { /* find shortest ready job */
            if (fin[i] == 0 && at[i] <= t && bt[i] < min) {
                min = bt[i];
                pick = i;
            }
        }
        if (pick == -1) { /* nobody ready: CPU idle */
            t++;
            continue;
        }
        t = t + bt[pick]; /* run to completion */
        ct[pick] = t;
        tat[pick] = ct[pick] - at[pick];
        wt[pick] = tat[pick] - bt[pick];
        sumTat += tat[pick];
        sumWt += wt[pick];
        fin[pick] = 1;
        done++;
        printf("t=%d: P%d finished\n", t, pick + 1);
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage TAT = %.2f\n", sumTat / n);
    printf("Average WT = %.2f\n", sumWt / n);
    return 0;
}