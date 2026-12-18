#include <stdio.h>
#include <conio.h>
#define N 5

int forks[N];
int state[N];

void pick(int p) {
    int left = p, right = (p + 1) % N;
    if (state[p] == 1) {
        printf("  P%d is already eating.\n", p + 1);
        return;
    }
    if (forks[left] == 1) {
        printf("  P%d waits: fork %d is locked.\n", p + 1, left + 1);
        return;
    }
    forks[left] = 1;
    if (forks[right] == 1) {
        forks[left] = 0;
        printf("  P%d waits: fork %d is locked.\n",
               p + 1, right + 1);
        printf("  P%d unlocks fork %d (no deadlock).\n",
               p + 1, left + 1);
        return;
    }
    forks[right] = 1;
    state[p] = 1;
    printf("  P%d locks forks %d,%d: EATING.\n",
           p + 1, left + 1, right + 1);
}
void put(int p) {
    if (state[p] != 1) {
        printf("  P%d is not eating.\n", p + 1);
        return;
    }
    forks[p] = 0;
    forks[(p + 1) % N] = 0;
    state[p] = 0;
    printf("  P%d unlocks forks, THINKING.\n", p + 1);
}
void show() {
    int i;
    for (i = 0; i < N; i++) {
        printf("  P%d ", i + 1);
        printf("%-8s", state[i] ? "EATING" : "THINKING");
        printf(" fork%d %s\n", i + 1, forks[i] ? "locked" : "free");
    }
}
void main() {
    int ch, p;
    clrscr();
    do {
        printf("1.Pick up 2.Put down 3.Show 4.Exit: ");
        scanf("%d", &ch);
        if (ch == 1 || ch == 2) {
            printf("Philosopher (1-5): ");
            scanf("%d", &p);
            if (p < 1 || p > N) printf("  Invalid number.\n");
            else if (ch == 1) pick(p - 1);
            else put(p - 1);
        }
        else if (ch == 3) show();
    } while (ch != 4);
    getch();
}
