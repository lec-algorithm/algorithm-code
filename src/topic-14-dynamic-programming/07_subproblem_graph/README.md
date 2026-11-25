# 07. 부분 문제 그래프 (Subproblem Graph)

재귀의 **호출 트리**에서 같은 문제끼리 겹치면 서로 다른 부분 문제만 남은 그래프가
된다. 트리와 그래프의 정점·간선, 메모와 표가 칸을 채우는 순서를 센다. 뒤에는 LIS
재귀의 갈래와 남은 일 `(i, prev)`의 수를 센다.

| 파일 | 내용 |
| --- | --- |
| `subproblemGraph.pseudo` | 트리와 그래프를 걷는 절차, LIS의 갈래 세기 |
| `subproblemGraph.c` | C 구현 |
| `subproblem_graph.py` | Python 구현 |

## 실행

파일을 열고 편집기 오른쪽 위 **▶ 버튼**을 누릅니다. C와 Python 모두 됩니다.

터미널에서 직접 돌리려면 이렇게 합니다.

- 실행

```sh
cd src/topic-14-dynamic-programming/07_subproblem_graph
make -f /work/Makefile subproblemGraph.out && ./subproblemGraph.out
python3 subproblem_graph.py
```

- 결과

```console
F(5)
  call tree : 15 vertices, 14 edges
  graph     : 6 vertices, 8 edges
  memo order: 1 0 2 3 4 5
  tab order : 0 1 2 3 4 5
  memo solved 4, tab filled 4 (bases not counted)
F(6)
  call tree : 25 vertices, 24 edges
  graph     : 7 vertices, 10 edges
  memo order: 1 0 2 3 4 5 6
  tab order : 0 1 2 3 4 5 6
  memo solved 5, tab filled 5 (bases not counted)
coins = {2, 3, 5}, amount = 6
  call tree : 9 vertices, 8 edges
  graph     : 6 vertices, 8 edges
  memo order: 0 2 1 4 3 6
  tab order : 0 1 2 3 4 5 6
  memo solved 5, tab filled 6 (bases not counted)
  arrows looked at: greedy 1, recursion 8, dp 8
  answer: greedy stuck at 1, dp 2
coins = {50, 40, 10}, amount = 80
  call tree : 35 vertices, 34 edges
  graph     : 9 vertices, 17 edges
  memo order: 0 10 20 30 40 50 60 70 80
  tab order : 0 10 20 30 40 50 60 70 80
  memo solved 8, tab filled 8 (bases not counted)
  arrows looked at: greedy 4, recursion 34, dp 17
  answer: greedy 4, dp 2
coins = {1, 3, 4}, amount = 6
  call tree : 24 vertices, 23 edges
  graph     : 7 vertices, 13 edges
  memo order: 0 1 2 3 4 5 6
  tab order : 0 1 2 3 4 5 6
  memo solved 6, tab filled 6 (bases not counted)
  arrows looked at: greedy 3, recursion 23, dp 13
  answer: greedy 3, dp 2

LIS branches, arr = [2, 10, 5, 7, 3]
   i  branches  states (i, prev)
   0         1       1
   1         2       2
   2         4       3
   3         6       4
   4        10       5
   5        12       6
LIS branches, arr = [1, 2, 3, 4, 5, 6, 7, 8]
   i  branches  states (i, prev)
   0         1       1
   1         2       2
   2         4       3
   3         8       4
   4        16       5
   5        32       6
   6        64       7
   7       128       8
   8       256       9
```

두 구현이 같은 결과를 낸다.

- `F(5)`는 호출 15번에 서로 다른 문제가 6개다. 동적 계획법은 정점 6개를 한 번씩만 푼다.
- 6원의 그래프에는 5가 없다. 메모가 5원을 풀지 않은 이유다 (lazy).
- 80원에서 그리디는 화살표 4개, 재귀는 34번, 동적 계획법은 17개를 본다.
  `{2, 3, 5}`의 6원은 겹치는 화살표가 없어 재귀와 동적 계획법이 똑같이 8이다.
- `memo solved`와 `tab filled`는 기저를 빼고, 80원은 10원 단위 칸만 센 것이다.

## 바꿔 보기

- `{50, 40, 10}`의 금액을 120원으로 늘려 보자. 재귀와 동적 계획법의 차이가 벌어진다.
- LIS 배열을 줄어드는 수열로 바꿔 보자. 갈래가 거의 늘지 않는다.

## 다음

다음 예제(O(n log n) LIS)는 표 대신 길이마다 값 하나만 남긴다.
