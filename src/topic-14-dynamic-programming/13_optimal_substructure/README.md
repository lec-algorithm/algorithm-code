# 13. 최적 부분 구조 (Optimal Substructure)

작은 무방향 그래프에서 S에서 T로 가는 단순 경로를 모두 만들어 **가장 저렴한 길**, **가장 긴
단순 경로**, **간선당 평균 비용이 가장 낮은 길**을 구한다. 전체의 최적이 지나는 정점 M마다
`S -> M` 부분을 그 구간의 최적으로 바꿔 끼워 본다.

| 파일 | 내용 |
| --- | --- |
| `optimalSubstructure.pseudo` | 바꿔 끼우기 실험 |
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
cheapest: S A C T (13)
  M = A: part S A (3) is optimal
  M = C: part S A C (5) is optimal

longest : S A D C T (22)
  M = A: part S A (3), best S B D T C A (24)
    swapped: repeats D
  M = D: part S A D (7), best S A C T D (21)
    swapped: repeats C
  M = C: part S A D C (14), best S A D T C (23)
    swapped: repeats T

mean    : S B D A C T (20/5 = 4.00)
  M = B: part S B (4/1 = 4.00), best S A D B (9/3 = 3.00)
    swapped: repeats D
  M = D: part S B D (6/2 = 3.00) is optimal
  M = A: part S B D A (10/3 = 3.33), best S A (3/1 = 3.00)
    swapped: S A C T (13/3 = 4.33)
  M = C: part S B D A C (12/4 = 3.00), best S A C (5/2 = 2.50)
    swapped: S A C T (13/3 = 4.33)
```

두 구현이 같은 결과를 낸다.

- 가장 저렴한 길은 어느 정점에서 잘라도 부분이 그 구간의 최적이다. 최적 부분 구조가 있다.
- 가장 긴 단순 경로는 더 긴 부분이 있지만, 바꿔 끼우면 정점이 겹쳐(`repeats`) 단순 경로가 되지 않는다.
- 평균 비용은 `S A`(3.00)가 `S B D A`(3.33)보다 낮은데, 바꿔 끼운 `S A C T`는 4.33으로 전체가 오히려
  나빠진다. 간선 수가 달라지면 평균이 더하기로 쪼개지지 않기 때문이다.
- 그래프는 간선 8개, 단순 경로를 모두 만들어 견주므로 정점이 많으면 쓸 수 없다.

## 바꿔 보기

- `C`와 `T` 사이 비용을 1로 바꿔 보자. 세 가지 답이 어떻게 달라지는가.
- 간선 `A`-`B`(비용 1)를 더해 보자. 가장 긴 단순 경로가 길어진다.

## 다음

주제 14의 예제는 여기까지다. 강의 자료의 정리로 이어진다.
