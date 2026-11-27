"""LIS를 O(n log n)에 — 길이마다 가장 작은 끝 값만 남긴다.

원소마다 tails에서 들어갈 자리를 이진 검색으로 찾아 바꾸거나 붙인다.
이진 검색의 비교 수를 세어 O(n^2) 표의 비교 수 n(n-1)/2와 견준다.
마지막 배열은 tails가 답 수열이 아닌 예다.

실행: 편집기 오른쪽 위 ▶ 버튼, 또는 `python3 lis_nlogn.py`
"""

trace = False  # True이면 원소마다 한 줄씩 찍는다
comparisons = 0  # 이진 검색의 비교 수


def lower_bound(tails, x):
    """x 이상인 첫 칸. 없으면 len(tails)"""
    global comparisons
    seen = []
    lo, hi = 0, len(tails)
    while lo < hi:
        mid = lo + (hi - lo) // 2
        comparisons += 1
        seen.append(tails[mid])
        if tails[mid] >= x:
            hi = mid
        else:
            lo = mid + 1
    if trace:
        print(f"  {x:3d}: compared {seen}", end="")
    return lo


def lis_tails(arr):
    tails = []
    for x in arr:
        pos = lower_bound(tails, x)
        if pos == len(tails):
            what = "append"
            tails.append(x)
        else:
            what = "replace"
            tails[pos] = x
        if trace:
            print(f", {what} -> {tails}")
    return tails


def run(arr, show):
    global trace, comparisons
    n = len(arr)
    print(f"arr = {arr}")
    trace = show
    comparisons = 0
    tails = lis_tails(arr)
    print(f"length = {len(tails)}, tails = {tails}")
    print(f"comparisons = {comparisons}, O(n^2) table = {n * (n - 1) // 2}")


if __name__ == "__main__":
    run([10, 9, 2, 5, 3, 7, 101, 18], True)
    print()
    run([1, 2, 3, 4, 5, 6, 7, 8], False)
    print()
    run([34, 7, 52, 19, 61, 23, 5, 48, 70, 12, 39, 66, 28, 80, 45, 90], False)
    print()
    run([3, 4, 1], True)
