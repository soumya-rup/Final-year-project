#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <string.h>

#define POP_SIZE 80
#define GENERATIONS 500
#define MUTATION_RATE 0.10
#define CROSSOVER_RATE 0.85
#define TOURNAMENT_SIZE 5
#define MAXN 100

int N;
int distMat[MAXN][MAXN];

/* ---------------- UTILITY ---------------- */

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

void shuffle(int *arr, int n) {
	int i;
    for ( i = n - 1; i > 0; i--)
        swap(&arr[i], &arr[rand() % (i + 1)]);
}

void copyRoute(int *d, int *s) {
	int i;
    for ( i = 0; i < N; i++) d[i] = s[i];
}

/* ---------------- PRINT MATRIX ---------------- */

void printMatrix() {
    printf("\nDistance Matrix (%d x %d)\n", N, N);
    int i;
    for ( i = 0; i < N; i++) {
    	int j;
        for ( j = 0; j < N; j++)
            printf("%4d ", distMat[i][j]);
        printf("\n");
    }
}

/* ---------------- GA CORE ---------------- */

int calcDistance(int *r) {
    int sum = 0;
    int i;
    for ( i = 0; i < N - 1; i++)
        sum += distMat[r[i]][r[i + 1]];
    return sum + distMat[r[N - 1]][r[0]];
}

void initPopulation(int pop[][MAXN]) {
    int base[MAXN];
    int i;
    for ( i = 0; i < N; i++) base[i] = i;

    for ( i = 0; i < POP_SIZE; i++) {
        shuffle(base, N);
        int j;
        for ( j = 0; j < N; j++)
            pop[i][j] = base[j];
    }
}

void evaluate(int pop[][MAXN], int fit[]) {
	int i;
    for ( i = 0; i < POP_SIZE; i++)
        fit[i] = calcDistance(pop[i]);
}

int tournament(int fit[]) {
    int best = rand() % POP_SIZE;
    int i;
    for ( i = 1; i < TOURNAMENT_SIZE; i++) {
        int r = rand() % POP_SIZE;
        if (fit[r] < fit[best]) best = r;
    }
    return best;
}

void orderCrossover(int p1[], int p2[], int c[]) {
    int used[MAXN] = {0};
    int s = rand() % N, e = rand() % N;
    if (s > e) swap(&s, &e);
    int i;
    for ( i = 0; i < N; i++) c[i] = -1;

    for ( i = s; i <= e; i++) {
        c[i] = p1[i];
        used[p1[i]] = 1;
    }

    int k = (e + 1) % N;
 
    for ( i = 0; i < N; i++) {
        int g = p2[(e + 1 + i) % N];
        if (!used[g]) {
            c[k] = g;
            k = (k + 1) % N;
        }
    }
}

void mutate(int *r) {
    swap(&r[rand() % N], &r[rand() % N]);
}

void bestIndividual(int pop[][MAXN], int fit[], int bestR[], int *bestD) {
    *bestD = INT_MAX;
    int i;
    for ( i = 0; i < POP_SIZE; i++)
        if (fit[i] < *bestD) {
            *bestD = fit[i];
            copyRoute(bestR, pop[i]);
        }
}

/* ---------------- LOAD MATRIX ---------------- */

int loadMatrix() {
    FILE *fp = fopen("fri26.txt", "r");
    if (!fp) return 0;

    char line[2000];
    int cols = -1;
    N = 0;

    while (fgets(line, sizeof(line), fp) && N < MAXN) {
        int c = 0;
        char *v = strtok(line, ", \t");
        while (v) {
            distMat[N][c++] = atoi(v);
            v = strtok(NULL, ", \t");
        }
        if (cols == -1) cols = c;
        if (c != cols) return 0;
        N++;
    }
    fclose(fp);
    return N == cols;
}

/* ---------------- MAIN ---------------- */

int main() {
    srand(time(NULL));

    if (!loadMatrix()) {
        printf("Matrix load failed\n");
        return 1;
    }

    printMatrix();

    int pop[POP_SIZE][MAXN], newPop[POP_SIZE][MAXN];
    int fit[POP_SIZE], bestRoute[MAXN], bestDist;

    initPopulation(pop);
    int g;

    for ( g = 0; g < GENERATIONS; g++) {
        evaluate(pop, fit);

        int elite;
        bestIndividual(pop, fit, newPop[0], &elite); // elitism
        int i;

        for ( i = 1; i < POP_SIZE; i++) {
            int p1 = tournament(fit);
            int p2 = tournament(fit);

            if ((double)rand() / RAND_MAX < CROSSOVER_RATE)
                orderCrossover(pop[p1], pop[p2], newPop[i]);
            else
                copyRoute(newPop[i], pop[p1]);

            if ((double)rand() / RAND_MAX < MUTATION_RATE)
                mutate(newPop[i]);
        }
        memcpy(pop, newPop, sizeof(pop));
    }

    evaluate(pop, fit);
    bestIndividual(pop, fit, bestRoute, &bestDist);

    printf("\nBest Distance: %d ", bestDist);
    

    return 0;
}

