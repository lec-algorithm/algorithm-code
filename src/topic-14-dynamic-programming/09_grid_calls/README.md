# 09. 칸마다 부른 횟수 (Grid Calls)

`04_grid_paths`의 재귀가 **칸마다 몇 번 불리는지** 센다. 메모가 없을 때와 있을 때를
견주고, 격자를 키우며 전체 호출 수를 잰다.

| 파일 | 내용 |
| --- | --- |
| `gridCalls.pseudo` | 호출을 세는 절차 |
| `gridCalls.c` | C 구현 |
| `grid_calls.py` | Python 구현 |

## 실행

파일을 열고 편집기 오른쪽 위 **▶ 버튼**을 누릅니다. C와 Python 모두 됩니다.

터미널에서 직접 돌리려면 이렇게 합니다.

- 실행

```sh
cd src/topic-14-dynamic-programming/09_grid_calls
make -f /work/Makefile gridCalls.out && ./gridCalls.out
python3 grid_calls.py
```

- 결과

```console
paths = 48 (last step: from above 24, from the left 24)

plain recursion: calls = 439, outside = 140, most = 48
    1    1    1    1    1    1
    1    2    3    4    5    6
    1    3   #6    4    9   15
    1    4    4   #8    9   24
    1    5    9    9  #18   24
    1    6   15   24   24   48
memo: calls = 65, outside = 10, most = 2
    1    1    1    1    1    1
    1    2    2    2    2    2
    1    2   #2    1    2    2
    1    2    1   #2    1    2
    1    2    2    1   #2    1
    1    2    2    2    1    2

  size     plain    memo
 3 x 3        27      17
 4 x 4        63      29
 5 x 5       159      45
 6 x 6       439      65
 7 x 7      1591      91
 8 x 8      6163     121
 9 x 9     24163     155
10 x 10    94759     193
```

두 구현이 같은 결과를 낸다.

- 전체 호출 439와 65는 `04_grid_paths`의 출력과 같다.
- 메모 없는 쪽에서 칸에 적힌 수는 그 칸까지 오는 길의 수다. `#`은 장애물 칸으로,
  불리기는 하지만 더 내려가지 않는다.
- 메모가 있으면 어느 칸이든 많아야 두 번 불린다. 위 칸과 왼쪽 칸만 부르기 때문이다.

## 바꿔 보기

- `isObstacle`(`is_obstacle`)이 언제나 거짓이 되게 바꿔 보자. 6 × 6에서 길은 252가지다.
- `MAX`를 12로 늘려 메모 없는 쪽이 얼마나 빨리 커지는지 보자.

## 다음

다음 예제(층 그래프)는 `05_shortest_path`의 점화식을 타뷸레이션으로 채운다.
