"""편집 거리 — 한 낱말을 다른 낱말로 바꾸는 최소 편집 횟수.

지우기, 넣기, 바꾸기를 한 번씩 세는 dp 표를 채우고, 거꾸로 따라가
두 낱말의 정렬을 복원한다. 동점이면 대각선, 위, 왼쪽 순으로 고른다.

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 edit_distance.py`
"""


def edit_distance(a, b):
    """dp 표를 돌려준다. 답은 dp[-1][-1]"""
    n, m = len(a), len(b)
    dp = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(n + 1):
        dp[i][0] = i
    for j in range(m + 1):
        dp[0][j] = j
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            same = a[i - 1] == b[j - 1]
            dp[i][j] = dp[i - 1][j - 1] + (0 if same else 1)  # 그대로 또는 바꾸기
            dp[i][j] = min(dp[i][j], dp[i - 1][j] + 1)  # 지우기
            dp[i][j] = min(dp[i][j], dp[i][j - 1] + 1)  # 넣기
    return dp


def restore_edits(a, b, dp):
    """정렬한 두 줄을 돌려준다. 빈 자리는 '-'"""
    i, j = len(a), len(b)
    pairs = []
    while i > 0 or j > 0:
        if i > 0 and j > 0 and dp[i][j] == dp[i - 1][j - 1] + (0 if a[i - 1] == b[j - 1] else 1):
            i, j = i - 1, j - 1
            pairs.append((a[i], b[j]))
        elif i > 0 and dp[i][j] == dp[i - 1][j] + 1:
            i -= 1
            pairs.append((a[i], "-"))
        else:
            j -= 1
            pairs.append(("-", b[j]))
    pairs.reverse()  # 거꾸로 모았으므로 뒤집는다
    return "".join(x for x, _ in pairs), "".join(y for _, y in pairs)


def run(a, b, show):
    dp = edit_distance(a, b)
    print(f"{a} -> {b}: {dp[-1][-1]}")
    if show:
        print("       " + "".join(f"  {c}" for c in b))
        for i, row in enumerate(dp):
            print(f"  {' ' if i == 0 else a[i - 1]} " + "".join(f"{v:3d}" for v in row))
    top, bottom = restore_edits(a, b, dp)
    print(f"  {top}")
    print(f"  {bottom}")
    edits = ""
    for x, y in zip(top, bottom):
        if x == "-":
            edits += f" insert {y};"
        elif y == "-":
            edits += f" delete {x};"
        elif x != y:
            edits += f" {x} to {y};"
    print(" " + edits)


if __name__ == "__main__":
    run("kitten", "sitting", True)
    run("GATTACA", "GCATGCT", False)
    run("sunday", "saturday", False)
