#include <stdio.h>
#include <conio.h>

int balance = 100;
int mutex = 0;

void lock() {
    mutex = 1;
    printf("  [mutex locked]\n");
}
void unlock() {
    mutex = 0;
    printf("  [mutex unlocked]\n");
}

void race_without_mutex() {
    int tempA, tempB;
    printf("\n  Initial balance = %d\n", balance);
    /* Banne threads ek sathe juni value vache che */
    tempA = balance;
    tempB = balance;
    printf("  Thread A reads %d, adds 20\n", tempA);
    printf("  Thread B reads %d, subtracts 10\n", tempB);
    balance = tempA + 20;
    balance = tempB - 10; /* Thread A no update overwrite (lost) thai gayo! */
    printf("  Final balance = %d (WRONG! Expected 110)\n", balance);
}

void safe_with_mutex() {
    /* Thread A */
    lock();
    balance = balance + 20;
    printf("  Thread A updated balance to %d\n", balance);
    unlock();

    /* Thread B */
    lock();
    balance = balance - 10;
    printf("  Thread B updated balance to %d\n", balance);
    unlock();

    printf("  Final balance = %d (CORRECT!)\n", balance);
}

void show() {
    printf("  balance=%d mutex=%d\n", balance, mutex);
}

void main() {
    int ch;
    clrscr();
    do {
        printf("\n1.Race(No Lock) 2.Safe(With Mutex) 3.Reset 4.Show 5.Exit: ");
        scanf("%d", &ch);
        if (ch == 1) race_without_mutex();
        else if (ch == 2) safe_with_mutex();
        else if (ch == 3) { balance = 100; printf("  Balance reset to 100.\n"); }
        else if (ch == 4) show();
    } while (ch != 5);
    getch();
}