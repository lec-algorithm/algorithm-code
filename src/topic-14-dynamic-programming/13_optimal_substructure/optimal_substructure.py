"""최적 부분 구조 — 부분이 최적이면 전체도 최적인가.

S -> M -> T의 두 구간에 노선이 셋씩 있다. 아홉 조합의 요금을 모두 찍고,
전체의 최저와 구간마다의 최저를 이어 붙인 것을 견준다. 환승 할인이나
시간 제한이 붙으면 둘이 어긋나고, 상태를 더하면 다시 맞는다.

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 optimal_substructure.py`
"""

LIMIT = 8
INF = float("inf")  # 갈 수 없음

lines = ["red", "blue", "green"]
cost1, time1 = [3, 4, 7], [6, 3, 2]  # S -> M
cost2, time2 = [6, 4, 5], [3, 5, 4]  # M -> T
N = len(lines)


def second(rule, i, j):
    """앞에서 i를 탄 뒤 j를 탈 때 둘째 구간의 요금"""
    if rule == "limit" and time1[i] + time2[j] > LIMIT:
        return INF
    if rule == "transfer" and i == j:
        return cost2[j] - 3
    return cost2[j]


def cell(v):
    return "INF" if v == INF else str(v)


def run(rule, title):
    print(title)
    print("  S->M \\ M->T" + "".join(f"{name:>7}" for name in lines))

    best, bi, bj = INF, 0, 0
    for i in range(N):
        totals = [cost1[i] + second(rule, i, j) for j in range(N)]
        print(f"  {lines[i]:<11}" + "".join(f"{cell(t):>7}" for t in totals))
        for j, t in enumerate(totals):
            if t < best:
                best, bi, bj = t, i, j
    print(f"  best  = {best} ({lines[bi]} {cost1[bi]} + {lines[bj]} {second(rule, bi, bj)})")

    # 구간마다 가장 저렴한 것끼리
    pi, pj = cost1.index(min(cost1)), cost2.index(min(cost2))
    print(f"  parts = {cell(cost1[pi] + second(rule, pi, pj))} ({lines[pi]} {cost1[pi]} + {lines[pj]} {cost2[pj]})")

    # 상태마다 남은 구간을 따로 푼다
    top = INF
    for i in range(N):
        rest = min(second(rule, i, j) for j in range(N))
        total = cost1[i] + rest
        top = min(top, total)
        print(f"    after {lines[i]:<5}: rest = {cell(rest)}, total = {cell(total)}")
    print(f"  with state = {top}")


if __name__ == "__main__":
    run("sum", "sum of fares")
    print()
    run("transfer", "same line twice: 3 off")
    print()
    run("limit", "within 8 minutes")
