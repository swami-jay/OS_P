#include <stdio.h>
#include <conio.h>

int data = 10;
int mutex = 1, wrt = 1, readcount = 0;

void wait_sem(int *s) { *s = *s - 1; }
void signal_sem(int *s) { *s = *s + 1; }

void reader_enter() {
    if (wrt == 0 && readcount == 0) {
        printf("  Reader BLOCKED: writer is writing.\n");
        return;
    }
    wait_sem(&mutex);
    readcount++;
    if (readcount == 1)
        wait_sem(&wrt);
    signal_sem(&mutex);
    printf("  Reader ENTERED. Read data = %d\n", data);
    printf("  Readers inside = %d\n", readcount);
}
void reader_leave() {
    if (readcount == 0) {
        printf("  No reader is inside.\n");
        return;
    }
    wait_sem(&mutex);
    readcount--;
    if (readcount == 0)
        signal_sem(&wrt);
    signal_sem(&mutex);
    printf("  Reader LEFT. Readers inside = %d\n", readcount);
}
void writer_enter() {
    if (wrt == 0) {
        printf("  Writer BLOCKED: resource in use.\n");
        return;
    }
    wait_sem(&wrt);
    data = data + 10;
    printf("  Writer ENTERED. data updated to %d\n", data);
}
void writer_leave() {
    if (wrt == 1 || readcount > 0) {
        printf("  No writer is inside.\n");
        return;
    }
    signal_sem(&wrt);
    printf("  Writer LEFT.\n");
}
void show() {
    printf("  data=%d mutex=%d wrt=%d readcount=%d\n",
           data, mutex, wrt, readcount);
}
void main() {
    int ch;
    clrscr();
    do {
        printf("1.R-in 2.R-out 3.W-in 4.W-out 5.Show 6.Exit: ");
        scanf("%d", &ch);
        if (ch == 1) reader_enter();
        else if (ch == 2) reader_leave();
        else if (ch == 3) writer_enter();
        else if (ch == 4) writer_leave();
        else if (ch == 5) show();
    } while (ch != 6);
    getch();
}
