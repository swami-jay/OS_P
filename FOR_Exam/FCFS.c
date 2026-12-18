#include <stdio.h>
int main() {
    int n, i, j, t = 0, tmp;
    int pid[20], at[20], bt[20], ct[20], tat[20], wt[20];
    float sumTat = 0, sumWt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("P%d arrival time and burst time: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
    }

    /* sort by arrival time (bubble sort) */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (at[j] > at[j + 1]) {
                tmp = at[j]; at[j] = at[j + 1]; at[j + 1] = tmp;
                tmp = bt[j]; bt[j] = bt[j + 1]; bt[j + 1] = tmp;
                tmp = pid[j]; pid[j] = pid[j + 1]; pid[j + 1] = tmp;
            }
        }
    }

    /* run processes one after another */
    for (i = 0; i < n; i++) {
        if (t < at[i]) t = at[i]; /* CPU idle until arrival */
        t = t + bt[i];
        ct[i] = t;
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        sumTat += tat[i];
        sumWt += wt[i];
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage TAT = %.2f\n", sumTat / n);
    printf("Average WT = %.2f\n", sumWt / n);
    return 0;
}