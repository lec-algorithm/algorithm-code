/* 최단 경로 (간선 k개) — 층 그래프를 타뷸레이션으로 채운다.
 *
 * 05_shortest_path와 같은 그래프, 같은 점화식이다. 남은 간선 수가 0인
 * 층부터 한 층씩 채우고 next를 따라 길을 복원한다. 같은 문제를 메모로
 * 풀었을 때 푸는 칸 수도 세어 견준다.
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/10_shortest_path_tab/shortestPathTab.out
 */
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define V 6         /* 정점 수 */
#define MAX_K 8     /* k의 최댓값 */
#define INF INT_MAX /* 갈 수 없음 */

/* graph[u][x]: u -> x 간선의 비용. 0이면 간선이 없다. */
static const int graph[V][V] = {
    {0, 1, 2, 0, 0, 0}, /* 0 -> 1 (1), 0 -> 2 (2) */
    {0, 0, 0, 6, 0, 0}, /* 1 -> 3 (6) */
    {0, 2, 0, 4, 3, 0}, /* 2 -> 1 (2), 2 -> 3 (4), 2 -> 4 (3) */
    {0, 0, 0, 0, 0, 3}, /* 3 -> 5 (3) */
    {0, 0, 0, 1, 0, 5}, /* 4 -> 3 (1), 4 -> 5 (5) */
    {0, 0, 0, 0, 0, 0}, /* 5: 나가는 간선 없음 */
};

static int S[MAX_K + 1][V];
static int next[MAX_K + 1][V];
static int reached[MAX_K + 1][V]; /* 메모가 풀 칸 */

static void printCost(int c) {
    if (c == INF) {
        printf("  INF");
    } else {
        printf("%5d", c);
    }
}

void shortestTab(int dst, int K) {
    for (int u = 0; u < V; u++) {
        S[0][u] = INF;
    }
    S[0][dst] = 0;
    for (int k = 1; k <= K; k++) {
        for (int u = 0; u < V; u++) {
            S[k][u] = INF;
            next[k][u] = -1;
            for (int x = 0; x < V; x++) {
                if (graph[u][x] == 0 || S[k - 1][x] == INF) {
                    continue;
                }
                if (graph[u][x] + S[k - 1][x] < S[k][u]) {
                    S[k][u] = graph[u][x] + S[k - 1][x];
                    next[k][u] = x;
                }
            }
        }
    }
}

/* src에서 시작한 메모이제이션이 푸는 칸의 수 */
static int countMemo(int u, int k) {
    if (k == 0 || reached[k][u]) {
        return 0;
    }
    reached[k][u] = 1;
    int n = 1;
    for (int x = 0; x < V; x++) {
        if (graph[u][x] != 0) {
            n += countMemo(x, k - 1);
        }
    }
    return n;
}

static void run(int src, int dst, int K) {
    printf("%d -> %d with exactly %d edges\n", src, dst, K);
    shortestTab(dst, K);

    printf("  k\\u");
    for (int u = 0; u < V; u++) {
        printf("%5d", u);
    }
    printf("\n");
    for (int k = 0; k <= K; k++) {
        printf("  %-3d", k);
        for (int u = 0; u < V; u++) {
            printCost(S[k][u]);
        }
        printf("\n");
    }

    memset(reached, 0, sizeof(reached));
    printf("  table filled %d cells, memo would solve %d\n", K * V, countMemo(src, K));
    if (S[K][src] == INF) {
        printf("  no path\n");
        return;
    }
    printf("  path: %d", src);
    int u = src;
    for (int k = K; k > 0; k--) {
        u = next[k][u];
        printf(" -> %d", u);
    }
    printf(" (cost %d)\n", S[K][src]);
}

int main(void) {
    run(0, 3, 2);
    printf("\n");
    run(0, 3, 3);
    printf("\n");
    run(0, 3, 4);
    printf("\n");
    run(0, 5, 4);
    return 0;
}
