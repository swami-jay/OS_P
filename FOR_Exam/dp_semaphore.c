#include <stdio.h>
#include <conio.h>
#define N 5

int forks[N] = {1, 1, 1, 1, 1};
int state[N];
char *names[3] = {"THINKING", "HUNGRY  ", "EATING  "};

void wait_sem(int *s) { *s = *s - 1; }
void signal_sem(int *s) { *s = *s + 1; }

void test(int p) {
    int left = p, right = (p + 1) % N;
    if (state[p] == 1 && forks[left] && forks[right]) {
        wait_sem(&forks[left]);
        wait_sem(&forks[right]);
        state[p] = 2;
        printf("  P%d gets forks %d,%d: EATING.\n",
               p + 1, left + 1, right + 1);
    }
}
void pick(int p) {
    if (state[p] != 0) {
        printf("  P%d is already hungry or eating.\n", p + 1);
        return;
    }
    state[p] = 1;
    printf("  P%d is HUNGRY.\n", p + 1);
    test(p);
    if (state[p] == 1)
        printf("  P%d BLOCKED: forks not free.\n", p + 1);
}
void put(int p) {
    if (state[p] != 2) {
        printf("  P%d is not eating.\n", p + 1);
        return;
    }
    signal_sem(&forks[p]);
    signal_sem(&forks[(p + 1) % N]);
    state[p] = 0;
    printf("  P%d puts down forks, THINKING.\n", p + 1);
    test((p + N - 1) % N);
    test((p + 1) % N);
}
void show() {
    int i;
    for (i = 0; i < N; i++)
        printf("  P%d %s fork%d=%d\n", i + 1,
               names[state[i]], i + 1, forks[i]);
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
