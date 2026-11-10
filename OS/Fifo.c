#include <stdio.h>

#define MAX 50

// Read the reference string and number of frames
void acceptData(int pages[], int *n, int *frames){
    int i;

    printf("Enter number of pages: ");
    scanf("%d", n);

    printf("Enter the reference string:\n");
    for (i = 0; i < *n; i++){
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", frames);
}

// Check if a page is already present in the frames
int isPresent(int frame[], int frames, int page){
    int i;

    for (i = 0; i < frames; i++){
        if (frame[i] == page)
            return 1;
    }
    return 0;
}

// Print the current contents of the frames
void displayFrames(int frame[], int frames){
    int i;

    for (i = 0; i < frames; i++){
        if (frame[i] == -1)
            printf("- ");
        else
            printf("%d ", frame[i]);
    }
}

// FIFO page replacement
void fifo(int pages[], int n, int frames){
    int frame[MAX];
    int i, next = 0;      // 'next' points to the oldest page (first in)
    int faults = 0, hits = 0;

    // all frames are empty at start
    for (i = 0; i < frames; i++){
        frame[i] = -1;
    }

    printf("\nPage\tFrames\t\tResult\n");

    for (i = 0; i < n; i++){
        printf("%d\t", pages[i]);

        if (isPresent(frame, frames, pages[i])){
            hits++;
            displayFrames(frame, frames);
            printf("\t\tHit\n");
        }
        else{
            faults++;

            // replace the oldest page, then move to the next frame (circular)
            frame[next] = pages[i];
            next = (next + 1) % frames;

            displayFrames(frame, frames);
            printf("\t\tFault\n");
        }
    }

    printf("\nTotal Pages       = %d", n);
    printf("\nTotal Page Faults = %d", faults);
    printf("\nTotal Page Hits   = %d", hits);
}   
int main(){
    int pages[MAX];
    int n = 0, frames = 0;

    acceptData(pages, &n, &frames);

    if (n <= 0 || frames <= 0){
        printf("Invalid input!\n");
        return 1;
    }

    fifo(pages, n, frames);

    return 0;
}
