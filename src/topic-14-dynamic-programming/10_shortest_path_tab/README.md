# 10. 최단 경로 타뷸레이션 (층 그래프)

`05_shortest_path`와 같은 그래프, 같은 점화식을 **남은 간선 수가 적은 층부터** 채운다.
`next`를 따라 길을 복원하고, 메모로 풀었다면 푸는 칸 수도 함께 찍는다.

| 파일 | 내용 |
| --- | --- |
| `shortestPathTab.pseudo` | 점화식과 채우는 순서 |
| `shortestPathTab.c` | C 구현 |
| `shortest_path_tab.py` | Python 구현 |

## 실행

파일을 열고 편집기 오른쪽 위 **▶ 버튼**을 누릅니다. C와 Python 모두 됩니다.

터미널에서 직접 돌리려면 이렇게 합니다.

- 실행

```sh
cd src/topic-14-dynamic-programming/10_shortest_path_tab
make -f /work/Makefile shortestPathTab.out && ./shortestPathTab.out
python3 shortest_path_tab.py
```

- 결과

```console
0 -> 3 with exactly 2 edges
  k\u    0    1    2    3    4    5
  0    INF  INF  INF    0  INF  INF
  1    INF    6    4  INF    1  INF
  2      6  INF    4  INF  INF  INF
  table filled 12 cells, memo would solve 3
  path: 0 -> 2 -> 3 (cost 6)

0 -> 3 with exactly 3 edges
  k\u    0    1    2    3    4    5
  0    INF  INF  INF    0  INF  INF
  1    INF    6    4  INF    1  INF
  2      6  INF    4  INF  INF  INF
  3      6  INF  INF  INF  INF  INF
  table filled 18 cells, memo would solve 6
  path: 0 -> 2 -> 4 -> 3 (cost 6)

0 -> 3 with exactly 4 edges
  k\u    0    1    2    3    4    5
  0    INF  INF  INF    0  INF  INF
  1    INF    6    4  INF    1  INF
  2      6  INF    4  INF  INF  INF
  3      6  INF  INF  INF  INF  INF
  4    INF  INF  INF  INF  INF  INF
  table filled 24 cells, memo would solve 8
  no path

0 -> 5 with exactly 4 edges
  k\u    0    1    2    3    4    5
  0    INF  INF  INF  INF  INF    0
  1    INF  INF  INF    3    5  INF
  2    INF    9    7  INF    4  INF
  3      9  INF    7  INF  INF  INF
  4      9  INF  INF  INF  INF  INF
  table filled 24 cells, memo would solve 8
  path: 0 -> 2 -> 4 -> 3 -> 5 (cost 9)
```

두 구현이 같은 결과를 낸다.

- `0 -> 3`, 간선 3개의 답 6과 길은 `05_shortest_path`와 같다. 표는 18칸을 다 채우고
  메모는 6칸만 푼다.
- 간선 4개로는 3에 닿을 수 없다(`no path`). 도착점이 5면 9다.

## 바꿔 보기

- 길을 복원하지 않는다면 층 두 개만 남겨도 된다. `S`를 두 줄로 줄여 보자.
- `run(0, 5, 3)`을 더해 보자. `0 -> 2 -> 3 -> 5`(9)가 나온다.

## 다음

다음 예제(한 줄짜리 배낭)는 `06_knapsack`의 표를 한 줄로 줄인다.
