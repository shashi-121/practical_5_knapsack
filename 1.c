#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value, weight;
    double ratio;
} Item;

int cmp(const void *a, const void *b) {
    Item *i1 = (Item*)a;
    Item *i2 = (Item*)b;
    if (i2->ratio > i1->ratio) return 1;
    else if (i2->ratio < i1->ratio) return -1;
    return 0;
}

// Fractional Knapsack
double fractionalKnapsack(int W, int val[], int wt[], int n) {
    Item *arr = (Item*)malloc(n * sizeof(Item));
    for (int i=0; i<n; i++) {
        arr[i].value = val[i];
        arr[i].weight = wt[i];
        arr[i].ratio = (double)val[i] / wt[i];
    }

    qsort(arr, n, sizeof(Item), cmp);

    int curWeight = 0;
    double finalValue = 0.0;

    for (int i = 0; i < n; i++) {
        if (curWeight + arr[i].weight <= W) {
            curWeight += arr[i].weight;
            finalValue += arr[i].value;
        } else {
            int remain = W - curWeight;
            finalValue += arr[i].value * ((double)remain / arr[i].weight);
            break;
        }
    }
    free(arr);
    return finalValue;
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
    
    FILE *fp = fopen("knapSack_1.txt", "w");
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
        double result = fractionalKnapsack(w, val, wt, s);
        end = clock();

        time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

        printf("size:%d, Max Value:%.2f, Execution_time:%f\n",s,result,time_taken);
        fprintf(fp, "%d %f\n", s, time_taken);

        free(val);
        free(wt);
    }
    fclose(fp);    
    return 0;
}
