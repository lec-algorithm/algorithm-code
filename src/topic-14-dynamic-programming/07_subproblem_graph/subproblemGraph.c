/* 부분 문제 그래프 — 호출 트리를 접으면 무엇이 남는가.
 *
 * 재귀의 호출 트리와, 같은 문제끼리 겹친 그래프의 정점·간선을 센다.
 * 메모이제이션과 타뷸레이션이 칸을 채우는 순서, 그리디가 본 갈래도
 * 함께 찍는다. 뒤에는 LIS 재귀의 갈래와 남은 일의 수를 센다.
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/07_subproblem_graph/subproblemGraph.out
 */
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define MAX_K 200
#define INF INT_MAX /* 만들 수 없는 금액 */

static const int *coins; /* NULL이면 피보나치 */
static int numCoins;

static long nodes;       /* 호출 트리의 정점 */
static long treeEdges;   /* 호출 트리의 간선 */
static int graphEdges;   /* 그래프의 간선 */
static int known[MAX_K + 1];
static int order[MAX_K + 1];
static int numOrder;

/* k를 풀려면 먼저 필요한 문제들. 개수를 돌려준다. */
static int needed(int k, int out[]) {
    int n = 0;
    if (coins == NULL) {
        if (k > 1) {
            out[n++] = k - 1;
            out[n++] = k - 2;
        }
        return n;
    }
    for (int i = 0; i < numCoins; i++) {
        if (coins[i] <= k) {
            out[n++] = k - coins[i];
        }
    }
    return n;
}

static int isBase(int k) {
    return coins == NULL ? k <= 1 : k == 0;
}

void walkTree(int k) {
    int need[8];
    int n = needed(k, need);
    nodes++;
    for (int i = 0; i < n; i++) {
        treeEdges++;
        walkTree(need[i]);
    }
}

void walkGraph(int k) {
    if (known[k]) {
        return;
    }
    int need[8];
    int n = needed(k, need);
    for (int i = 0; i < n; i++) {
        graphEdges++;
        walkGraph(need[i]);
    }
    known[k] = 1;
    order[numOrder++] = k;
}

/* 그리디: 가장 큰 동전부터. 본 화살표 수를 돌려주고 남은 금액을 rest에 적는다. */
static int greedy(int amount, int *rest) {
    int arrows = 0;
    for (;;) {
        int best = 0;
        for (int i = 0; i < numCoins; i++) {
            if (coins[i] <= amount && coins[i] > best) {
                best = coins[i];
            }
        }
        if (best == 0) {
            break;
        }
        amount -= best;
        arrows++;
    }
    *rest = amount;
    return arrows;
}

static int fewest(int amount) {
    int dp[MAX_K + 1];
    dp[0] = 0;
    for (int a = 1; a <= amount; a++) {
        dp[a] = INF;
        for (int i = 0; i < numCoins; i++) {
            int c = coins[i];
            if (c <= a && dp[a - c] != INF && dp[a - c] + 1 < dp[a]) {
                dp[a] = dp[a - c] + 1;
            }
        }
    }
    return dp[amount];
}

/* step: 칸 간격. 80원 예제는 10원 단위 칸만 본다. */
static void run(int top, int step) {
    nodes = treeEdges = 0;
    walkTree(top);
    memset(known, 0, sizeof(known));
    graphEdges = numOrder = 0;
    walkGraph(top);

    printf("  call tree : %ld vertices, %ld edges\n", nodes, treeEdges);
    printf("  graph     : %d vertices, %d edges\n", numOrder, graphEdges);
    printf("  memo order:");
    int solved = 0;
    for (int i = 0; i < numOrder; i++) {
        printf(" %d", order[i]);
        solved += !isBase(order[i]);
    }
    printf("\n  tab order :");
    int filled = 0;
    for (int k = 0; k <= top; k += step) {
        printf(" %d", k);
        filled += !isBase(k);
    }
    printf("\n  memo solved %d, tab filled %d (bases not counted)\n", solved, filled);

    if (coins != NULL) {
        int rest;
        int arrows = greedy(top, &rest);
        printf("  arrows looked at: greedy %d, recursion %ld, dp %d\n", arrows, treeEdges, graphEdges);
        if (rest == 0) {
            printf("  answer: greedy %d, dp %d\n", arrows, fewest(top));
        } else {
            printf("  answer: greedy stuck at %d, dp %d\n", rest, fewest(top));
        }
    }
}

static void runFib(int n) {
    coins = NULL;
    printf("F(%d)\n", n);
    run(n, 1);
}

static void runCoin(const int c[], int m, int amount, int step) {
    coins = c;
    numCoins = m;
    printf("coins = {");
    for (int i = 0; i < m; i++) {
        printf(i == 0 ? "%d" : ", %d", c[i]);
    }
    printf("}, amount = %d\n", amount);
    run(amount, step);
}

/* 앞의 i개를 정한 갈래 수를 돌려주고, 남은 일의 가짓수를 states에 적는다. */
long lisBranches(const int arr[], int i, int *states) {
    long branches[MAX_K + 1]; /* branches[prev + 1] */
    long total = 1;
    branches[0] = 1;
    for (int k = 0; k < i; k++) {
        branches[k + 1] = branches[0];
        for (int p = 0; p < k; p++) {
            if (arr[p] < arr[k]) {
                branches[k + 1] += branches[p + 1];
            }
        }
        total += branches[k + 1];
    }
    *states = 0;
    for (int p = 0; p <= i; p++) {
        *states += branches[p] > 0;
    }
    return total;
}

static void runLis(const int arr[], int n) {
    printf("LIS branches, arr = [");
    for (int k = 0; k < n; k++) {
        printf(k == 0 ? "%d" : ", %d", arr[k]);
    }
    printf("]\n   i  branches  states (i, prev)\n");
    for (int i = 0; i <= n; i++) {
        int states;
        long b = lisBranches(arr, i, &states);
        printf("%4d %9ld %7d\n", i, b, states);
    }
}

int main(void) {
    int small[] = {2, 3, 5};
    int odd[] = {50, 40, 10};
    int three[] = {1, 3, 4};
    int five[] = {2, 10, 5, 7, 3};
    int inc[] = {1, 2, 3, 4, 5, 6, 7, 8};

    runFib(5);
    runFib(6);
    runCoin(small, 3, 6, 1);
    runCoin(odd, 3, 80, 10);
    runCoin(three, 3, 6, 1);
    printf("\n");
    runLis(five, 5);
    runLis(inc, 8);
    return 0;
}
