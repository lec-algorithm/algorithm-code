/* LIS를 O(n log n)에 — 길이마다 가장 작은 끝 값만 남긴다.
 *
 * 원소마다 tails에서 들어갈 자리를 이진 검색으로 찾아 바꾸거나 붙인다.
 * 이진 검색의 비교 수를 세어 O(n^2) 표의 비교 수 n(n-1)/2와 견준다.
 * 마지막 배열은 tails가 답 수열이 아닌 예다.
 *
 * 실행: 편집기 오른쪽 위 ▶ 버튼, 또는
 *   make src/topic-14-dynamic-programming/08_lis_nlogn/lisNlogn.out
 */
#include <stdio.h>

#define MAX_N 100

static int trace;       /* 1이면 원소마다 한 줄씩 찍는다 */
static int comparisons; /* 이진 검색의 비교 수 */

static void printArray(const int a[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf(i == 0 ? "%d" : ", %d", a[i]);
    }
    printf("]");
}

/* x 이상인 첫 칸. 없으면 len */
int lowerBound(const int tails[], int len, int x) {
    int seen[MAX_N], s = 0;
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        comparisons++;
        seen[s++] = tails[mid];
        if (tails[mid] >= x) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    if (trace) {
        printf("  %3d: compared ", x);
        printArray(seen, s);
    }
    return lo;
}

int lisTails(const int arr[], int n, int tails[]) {
    int len = 0;
    for (int i = 0; i < n; i++) {
        int x = arr[i];
        int pos = lowerBound(tails, len, x);
        const char *what = pos == len ? "append" : "replace";
        tails[pos] = x;
        if (pos == len) {
            len++;
        }
        if (trace) {
            printf(", %s -> ", what);
            printArray(tails, len);
            printf("\n");
        }
    }
    return len;
}

static void run(const int arr[], int n, int show) {
    int tails[MAX_N];
    printf("arr = ");
    printArray(arr, n);
    printf("\n");
    trace = show;
    comparisons = 0;
    int len = lisTails(arr, n, tails);
    printf("length = %d, tails = ", len);
    printArray(tails, len);
    printf("\ncomparisons = %d, O(n^2) table = %d\n", comparisons, n * (n - 1) / 2);
}

int main(void) {
    int example[] = {10, 9, 2, 5, 3, 7, 101, 18};
    int inc[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int more[] = {34, 7, 52, 19, 61, 23, 5, 48, 70, 12, 39, 66, 28, 80, 45, 90};
    int notAnswer[] = {3, 4, 1};

    run(example, 8, 1);
    printf("\n");
    run(inc, 8, 0);
    printf("\n");
    run(more, 16, 0);
    printf("\n");
    run(notAnswer, 3, 1);
    return 0;
}
