#include <stdio.h>

#define MAX 50

int pages[MAX];   // reference string
int n = 0;        // number of pages in reference string
int frames = 0;   // number of frames

// Read the reference string and number of frames
void acceptData(){
    int i;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter the reference string:\n");
    for (i = 0; i < n; i++){
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &frames);
}

// LRU page replacement
void lru(){
    int frame[MAX];     // pages currently in memory
    int lastUsed[MAX];  // time when each frame was last used
    int i, j;
    int faults = 0, hits = 0;
    int found, pos, oldest;

    if (n == 0 || frames <= 0){
        printf("Please enter data first (option 1).\n");
        return;
    }

    // all frames are empty at start
    for (i = 0; i < frames; i++){
        frame[i] = -1;
        lastUsed[i] = -1;
    }

    printf("\nPage\tFrames\t\tResult\n");

    for (i = 0; i < n; i++){
        found = 0;

        // 1. Check if page is already in a frame (HIT)
        for (j = 0; j < frames; j++){
            if (frame[j] == pages[i]){
                found = 1;
                pos = j;
                break;
            }
        }

        if (found){
            hits++;
            lastUsed[pos] = i;      // update its recent use time
        }
        else{
            faults++;

            // 2. Look for an empty frame
            pos = -1;
            for (j = 0; j < frames; j++){
                if (frame[j] == -1){
                    pos = j;
                    break;
                }
            }

            // 3. No empty frame: replace the least recently used page
            if (pos == -1){
                pos = 0;
                oldest = lastUsed[0];
                for (j = 1; j < frames; j++){
                    if (lastUsed[j] < oldest){
                        oldest = lastUsed[j];
                        pos = j;
                    }
                }
            }

            frame[pos] = pages[i];
            lastUsed[pos] = i;
        }

        // print current state of frames
        printf("%d\t", pages[i]);
        for (j = 0; j < frames; j++){
            if (frame[j] == -1)
                printf("- ");
            else
                printf("%d ", frame[j]);
        }
        printf("\t\t%s\n", found ? "Hit" : "Fault");
    }

    printf("\nTotal Page Faults = %d", faults);
    printf("\nTotal Page Hits   = %d\n", hits);
}

int main(){
    int choice;

    do{
        printf("\n--- LRU Page Replacement ---\n");
        printf("1. Enter data\n");
        printf("2. Run LRU\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice){
            case 1:
                acceptData();
                break;
            case 2:
                lru();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}
