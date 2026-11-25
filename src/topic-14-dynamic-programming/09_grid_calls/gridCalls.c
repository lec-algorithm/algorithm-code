/* 격자 경로 — 재귀가 칸마다 몇 번 불리는가.
 *
 * 04_grid_paths와 같은 재귀를 메모 없이, 메모를 붙여 돌리며 칸마다
 * 불린 횟수를 센다. 격자를 키우며 전체 호출 수도 견준다. 앞에는 길을
 * 모두 만들어 마지막 걸음이 위에서 왔는지 왼쪽에서 왔는지 센다.
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/09_grid_calls/gridCalls.out
 */
#include <stdio.h>
#include <string.h>

#define MAX 10

static int goal;    /* 목표는 (goal, goal) */
static int useMemo; /* 0이면 표 없이 순수 재귀 */
static long calls, outside;
static long count[MAX][MAX];
static int known[MAX][MAX];
static int fromUp, fromLeft; /* 길마다 마지막 걸음 */

/* 대각선의 (2, 2) (3, 3) (4, 4). 목표와 겹치면 뺀다. */
static int isObstacle(int x, int y) {
    return x == y && x >= 2 && x <= 4 && x < goal;
}

void walk(int x, int y) {
    calls++;
    if (x > goal || y > goal) {
        outside++;
        return;
    }
    count[x][y]++;
    if ((x == goal && y == goal) || isObstacle(x, y)) {
        return;
    }
    if (useMemo && known[x][y]) {
        return;
    }
    walk(x + 1, y);
    walk(x, y + 1);
    known[x][y] = 1;
}

/* 길을 하나씩 끝까지 만들어 본다. last는 마지막 걸음 (1 = 아래, 0 = 오른쪽) */
static void listPaths(int x, int y, int last) {
    if (x > goal || y > goal || isObstacle(x, y)) {
        return;
    }
    if (x == goal && y == goal) {
        if (last) {
            fromUp++;
        } else {
            fromLeft++;
        }
        return;
    }
    listPaths(x + 1, y, 1);
    listPaths(x, y + 1, 0);
}

static void runWalk(int size, int memo) {
    goal = size - 1;
    useMemo = memo;
    calls = outside = 0;
    memset(count, 0, sizeof(count));
    memset(known, 0, sizeof(known));
    walk(0, 0);
}

static void printCounts(const char *label) {
    long most = 0;
    for (int x = 0; x <= goal; x++) {
        for (int y = 0; y <= goal; y++) {
            most = count[x][y] > most ? count[x][y] : most;
        }
    }
    printf("%s: calls = %ld, outside = %ld, most = %ld\n", label, calls, outside, most);
    for (int x = 0; x <= goal; x++) {
        for (int y = 0; y <= goal; y++) {
            char cell[16];
            snprintf(cell, sizeof cell, "%s%ld", isObstacle(x, y) ? "#" : "", count[x][y]);
            printf("%5s", cell);
        }
        printf("\n");
    }
}

int main(void) {
    goal = 5;
    listPaths(0, 0, 0);
    printf("paths = %d (last step: from above %d, from the left %d)\n\n",
           fromUp + fromLeft, fromUp, fromLeft);

    runWalk(6, 0);
    printCounts("plain recursion");
    runWalk(6, 1);
    printCounts("memo");

    printf("\n  size     plain    memo\n");
    for (int size = 3; size <= MAX; size++) {
        runWalk(size, 0);
        long plain = calls;
        runWalk(size, 1);
        printf("%2d x %-2d %8ld %7ld\n", size, size, plain, calls);
    }
    return 0;
}
