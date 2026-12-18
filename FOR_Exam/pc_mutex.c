#include <stdio.h>
#include <conio.h>
#define SIZE 3

int buffer[SIZE];
int front = 0, rear = 0, count = 0;
int mutex = 0;
int item = 1;

void lock() {
    mutex = 1;
    printf("  [mutex locked]\n");
}
void unlock() {
    mutex = 0;
    printf("  [mutex unlocked]\n");
}
void produce() {
    lock();
    if (count == SIZE)
        printf("  Buffer FULL. Producer cannot add.\n");
    else {
        buffer[rear] = item;
        printf("  Produced item %d\n", item);
        item++;
        rear = (rear + 1) % SIZE;
        count++;
    }
    unlock();
}
void consume() {
    lock();
    if (count == 0)
        printf("  Buffer EMPTY. Consumer cannot take.\n");
    else {
        printf("  Consumed item %d\n", buffer[front]);
        front = (front + 1) % SIZE;
        count--;
    }
    unlock();
}
void show() {
    int i, k = front;
    printf("  Buffer: ");
    for (i = 0; i < count; i++) {
        printf("%d ", buffer[k]);
        k = (k + 1) % SIZE;
    }
    printf("| items = %d\n", count);
}
void main() {
    int ch;
    clrscr();
    do {
        printf("1.Produce 2.Consume 3.Show 4.Exit: ");
        scanf("%d", &ch);
        if (ch == 1) produce();
        else if (ch == 2) consume();
        else if (ch == 3) show();
    } while (ch != 4);
    getch();
}
