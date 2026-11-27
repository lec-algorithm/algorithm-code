# 08. O(n log n) LIS

LIS의 **길이**를 O(n log n)에 구한다. 길이마다 가장 작은 끝 값만 `tails`에 남기고,
새 원소가 들어갈 자리를 이진 검색으로 찾는다.

| 파일 | 내용 |
| --- | --- |
| `lisNlogn.pseudo` | `LisTails`와 이진 검색 |
| `lisNlogn.c` | C 구현 |
| `lis_nlogn.py` | Python 구현 |

## 실행

파일을 열고 편집기 오른쪽 위 **▶ 버튼**을 누릅니다. C와 Python 모두 됩니다.

터미널에서 직접 돌리려면 이렇게 합니다.

- 실행

```sh
cd src/topic-14-dynamic-programming/08_lis_nlogn
make -f /work/Makefile lisNlogn.out && ./lisNlogn.out
python3 lis_nlogn.py
```

- 결과

```console
arr = [10, 9, 2, 5, 3, 7, 101, 18]
   10: compared [], append -> [10]
    9: compared [10], replace -> [9]
    2: compared [9], replace -> [2]
    5: compared [2], append -> [2, 5]
    3: compared [5, 2], replace -> [2, 3]
    7: compared [3], append -> [2, 3, 7]
  101: compared [3, 7], append -> [2, 3, 7, 101]
   18: compared [7, 101], replace -> [2, 3, 7, 18]
length = 4, tails = [2, 3, 7, 18]
comparisons = 10, O(n^2) table = 28

arr = [1, 2, 3, 4, 5, 6, 7, 8]
length = 8, tails = [1, 2, 3, 4, 5, 6, 7, 8]
comparisons = 13, O(n^2) table = 28

arr = [34, 7, 52, 19, 61, 23, 5, 48, 70, 12, 39, 66, 28, 80, 45, 90]
length = 7, tails = [5, 12, 23, 28, 45, 80, 90]
comparisons = 32, O(n^2) table = 120

arr = [3, 4, 1]
    3: compared [], append -> [3]
    4: compared [3], append -> [3, 4]
    1: compared [4, 3], replace -> [1, 4]
length = 2, tails = [1, 4]
comparisons = 3, O(n^2) table = 3
```

두 구현이 같은 결과를 낸다.

- 예제 배열에서 비교는 10번으로, O(n^2) 표의 28번보다 적다.
- `tails`는 언제나 순증가하므로 이진 검색을 쓸 수 있다.
- 마지막 배열 `[3, 4, 1]`의 `tails`는 `[1, 4]`다. 1은 4보다 뒤에 있으므로 이것은
  부분수열이 아니다. 길이 2만 맞다.

## 바꿔 보기

- 원소를 늘려 비교 수가 얼마나 차이 나는지 보자. (C는 `MAX_N`인 100개까지)
- `tails[mid] >= x`를 `>`로 바꾸면 같은 수도 이을 수 있는(비감소) 수열의 길이가 된다.
  `[2, 2, 2]`로 확인해 보자.

## 다음

다음 예제(칸마다 부른 횟수)는 격자 경로 재귀가 어느 칸을 몇 번 부르는지 센다.
