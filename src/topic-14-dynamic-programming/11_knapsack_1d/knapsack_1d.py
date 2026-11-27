"""한 줄짜리 0/1 배낭 — 채우는 방향이 답을 바꾼다.

06_knapsack의 표를 한 줄로 줄인다. 큰 용량부터 채우면 0/1 배낭(220),
작은 용량부터 채우면 무한 배낭(300)이 된다. 뒤에는 물건이 30개일 때
용량을 10배씩 키우며 표의 칸 수를 센다(의사 다항 시간).

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 knapsack_1d.py`
"""


def print_row(i, dp, step):
    print(f"  {i:<3d}" + "".join(f"{dp[c]:5d}" for c in range(0, len(dp), step)))


def knapsack1d(w, v, n, capacity, down, step):
    """down이 True이면 큰 용량부터(0/1 배낭), False이면 작은 용량부터(무한 배낭)"""
    dp = [0] * (capacity + 1)
    print_row(0, dp, step)
    for i in range(1, n + 1):
        order = range(capacity, w[i] - 1, -1) if down else range(w[i], capacity + 1)
        for c in order:
            if dp[c - w[i]] + v[i] > dp[c]:
                dp[c] = dp[c - w[i]] + v[i]
        print_row(i, dp, step)
    return dp[capacity]


def print_head(capacity, step):
    print("  i\\c" + "".join(f"{c:5d}" for c in range(0, capacity + 1, step)))


if __name__ == "__main__":
    w = [0, 10, 20, 30]
    v = [0, 60, 100, 120]
    n, capacity, step = 3, 50, 10

    print("large capacities first (0/1 knapsack)")
    print_head(capacity, step)
    print(f"best = {knapsack1d(w, v, n, capacity, True, step)}")
    print()

    print("small capacities first (unbounded knapsack)")
    print_head(capacity, step)
    print(f"best = {knapsack1d(w, v, n, capacity, False, step)}")
    print()

    items = 30
    print(f"n = {items}, all combinations 2^n = {2**items}")
    print("              W  bits    cells (n+1)(W+1)")
    for e in range(1, 13):
        W = 10**e
        print(f"{W:15d} {W.bit_length():5d} {(items + 1) * (W + 1):19d}")
