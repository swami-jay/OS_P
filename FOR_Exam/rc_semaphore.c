#include <stdio.h>
#include <conio.h>

int balance = 100;
int sem = 1;

void wait_sem(int *s) { *s = *s - 1; }
void signal_sem(int *s) { *s = *s + 1; }

void status() {
    printf("  [balance=%d sem=%d]\n", balance, sem);
}

void race_without_sem() {
    int tempA, tempB;
    printf("\n  Initial balance = %d\n", balance);
    /* Semaphore vagar banne ek sathe Critical Section ma jay che */
    tempA = balance;
    tempB = balance;
    printf("  Thread A reads %d, adds 20\n", tempA);
    printf("  Thread B reads %d, subtracts 10\n", tempB);
    balance = tempA + 20;
    balance = tempB - 10; /* Lost update! */
    printf("  Final balance = %d (WRONG! Expected 110)\n", balance);
}

void safe_with_sem() {
    /* Thread A */
    wait_sem(&sem);
    printf("  Thread A entered (sem=%d)\n", sem);
    balance = balance + 20;
    printf("  Thread A updated balance to %d\n", balance);
    signal_sem(&sem);
    printf("  Thread A left (sem=%d)\n", sem);

    /* Thread B */
    wait_sem(&sem);
    printf("  Thread B entered (sem=%d)\n", sem);
    balance = balance - 10;
    printf("  Thread B updated balance to %d\n", balance);
    signal_sem(&sem);
    printf("  Thread B left (sem=%d)\n", sem);

    printf("  Final balance = %d (CORRECT!)\n", balance);
}

void main() {
    int ch;
    clrscr();
    do {
        printf("\n1.Race(No Sem) 2.Safe(With Sem) 3.Reset 4.Status 5.Exit: ");
        scanf("%d", &ch);
        if (ch == 1) race_without_sem();
        else if (ch == 2) safe_with_sem();
        else if (ch == 3) { balance = 100; printf("  Balance reset to 100.\n"); }
        else if (ch == 4) status();
    } while (ch != 5);
    getch();
}