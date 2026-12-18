#include <stdio.h>
#include <conio.h>

int data = 10;
int mutex = 0;
int inside = 0;

void reader_enter() {
    if (mutex == 1) {
        printf("  Reader must WAIT: mutex is locked.\n");
        return;
    }
    mutex = 1;
    inside = 1;
    printf("  Reader ENTERED. Read data = %d\n", data);
}
void reader_leave() {
    if (inside != 1) {
        printf("  No reader is inside.\n");
        return;
    }
    mutex = 0;
    inside = 0;
    printf("  Reader LEFT. Mutex unlocked.\n");
}
void writer_enter() {
    if (mutex == 1) {
        printf("  Writer must WAIT: mutex is locked.\n");
        return;
    }
    mutex = 1;
    inside = 2;
    data = data + 10;
    printf("  Writer ENTERED. data updated to %d\n", data);
}
void writer_leave() {
    if (inside != 2) {
        printf("  No writer is inside.\n");
        return;
    }
    mutex = 0;
    inside = 0;
    printf("  Writer LEFT. Mutex unlocked.\n");
}
void show() {
    printf("  data=%d mutex=%d inside=", data, mutex);
    if (inside == 0) printf("nobody\n");
    else if (inside == 1) printf("reader\n");
    else printf("writer\n");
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
