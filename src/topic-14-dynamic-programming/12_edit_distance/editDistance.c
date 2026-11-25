/* 편집 거리 — 한 낱말을 다른 낱말로 바꾸는 최소 편집 횟수.
 *
 * 지우기, 넣기, 바꾸기를 한 번씩 세는 dp 표를 채우고, 거꾸로 따라가
 * 두 낱말의 정렬을 복원한다. 동점이면 대각선, 위, 왼쪽 순으로 고른다.
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/12_edit_distance/editDistance.out
 */
#include <stdio.h>
#include <string.h>

#define MAX_LEN 32

static int dp[MAX_LEN + 1][MAX_LEN + 1];

static int min(int a, int b) {
    return a < b ? a : b;
}

int editDistance(const char *a, const char *b) {
    int n = (int)strlen(a), m = (int)strlen(b);
    for (int i = 0; i <= n; i++) {
        dp[i][0] = i;
    }
    for (int j = 0; j <= m; j++) {
        dp[0][j] = j;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int same = a[i - 1] == b[j - 1];
            dp[i][j] = dp[i - 1][j - 1] + (same ? 0 : 1); /* 그대로 또는 바꾸기 */
            dp[i][j] = min(dp[i][j], dp[i - 1][j] + 1);   /* 지우기 */
            dp[i][j] = min(dp[i][j], dp[i][j - 1] + 1);   /* 넣기 */
        }
    }
    return dp[n][m];
}

/* 정렬을 top, bottom에 적는다. 빈 자리는 '-' */
void restoreEdits(const char *a, const char *b, char top[], char bottom[]) {
    int i = (int)strlen(a), j = (int)strlen(b), len = 0;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1)) {
            top[len] = a[--i];
            bottom[len] = b[--j];
        } else if (i > 0 && dp[i][j] == dp[i - 1][j] + 1) {
            top[len] = a[--i];
            bottom[len] = '-';
        } else {
            top[len] = '-';
            bottom[len] = b[--j];
        }
        len++;
    }
    for (int k = 0; k < len / 2; k++) { /* 거꾸로 모았으므로 뒤집는다 */
        char t = top[k];
        top[k] = top[len - 1 - k];
        top[len - 1 - k] = t;
        t = bottom[k];
        bottom[k] = bottom[len - 1 - k];
        bottom[len - 1 - k] = t;
    }
    top[len] = bottom[len] = '\0';
}

static void run(const char *a, const char *b, int show) {
    int d = editDistance(a, b);
    printf("%s -> %s: %d\n", a, b, d);
    if (show) {
        printf("       ");
        for (int j = 0; b[j] != '\0'; j++) {
            printf("  %c", b[j]);
        }
        printf("\n");
        for (int i = 0; i <= (int)strlen(a); i++) {
            printf("  %c", i == 0 ? ' ' : a[i - 1]);
            printf(" ");
            for (int j = 0; j <= (int)strlen(b); j++) {
                printf("%3d", dp[i][j]);
            }
            printf("\n");
        }
    }
    char top[2 * MAX_LEN + 1], bottom[2 * MAX_LEN + 1];
    restoreEdits(a, b, top, bottom);
    printf("  %s\n  %s\n ", top, bottom);
    for (int k = 0; top[k] != '\0'; k++) {
        if (top[k] == '-') {
            printf(" insert %c;", bottom[k]);
        } else if (bottom[k] == '-') {
            printf(" delete %c;", top[k]);
        } else if (top[k] != bottom[k]) {
            printf(" %c to %c;", top[k], bottom[k]);
        }
    }
    printf("\n");
}

int main(void) {
    run("kitten", "sitting", 1);
    run("GATTACA", "GCATGCT", 0);
    run("sunday", "saturday", 0);
    return 0;
}
