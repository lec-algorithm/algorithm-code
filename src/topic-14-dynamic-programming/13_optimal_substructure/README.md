# 13. 최적 부분 구조 (Optimal Substructure)

`S -> M -> T`의 두 구간에서 노선을 하나씩 고른다. **전체의 최저**와 **구간마다의 최저를
이어 붙인 것**을 세 규칙에서 견주고, 상태를 더해 다시 푼다.

| 파일 | 내용 |
| --- | --- |
| `optimalSubstructure.pseudo` | 세 규칙과 상태를 더한 풀이 |
| `optimalSubstructure.c` | C 구현 |
| `optimal_substructure.py` | Python 구현 |

## 실행

파일을 열고 편집기 오른쪽 위 **▶ 버튼**을 누릅니다. C와 Python 모두 됩니다.

터미널에서 직접 돌리려면 이렇게 합니다.

- 실행

```sh
cd src/topic-14-dynamic-programming/13_optimal_substructure
make -f /work/Makefile optimalSubstructure.out && ./optimalSubstructure.out
python3 optimal_substructure.py
```

- 결과

```console
sum of fares
  S->M \ M->T    red   blue  green
  red              9      7      8
  blue            10      8      9
  green           13     11     12
  best  = 7 (red 3 + blue 4)
  parts = 7 (red 3 + blue 4)
    after red  : rest = 4, total = 7
    after blue : rest = 4, total = 8
    after green: rest = 4, total = 11
  with state = 7

same line twice: 3 off
  S->M \ M->T    red   blue  green
  red              6      7      8
  blue            10      5      9
  green           13     11      9
  best  = 5 (blue 4 + blue 1)
  parts = 7 (red 3 + blue 4)
    after red  : rest = 3, total = 6
    after blue : rest = 1, total = 5
    after green: rest = 2, total = 9
  with state = 5

within 8 minutes
  S->M \ M->T    red   blue  green
  red            INF    INF    INF
  blue            10      8      9
  green           13     11     12
  best  = 8 (blue 4 + blue 4)
  parts = INF (red 3 + blue 4)
    after red  : rest = INF, total = INF
    after blue : rest = 4, total = 8
    after green: rest = 4, total = 11
  with state = 8
```

두 구현이 같은 결과를 낸다.

- `sum`: 둘 다 7이다. 전체의 최저를 이루는 두 구간이 각각 그 구간의 최저다.
- `same line`: 전체의 최저 5는 파랑 + 파랑인데, `S -> M`의 최저는 빨강이다.
- `within 8 minutes`: 최저끼리 이으면 시간이 넘어 갈 수 없다(`INF`).
- 타고 온 노선이나 남은 시간을 상태로 더하면(`with state`) 세 규칙 모두 전체의 최저와 같다.

## 바꿔 보기

- `LIMIT`을 11로 늘려 보자. 시간 제한이 없는 것과 같아진다.
- 할인을 0으로 바꾸면 `parts`와 `best`가 다시 같아진다.

## 다음

주제 14의 예제는 여기까지다. 강의 자료의 정리로 이어진다.
