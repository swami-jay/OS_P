#include <stdio.h>

int main(void) {
    int p, r, i, j, count = 0, found;
    int allocation[20][20], max[20][20], need[20][20];
    int available[20], work[20], finish[20] = {0}, safe[20];

    // 1. User pase thi number of processes & resources lo
    printf("Enter number of processes: ");
    scanf("%d", &p);
    printf("Enter number of resource types: ");
    scanf("%d", &r);

    // 2. Allocation Matrix input lo
    printf("\nEnter Allocation Matrix (%d x %d):\n", p, r);
    for (i = 0; i < p; i++) {
        for (j = 0; j < r; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    // 3. Max Matrix input lo
    printf("\nEnter Max Matrix (%d x %d):\n", p, r);
    for (i = 0; i < p; i++) {
        for (j = 0; j < r; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    // 4. Available Resources input lo
    printf("\nEnter Available Resources (%d values):\n", r);
    for (j = 0; j < r; j++) {
        scanf("%d", &available[j]);
        work[j] = available[j]; // Copy Available into Work
    }

    // STEP 1: Calculate Need = Max - Allocation
    for (i = 0; i < p; i++) {
        for (j = 0; j < r; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    // STEP 2: Safety Check Loop
    while (count < p) {
        found = 0;
        for (i = 0; i < p; i++) {
            if (finish[i] == 0) {
                int canFinish = 1;
                for (j = 0; j < r; j++) {
                    if (need[i][j] > work[j]) {
                        canFinish = 0;
                        break;
                    }
                }
                if (canFinish == 1) {
                    for (j = 0; j < r; j++) {
                        work[j] += allocation[i][j];
                    }
                    safe[count] = i;
                    count++;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            break;
        }
    }

    // STEP 3: Print Result
    if (count == p) {
        printf("\nSystem is in a SAFE state.\n");
        printf("Safe Sequence: ");
        for (i = 0; i < p; i++) {
            printf("P%d", safe[i] + 1);
            if (i < p - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("\nSystem is in an UNSAFE state.\n");
        printf("No complete safe sequence exists.\n");
    }

    return 0;
}