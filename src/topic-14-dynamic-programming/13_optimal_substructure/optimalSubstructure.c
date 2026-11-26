/* 최적 부분 구조 — 전체의 최적 안의 부분도 최적인가.
 *
 * 작은 무방향 그래프에서 S에서 T로 가는 단순 경로를 모두 만들어 세 가지를
 * 묻는다. 가장 저렴한 길, 가장 긴 단순 경로, 간선당 평균 비용이 가장 낮은 길.
 * 전체의 최적이 지나는 정점 M마다, S -> M 부분을 그 구간의 최적으로 바꿔
 * 끼워 본다.
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/13_optimal_substructure/optimalSubstructure.out
 */
#include <stdio.h>

#define V 6
#define MAX_PATHS 64

enum goal { CHEAPEST, LONGEST, MEAN };

static const char names[V] = {'S', 'A', 'B', 'C', 'D', 'T'};
enum { S, A, B, C, D, T };
/* w[u][v]: 간선 비용. 0이면 간선이 없다. */
static int w[V][V];

typedef struct {
    int v[V];
    int len; /* 정점 수 */
    int cost;
} Path;

static Path paths[MAX_PATHS];
static int numPaths;

static void addEdge(int u, int v, int c) {
    w[u][v] = w[v][u] = c;
}

/* u에서 dst까지 단순 경로를 모두 paths에 모은다. */
static void collect(Path *p, int dst) {
    int u = p->v[p->len - 1];
    if (u == dst) {
        paths[numPaths++] = *p;
        return;
    }
    for (int x = 0; x < V; x++) {
        int seen = 0;
        for (int i = 0; i < p->len; i++) {
            seen |= p->v[i] == x;
        }
        if (w[u][x] == 0 || seen) {
            continue;
        }
        p->v[p->len++] = x;
        p->cost += w[u][x];
        collect(p, dst);
        p->len--;
        p->cost -= w[u][x];
    }
}

/* a가 b보다 나은가. 평균은 분수를 곱셈으로 견준다. */
static int better(enum goal g, const Path *a, const Path *b) {
    if (g == CHEAPEST) {
        return a->cost < b->cost;
    }
    if (g == LONGEST) {
        return a->cost > b->cost;
    }
    return a->cost * (b->len - 1) < b->cost * (a->len - 1);
}

/* src에서 dst까지 goal의 최적 */
Path best(enum goal g, int src, int dst) {
    Path start = {{src}, 1, 0};
    numPaths = 0;
    collect(&start, dst);
    Path top = paths[0];
    for (int i = 1; i < numPaths; i++) {
        if (better(g, &paths[i], &top)) {
            top = paths[i];
        }
    }
    return top;
}

static void printPath(const Path *p, enum goal g) {
    for (int i = 0; i < p->len; i++) {
        printf(i == 0 ? "%c" : " %c", names[p->v[i]]);
    }
    if (g == MEAN) {
        printf(" (%d/%d = %.2f)", p->cost, p->len - 1, (double)p->cost / (p->len - 1));
    } else {
        printf(" (%d)", p->cost);
    }
}

static void run(enum goal g, const char *title) {
    Path whole = best(g, S, T);
    printf("%s: ", title);
    printPath(&whole, g);
    printf("\n");
    for (int i = 1; i < whole.len - 1; i++) {
        int m = whole.v[i];
        Path part = {{0}, i + 1, 0};
        for (int k = 0; k <= i; k++) {
            part.v[k] = whole.v[k];
            part.cost += k ? w[whole.v[k - 1]][whole.v[k]] : 0;
        }
        Path q = best(g, S, m);
        printf("  M = %c: part ", names[m]);
        printPath(&part, g);
        if (!better(g, &q, &part)) {
            printf(" is optimal\n");
            continue;
        }
        printf(", best ");
        printPath(&q, g);
        /* 바꿔 끼운다: q + whole[i+1 ..] */
        Path r = q;
        int repeat = -1;
        for (int k = i + 1; k < whole.len; k++) {
            for (int j = 0; j < r.len; j++) {
                if (r.v[j] == whole.v[k] && repeat < 0) {
                    repeat = whole.v[k];
                }
            }
            r.cost += w[r.v[r.len - 1]][whole.v[k]];
            r.v[r.len++] = whole.v[k];
        }
        if (repeat >= 0) {
            printf("\n    swapped: repeats %c\n", names[repeat]);
        } else {
            printf("\n    swapped: ");
            printPath(&r, g);
            printf("\n");
        }
    }
}

int main(void) {
    addEdge(S, A, 3);
    addEdge(S, B, 4);
    addEdge(A, C, 2);
    addEdge(A, D, 4);
    addEdge(B, D, 2);
    addEdge(C, D, 7);
    addEdge(C, T, 8);
    addEdge(D, T, 8);

    run(CHEAPEST, "cheapest");
    printf("\n");
    run(LONGEST, "longest ");
    printf("\n");
    run(MEAN, "mean    ");
    return 0;
}
