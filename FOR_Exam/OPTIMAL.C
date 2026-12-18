#include <stdio.h>
#define MAX_PAGES 100
#define MAX_FRAMES 20

void main() {
    int pages[MAX_PAGES], frames[MAX_FRAMES];
    int n, frameCount, i, j, k, faults = 0, hits = 0;
    clrscr();

    printf("Number of page references: ");
    scanf("%d", &n);

    printf("Enter %d page numbers separated by spaces: ", n);
    for (i = 0; i < n; i++) {
	scanf("%d", &pages[i]);
    }

    printf("Number of frames: ");
    scanf("%d", &frameCount);

    for (i = 0; i < frameCount; i++) frames[i] = -1;

    printf("\n--- Optimal ---\n");
    for (i = 0; i < n; i++) {
	int page = pages[i], found = 0;

	for (j = 0; j < frameCount; j++) {
	    if (frames[j] == page) {
		found = 1;
		break;
	    }
	}

	if (found) {
	    hits++;
	    printf("Page %d: HIT   ", page);
	} else {
	    int victim = -1, farthest = -1;
	    faults++;

	    // Pehla khali frame shodhho
	    for (j = 0; j < frameCount; j++) {
		if (frames[j] == -1) {
		    victim = j;
		    break;
		}
	    }

	    // Jo khali na hoy, to future ma sabthi moda use thavanu page kadho
	    if (victim == -1) {
		for (j = 0; j < frameCount; j++) {
		    int nextUse = n; // Jo fari kyarey na vapray to 'n'
		    for (k = i + 1; k < n; k++) {
			if (pages[k] == frames[j]) {
			    nextUse = k;
			    break;
			}
		    }
		    if (nextUse > farthest) {
			farthest = nextUse;
			victim = j;
		    }
		}
	    }

	    frames[victim] = page;
	    printf("Page %d: FAULT ", page);
	}

	printf("[ ");
	for (k = 0; k < frameCount; k++) {
	    if (frames[k] == -1) printf("- ");
	    else printf("%d ", frames[k]);
	}
	printf("]\n");
    }

    printf("Optimal totals: Page faults = %d, Hits = %d\n", faults, hits);
    getch();
}