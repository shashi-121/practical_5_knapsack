#include <stdio.h>
#include<stdlib.h>
#include <time.h>

int max(int a, int b) { 
    return (a > b) ? a : b; 
}

int knapSack(int W, int wt[], int val[], int n) {
    int dp[n+1][W+1];
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (wt[i-1] <= w)
                dp[i][w] = max(val[i-1] + dp[i-1][w-wt[i-1]], dp[i-1][w]);
            else
                dp[i][w] = dp[i-1][w];
        }
    }
    return dp[n][W];
}

void random_array_generator(int val[], int wt[], int *w, int n){
    for(int i=0;i<n;i++){
        val[i] = rand()%500;
        wt[i] = rand()%100+1;
    }
    *w = rand()%100+1;
}

int main() {
    int n[10] = {1,2,3,4,5,6,7,8,9,10};
    int itemSize = sizeof(n)/sizeof(n[0]);
    
    FILE *fp = fopen("knapSack_2.txt", "w");  
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    srand(time(NULL));

    for (int i=0; i<itemSize; i++){
        int s = n[i];

        int *val = (int*)malloc(s * sizeof(int));  
        int *wt = (int*)malloc(s * sizeof(int));
        int w;

        random_array_generator(val, wt, &w, s);

        clock_t start, end;
        double time_taken;

        start = clock();
        int result = knapSack(w, wt, val, s);
        end = clock();

        time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

        printf("size:%d, Max Value:%d, Execution_time:%f\n",s,result,time_taken);
        fprintf(fp, "%d %f\n", s, time_taken);  // save in file
        free(val);
        free(wt);
    }
    fclose(fp);    
    return 0;
}
