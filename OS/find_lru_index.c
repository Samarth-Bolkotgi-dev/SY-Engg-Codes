#include <stdio.h>

#define MAX 20

// Read the last used time of each frame
void acceptTimes(int lastUsed[], int n){
    int i;

    printf("Enter last used time of each frame:\n");
    for (i = 0; i < n; i++){
        printf("Frame %d: ", i);
        scanf("%d", &lastUsed[i]);
    }
}

// Return the index of the frame with the smallest last used time
int findLRU(int lastUsed[], int n){
    int i, pos = 0;

    for (i = 1; i < n; i++){
        if (lastUsed[i] < lastUsed[pos]){
            pos = i;
        }
    }

    return pos;
}

int main(){
    int lastUsed[MAX];
    int n, lru;

    printf("Enter number of frames: ");
    scanf("%d", &n);

    acceptTimes(lastUsed, n);

    lru = findLRU(lastUsed, n);

    printf("\nLeast Recently Used frame index = %d\n", lru);
    printf("Its last used time = %d\n", lastUsed[lru]);

    return 0;
}
