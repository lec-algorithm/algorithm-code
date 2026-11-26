"""최적 부분 구조 — 전체의 최적 안의 부분도 최적인가.

작은 무방향 그래프에서 S에서 T로 가는 단순 경로를 모두 만들어 세 가지를
묻는다. 가장 저렴한 길, 가장 긴 단순 경로, 간선당 평균 비용이 가장 낮은 길.
전체의 최적이 지나는 정점 M마다, S -> M 부분을 그 구간의 최적으로 바꿔
끼워 본다.

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 optimal_substructure.py`
"""

names = "SABCDT"
w = {}  # w[(u, v)]: 간선 비용


def add_edge(u, v, c):
    w[(u, v)] = w[(v, u)] = c


def cost(path):
    return sum(w[(a, b)] for a, b in zip(path, path[1:]))


def collect(path, dst, out):
    """path에서 이어 dst까지 가는 단순 경로를 모두 out에 모은다."""
    u = path[-1]
    if u == dst:
        out.append(path)
        return
    for x in names:
        if (u, x) in w and x not in path:
            collect(path + x, dst, out)


def better(goal, a, b):
    """a가 b보다 나은가. 평균은 분수를 곱셈으로 견준다."""
    if goal == "cheapest":
        return cost(a) < cost(b)
    if goal == "longest":
        return cost(a) > cost(b)
    return cost(a) * (len(b) - 1) < cost(b) * (len(a) - 1)


def best(goal, src, dst):
    out = []
    collect(src, dst, out)
    top = out[0]
    for p in out[1:]:
        if better(goal, p, top):
            top = p
    return top


def show(path, goal):
    s = " ".join(path)
    if goal == "mean":
        n = len(path) - 1
        return f"{s} ({cost(path)}/{n} = {cost(path) / n:.2f})"
    return f"{s} ({cost(path)})"


def run(goal, title):
    whole = best(goal, "S", "T")
    print(f"{title}: {show(whole, goal)}")
    for i in range(1, len(whole) - 1):
        m = whole[i]
        part = whole[: i + 1]
        q = best(goal, "S", m)
        if not better(goal, q, part):
            print(f"  M = {m}: part {show(part, goal)} is optimal")
            continue
        print(f"  M = {m}: part {show(part, goal)}, best {show(q, goal)}")
        r = q + whole[i + 1 :]  # 바꿔 끼운다
        repeat = next((x for x in whole[i + 1 :] if x in q), None)
        if repeat:
            print(f"    swapped: repeats {repeat}")
        else:
            print(f"    swapped: {show(r, goal)}")


if __name__ == "__main__":
    for u, v, c in (("S", "A", 3), ("S", "B", 4), ("A", "C", 2), ("A", "D", 4),
                    ("B", "D", 2), ("C", "D", 7), ("C", "T", 8), ("D", "T", 8)):
        add_edge(u, v, c)

    run("cheapest", "cheapest")
    print()
    run("longest", "longest ")
    print()
    run("mean", "mean    ")
