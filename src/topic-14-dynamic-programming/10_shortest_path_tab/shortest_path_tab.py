"""최단 경로 (간선 k개) — 층 그래프를 타뷸레이션으로 채운다.

05_shortest_path와 같은 그래프, 같은 점화식이다. 남은 간선 수가 0인
층부터 한 층씩 채우고 next를 따라 길을 복원한다. 같은 문제를 메모로
풀었을 때 푸는 칸 수도 세어 견준다.

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 shortest_path_tab.py`
"""

INF = float("inf")  # 갈 수 없음

# graph[u][x]: u -> x 간선의 비용. 0이면 간선이 없다.
graph = [
    [0, 1, 2, 0, 0, 0],  # 0 -> 1 (1), 0 -> 2 (2)
    [0, 0, 0, 6, 0, 0],  # 1 -> 3 (6)
    [0, 2, 0, 4, 3, 0],  # 2 -> 1 (2), 2 -> 3 (4), 2 -> 4 (3)
    [0, 0, 0, 0, 0, 3],  # 3 -> 5 (3)
    [0, 0, 0, 1, 0, 5],  # 4 -> 3 (1), 4 -> 5 (5)
    [0, 0, 0, 0, 0, 0],  # 5: 나가는 간선 없음
]
V = len(graph)


def shortest_tab(dst, K):
    """(S, next)를 돌려준다. S[k][u]는 u에서 dst로 간선 k개로 가는 최소 비용"""
    S = [[INF] * V for _ in range(K + 1)]
    nxt = [[-1] * V for _ in range(K + 1)]
    S[0][dst] = 0
    for k in range(1, K + 1):
        for u in range(V):
            for x in range(V):
                if graph[u][x] == 0 or S[k - 1][x] == INF:
                    continue
                if graph[u][x] + S[k - 1][x] < S[k][u]:
                    S[k][u] = graph[u][x] + S[k - 1][x]
                    nxt[k][u] = x
    return S, nxt


def count_memo(u, k, reached):
    """src에서 시작한 메모이제이션이 푸는 칸의 수"""
    if k == 0 or (k, u) in reached:
        return 0
    reached.add((k, u))
    return 1 + sum(count_memo(x, k - 1, reached) for x in range(V) if graph[u][x] != 0)


def run(src, dst, K):
    print(f"{src} -> {dst} with exactly {K} edges")
    S, nxt = shortest_tab(dst, K)

    print("  k\\u" + "".join(f"{u:5d}" for u in range(V)))
    for k in range(K + 1):
        print(f"  {k:<3d}" + "".join("  INF" if c == INF else f"{c:5d}" for c in S[k]))

    print(f"  table filled {K * V} cells, memo would solve {count_memo(src, K, set())}")
    if S[K][src] == INF:
        print("  no path")
        return
    path = [src]
    for k in range(K, 0, -1):
        path.append(nxt[k][path[-1]])
    print(f"  path: {' -> '.join(map(str, path))} (cost {S[K][src]})")


if __name__ == "__main__":
    run(0, 3, 2)
    print()
    run(0, 3, 3)
    print()
    run(0, 3, 4)
    print()
    run(0, 5, 4)
