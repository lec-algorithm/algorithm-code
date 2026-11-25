/* 최적 부분 구조 — 부분이 최적이면 전체도 최적인가.
 *
 * S -> M -> T의 두 구간에 노선이 셋씩 있다. 아홉 조합의 요금을 모두 찍고,
 * 전체의 최저와 구간마다의 최저를 이어 붙인 것을 견준다. 환승 할인이나
 * 시간 제한이 붙으면 둘이 어긋나고, 상태를 더하면 다시 맞는다.
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/13_optimal_substructure/optimalSubstructure.out
 */
#include <limits.h>
#include <stdio.h>

#define N 3
#define LIMIT 8
#define INF INT_MAX /* 갈 수 없음 */

enum rule { SUM, TRANSFER, TIME_LIMIT };

static const char *const lines[N] = {"red", "blue", "green"};
static const int cost1[N] = {3, 4, 7}, time1[N] = {6, 3, 2}; /* S -> M */
static const int cost2[N] = {6, 4, 5}, time2[N] = {3, 5, 4}; /* M -> T */

/* 앞에서 i를 탄 뒤 j를 탈 때 둘째 구간의 요금 */
int second(enum rule r, int i, int j) {
    if (r == TIME_LIMIT && time1[i] + time2[j] > LIMIT) {
        return INF;
    }
    if (r == TRANSFER && i == j) {
        return cost2[j] - 3;
    }
    return cost2[j];
}

static int add(int a, int b) {
    return b == INF ? INF : a + b;
}

static int argmin(const int a[]) {
    int best = 0;
    for (int i = 1; i < N; i++) {
        if (a[i] < a[best]) {
            best = i;
        }
    }
    return best;
}

static void printCell(int v, int width) {
    if (v == INF) {
        printf("%*s", width, "INF");
    } else {
        printf("%*d", width, v);
    }
}

static void run(enum rule r, const char *title) {
    printf("%s\n", title);
    printf("  S->M \\ M->T");
    for (int j = 0; j < N; j++) {
        printf("%7s", lines[j]);
    }
    printf("\n");

    int bi = 0, bj = 0, best = INF;
    for (int i = 0; i < N; i++) {
        printf("  %-11s", lines[i]);
        for (int j = 0; j < N; j++) {
            int total = add(cost1[i], second(r, i, j));
            printCell(total, 7);
            if (total < best) {
                best = total;
                bi = i;
                bj = j;
            }
        }
        printf("\n");
    }
    printf("  best  = %d (%s %d + %s %d)\n", best, lines[bi], cost1[bi], lines[bj], second(r, bi, bj));

    /* 구간마다 가장 저렴한 것끼리 */
    int pi = argmin(cost1), pj = argmin(cost2);
    printf("  parts = ");
    printCell(add(cost1[pi], second(r, pi, pj)), 1);
    printf(" (%s %d + %s %d)\n", lines[pi], cost1[pi], lines[pj], cost2[pj]);

    /* 상태마다 남은 구간을 따로 푼다 */
    int top = INF;
    for (int i = 0; i < N; i++) {
        int rest = INF;
        for (int j = 0; j < N; j++) {
            if (second(r, i, j) < rest) {
                rest = second(r, i, j);
            }
        }
        int total = add(cost1[i], rest);
        if (total < top) {
            top = total;
        }
        printf("    after %-5s: rest = ", lines[i]);
        printCell(rest, 1);
        printf(", total = ");
        printCell(total, 1);
        printf("\n");
    }
    printf("  with state = %d\n", top);
}

int main(void) {
    run(SUM, "sum of fares");
    printf("\n");
    run(TRANSFER, "same line twice: 3 off");
    printf("\n");
    run(TIME_LIMIT, "within 8 minutes");
    return 0;
}
