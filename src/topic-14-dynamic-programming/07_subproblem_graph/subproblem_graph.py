"""부분 문제 그래프 — 호출 트리를 접으면 무엇이 남는가.

재귀의 호출 트리와, 같은 문제끼리 겹친 그래프의 정점·간선을 센다.
메모이제이션과 타뷸레이션이 칸을 채우는 순서, 그리디가 본 갈래도
함께 찍는다. 뒤에는 LIS 재귀의 갈래와 남은 일의 수를 센다.

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 subproblem_graph.py`
"""

INF = float("inf")  # 만들 수 없는 금액

coins = None  # None이면 피보나치


def needed(k):
    """k를 풀려면 먼저 필요한 문제들"""
    if coins is None:
        return [k - 1, k - 2] if k > 1 else []
    return [k - c for c in coins if c <= k]


def is_base(k):
    return k <= 1 if coins is None else k == 0


def walk_tree(k):
    """호출 트리의 (정점 수, 간선 수)"""
    nodes, edges = 1, 0
    for x in needed(k):
        sub_nodes, sub_edges = walk_tree(x)
        nodes += sub_nodes
        edges += 1 + sub_edges
    return nodes, edges


def walk_graph(k, order):
    """order에 푼 순서를 쌓고 간선 수를 돌려준다."""
    if k in order:
        return 0
    edges = 0
    for x in needed(k):
        edges += 1 + walk_graph(x, order)
    order.append(k)
    return edges


def greedy(amount):
    """(본 화살표 수, 남은 금액)"""
    arrows = 0
    while True:
        usable = [c for c in coins if c <= amount]
        if not usable:
            return arrows, amount
        amount -= max(usable)
        arrows += 1


def fewest(amount):
    dp = [0] + [INF] * amount
    for a in range(1, amount + 1):
        for c in coins:
            if c <= a and dp[a - c] + 1 < dp[a]:
                dp[a] = dp[a - c] + 1
    return dp[amount]


def run(top, step):
    """step: 칸 간격. 80원 예제는 10원 단위 칸만 본다."""
    nodes, tree_edges = walk_tree(top)
    order = []
    graph_edges = walk_graph(top, order)
    tab = list(range(0, top + 1, step))

    print(f"  call tree : {nodes} vertices, {tree_edges} edges")
    print(f"  graph     : {len(order)} vertices, {graph_edges} edges")
    print("  memo order:" + "".join(f" {k}" for k in order))
    print("  tab order :" + "".join(f" {k}" for k in tab))
    solved = sum(not is_base(k) for k in order)
    filled = sum(not is_base(k) for k in tab)
    print(f"  memo solved {solved}, tab filled {filled} (bases not counted)")

    if coins is not None:
        arrows, rest = greedy(top)
        print(f"  arrows looked at: greedy {arrows}, recursion {tree_edges}, dp {graph_edges}")
        if rest == 0:
            print(f"  answer: greedy {arrows}, dp {fewest(top)}")
        else:
            print(f"  answer: greedy stuck at {rest}, dp {fewest(top)}")


def run_fib(n):
    global coins
    coins = None
    print(f"F({n})")
    run(n, 1)


def run_coin(c, amount, step):
    global coins
    coins = c
    print(f"coins = {{{', '.join(map(str, c))}}}, amount = {amount}")
    run(amount, step)


def lis_branches(arr, i):
    """앞의 i개를 정한 (갈래 수, 남은 일의 가짓수)"""
    branches = {-1: 1}
    for k in range(i):
        branches[k] = sum(b for p, b in branches.items() if p == -1 or arr[p] < arr[k])
    return sum(branches.values()), len(branches)


def run_lis(arr):
    print(f"LIS branches, arr = [{', '.join(map(str, arr))}]")
    print("   i  branches  states (i, prev)")
    for i in range(len(arr) + 1):
        b, states = lis_branches(arr, i)
        print(f"{i:4d} {b:9d} {states:7d}")


if __name__ == "__main__":
    run_fib(5)
    run_fib(6)
    run_coin([2, 3, 5], 6, 1)
    run_coin([50, 40, 10], 80, 10)
    run_coin([1, 3, 4], 6, 1)
    print()
    run_lis([2, 10, 5, 7, 3])
    run_lis([1, 2, 3, 4, 5, 6, 7, 8])
