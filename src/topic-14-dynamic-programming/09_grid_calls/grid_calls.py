"""격자 경로 — 재귀가 칸마다 몇 번 불리는가.

04_grid_paths와 같은 재귀를 메모 없이, 메모를 붙여 돌리며 칸마다
불린 횟수를 센다. 격자를 키우며 전체 호출 수도 견준다. 앞에는 길을
모두 만들어 마지막 걸음이 위에서 왔는지 왼쪽에서 왔는지 센다.

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 grid_calls.py`
"""

MAX = 10

goal = 5  # 목표는 (goal, goal)
use_memo = False  # False이면 표 없이 순수 재귀
calls = 0
outside = 0
count = []
known = set()


def is_obstacle(x, y):
    """대각선의 (2, 2) (3, 3) (4, 4). 목표와 겹치면 뺀다."""
    return x == y and 2 <= x <= 4 and x < goal


def walk(x, y):
    global calls, outside
    calls += 1
    if x > goal or y > goal:
        outside += 1
        return
    count[x][y] += 1
    if (x == goal and y == goal) or is_obstacle(x, y):
        return
    if use_memo and (x, y) in known:
        return
    walk(x + 1, y)
    walk(x, y + 1)
    known.add((x, y))


def list_paths(x, y, last, ends):
    """길을 하나씩 끝까지 만들어 마지막 걸음을 ends에 센다."""
    if x > goal or y > goal or is_obstacle(x, y):
        return
    if x == goal and y == goal:
        ends[last] += 1
        return
    list_paths(x + 1, y, "up", ends)
    list_paths(x, y + 1, "left", ends)


def run_walk(size, memo):
    global goal, use_memo, calls, outside, count, known
    goal = size - 1
    use_memo = memo
    calls = outside = 0
    count = [[0] * size for _ in range(size)]
    known = set()
    walk(0, 0)


def print_counts(label):
    most = max(max(row) for row in count)
    print(f"{label}: calls = {calls}, outside = {outside}, most = {most}")
    for x, row in enumerate(count):
        cells = [f"#{v}" if is_obstacle(x, y) else str(v) for y, v in enumerate(row)]
        print("".join(f"{cell:>5}" for cell in cells))


if __name__ == "__main__":
    ends = {"up": 0, "left": 0}
    list_paths(0, 0, "left", ends)
    print(f"paths = {ends['up'] + ends['left']} (last step: from above {ends['up']}, from the left {ends['left']})")
    print()

    run_walk(6, False)
    print_counts("plain recursion")
    run_walk(6, True)
    print_counts("memo")

    print()
    print("  size     plain    memo")
    for size in range(3, MAX + 1):
        run_walk(size, False)
        plain = calls
        run_walk(size, True)
        print(f"{size:2d} x {size:<2d} {plain:8d} {calls:7d}")
