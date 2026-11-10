#include <stdio.h>
int main() {
    int n, i, j, t, at[20], bt[20], p[20], ct[20], tat[20], wt[20];
    int g[500], T = 0;                   // g[] = process running at each time unit (-1 = idle)
    float tw = 0, tt = 0;
    printf("Enter n: "); scanf("%d", &n);
    for (i = 0; i < n; i++) {
        p[i] = i+1;
        printf("P%d arrival & burst: ", i+1);
        scanf("%d %d", &at[i], &bt[i]);
    }
    for (i = 0; i < n-1; i++)            // sort by arrival
        for (j = 0; j < n-i-1; j++)
            if (at[j] > at[j+1]) {
                t=at[j]; 
                at[j]=at[j+1]; 
                at[j+1]=t;
                t=bt[j]; 
                bt[j]=bt[j+1]; 
                bt[j+1]=t;
                t=p[j];  
                p[j]=p[j+1];   
                p[j+1]=t;
            }
    int time = 0;
    for (i = 0; i < n; i++) {
        while (time < at[i]) { g[time++] = -1; }          // idle gap
        for (j = 0; j < bt[i]; j++) 
        g[time++] = p[i];     // run process
        ct[i] = time;
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        tw += wt[i]; tt += tat[i];
    }
    T = time;
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    printf("Avg WT = %.2f  Avg TAT = %.2f\n", tw/n, tt/n);
    printf("\nGantt Chart:\n|");
    for (i = 0; i < T; i++)
        if (i == T-1 || g[i] != g[i+1]) printf(g[i] < 0 ? " Idle |" : " P%d |", g[i]);
    printf("\n0");
    for (i = 0; i < T; i++)
        if (i == T-1 || g[i] != g[i+1]) printf(g[i] < 0 ? "%7d" : "%5d", i+1);
    printf("\n");
    return 0;
}