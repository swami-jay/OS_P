#include <stdio.h>
#define MAX_PAGES 100
#define MAX_FRAMES 20

void main() {
    int pages[MAX_PAGES], frames[MAX_FRAMES], lastUsed[MAX_FRAMES];
    int n, frameCount, i, j, k, faults = 0, hits = 0, clock = 0;
    clrscr();

    printf("Number of page references: ");
    scanf("%d", &n);

    printf("Enter %d page numbers separated by spaces: ", n);
    for (i = 0; i < n; i++) {
	scanf("%d", &pages[i]);
    }

    printf("Number of frames: ");
    scanf("%d", &frameCount);

    for (i = 0; i < frameCount; i++) {
	frames[i] = -1;
	lastUsed[i] = -1;
    }

    printf("\n--- LRU ---\n");
    for (i = 0; i < n; i++) {
	int page = pages[i], found = -1;
	clock++;

	for (j = 0; j < frameCount; j++) {
	    if (frames[j] == page) {
		found = j;
		break;
	    }
	}

	if (found != -1) {
	    hits++;
	    lastUsed[found] = clock;
	    printf("Page %d: HIT   ", page);
	} else {
	    int victim = -1;
	    faults++;

	    // Pehla khali frame shodhho
	    for (j = 0; j < frameCount; j++) {
		if (frames[j] == -1) {
		    victim = j;
		    break;
		}
	    }

	    // Jo khali na hoy, to sabthi juni lastUsed time valo frame kadho
	    if (victim == -1) {
		victim = 0;
		for (j = 1; j < frameCount; j++) {
		    if (lastUsed[j] < lastUsed[victim])
			victim = j;
		}
	    }

	    frames[victim] = page;
	    lastUsed[victim] = clock;
	    printf("Page %d: FAULT ", page);
	}

	printf("[ ");
	for (k = 0; k < frameCount; k++) {
	    if (frames[k] == -1) printf("- ");
	    else printf("%d ", frames[k]);
	}
	printf("]\n");
    }

    printf("LRU totals: Page faults = %d, Hits = %d\n", faults, hits);
    getch();
}