#include <stdio.h>
#define P 5 // 5 processes
#define R 3 // 3 resources: A, B, C

void main() {
    int allocation[P][R] = {
	{0, 1, 0}, // P1
	{2, 0, 0}, // P2
	{3, 0, 2}, // P3
	{2, 1, 1}, // P4
	{0, 0, 2}  // P5
    };
    int max[P][R] = {
	{7, 5, 3}, // P1
	{3, 2, 2}, // P2
	{9, 0, 2}, // P3
	{4, 2, 2}, // P4
	{5, 3, 3}  // P5
    };
    int available[R] = {3, 3, 2};

    int need[P][R];
    int work[R];
    int finish[P] = {0}; // 0 = baki, 1 = puru
    int safe[P];
    int i, j, count = 0, found;
    clrscr();

    // STEP 1: Calculate Need = Max - Allocation
    for (i = 0; i < P; i++) {
	for (j = 0; j < R; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    // STEP 2: Copy Available into Work
    for (j = 0; j < R; j++) {
        work[j] = available[j];
    }

    // STEP 3: Safety Check Loop
    while (count < P) {
        found = 0;
        for (i = 0; i < P; i++) {
            if (finish[i] == 0) {
                int canFinish = 1;
                for (j = 0; j < R; j++) {
                    if (need[i][j] > work[j]) {
                        canFinish = 0;
                        break;
                    }
                }
                if (canFinish == 1) {
                    for (j = 0; j < R; j++) {
                        work[j] += allocation[i][j]; // Resources pachha Work ma umero
                    }
                    safe[count] = i;
                    count++;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            break; // Koi process puri nathi thai shakti
        }
    }

    // STEP 4: Print Result
    if (count == P) {
        printf("System is in a SAFE state.\n");
        printf("Safe Sequence: ");
        for (i = 0; i < P; i++) {
            printf("P%d", safe[i] + 1);
            if (i < P - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("System is in an UNSAFE state.\n");
        printf("No complete safe sequence exists.\n");
    }
    getch();
}