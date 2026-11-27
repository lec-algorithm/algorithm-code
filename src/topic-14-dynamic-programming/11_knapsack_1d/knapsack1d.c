/* 한 줄짜리 0/1 배낭 — 채우는 방향이 답을 바꾼다.
 *
 * 06_knapsack의 표를 한 줄로 줄인다. 큰 용량부터 채우면 0/1 배낭(220),
 * 작은 용량부터 채우면 무한 배낭(300)이 된다. 뒤에는 물건이 30개일 때
 * 용량을 10배씩 키우며 표의 칸 수를 센다(의사 다항 시간).
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/11_knapsack_1d/knapsack1d.out
 */
#include <stdio.h>

#define MAX_W 100

static int dp[MAX_W + 1];

static void printRow(int i, int capacity, int step) {
    printf("  %-3d", i);
    for (int c = 0; c <= capacity; c += step) {
        printf("%5d", dp[c]);
    }
    printf("\n");
}

/* down이 1이면 큰 용량부터(0/1 배낭), 0이면 작은 용량부터(무한 배낭) */
int knapsack1d(const int w[], const int v[], int n, int capacity, int down, int step) {
    for (int c = 0; c <= capacity; c++) {
        dp[c] = 0;
    }
    printRow(0, capacity, step);
    for (int i = 1; i <= n; i++) {
        for (int j = w[i]; j <= capacity; j++) {
            int c = down ? capacity + w[i] - j : j;
            if (dp[c - w[i]] + v[i] > dp[c]) {
                dp[c] = dp[c - w[i]] + v[i];
            }
        }
        printRow(i, capacity, step);
    }
    return dp[capacity];
}

static void printHead(int capacity, int step) {
    printf("  i\\c");
    for (int c = 0; c <= capacity; c += step) {
        printf("%5d", c);
    }
    printf("\n");
}

/* W를 이진수로 적는 데 드는 비트 수 */
static int bitLength(long long W) {
    int bits = 0;
    while (W > 0) {
        bits++;
        W /= 2;
    }
    return bits;
}

int main(void) {
    int w[] = {0, 10, 20, 30};
    int v[] = {0, 60, 100, 120};
    int n = 3, capacity = 50, step = 10;

    printf("large capacities first (0/1 knapsack)\n");
    printHead(capacity, step);
    printf("best = %d\n\n", knapsack1d(w, v, n, capacity, 1, step));

    printf("small capacities first (unbounded knapsack)\n");
    printHead(capacity, step);
    printf("best = %d\n\n", knapsack1d(w, v, n, capacity, 0, step));

    int items = 30;
    printf("n = %d, all combinations 2^n = %lld\n", items, 1LL << items);
    printf("              W  bits    cells (n+1)(W+1)\n");
    long long W = 1;
    for (int e = 1; e <= 12; e++) {
        W *= 10;
        printf("%15lld %5d %19lld\n", W, bitLength(W), (items + 1) * (W + 1));
    }
    return 0;
}
