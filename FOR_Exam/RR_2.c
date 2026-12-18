#include <stdio.h>

void addArrivals(int n, int t, int at[], int inq[], int q[], int *rear) {
    int i;
    for (i = 0; i < n; i++) {
        if (at[i] <= t && inq[i] == 0) {
            q[*rear] = i; /* join the ready queue */
            (*rear)++;
            inq[i] = 1;
        }
    }
}

int main() {
    int n, i, tq, t = 0, done = 0, run, cur;
    int at[20], bt[20], rem[20], ct[20], tat[20], wt[20];
    int inq[20] = {0};
    int q[200], front = 0, rear = 0;
    float sumTat = 0, sumWt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("P%d arrival time and burst time: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        rem[i] = bt[i];
    }
    printf("Enter time quantum: ");
    scanf("%d", &tq);

    printf("\nGantt: ");
    addArrivals(n, t, at, inq, q, &rear);
    while (done < n) {
        if (front == rear) { /* queue empty: CPU idle */
            t++;
            addArrivals(n, t, at, inq, q, &rear);
            continue;
        }
        cur = q[front++]; /* take head of queue */
        run = (rem[cur] < tq) ? rem[cur] : tq;
        printf("| t=%d P%d ", t, cur + 1);
        t = t + run;
        rem[cur] = rem[cur] - run;
        addArrivals(n, t, at, inq, q, &rear); /* new arrivals first */
        if (rem[cur] > 0) {
            q[rear++] = cur; /* unfinished: back of queue */
        } else {
            ct[cur] = t;
            tat[cur] = ct[cur] - at[cur];
            wt[cur] = tat[cur] - bt[cur];
            sumTat += tat[cur];
            sumWt += wt[cur];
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