# 12. 편집 거리 (Edit Distance)

한 낱말을 다른 낱말로 바꾸는 **최소 편집 횟수**(지우기, 넣기, 바꾸기)를 구하고,
표를 거꾸로 따라가 두 낱말의 정렬을 복원한다. 강의에서는 참고로 다룬다.

| 파일 | 내용 |
| --- | --- |
| `editDistance.pseudo` | 점화식과 복원 |
| `editDistance.c` | C 구현 |
| `edit_distance.py` | Python 구현 |

## 실행

파일을 열고 편집기 오른쪽 위 **▶ 버튼**을 누릅니다. C와 Python 모두 됩니다.

터미널에서 직접 돌리려면 이렇게 합니다.

- 실행

```sh
cd src/topic-14-dynamic-programming/12_edit_distance
make -f /work/Makefile editDistance.out && ./editDistance.out
python3 edit_distance.py
```

- 결과

```console
kitten -> sitting: 3
         s  i  t  t  i  n  g
      0  1  2  3  4  5  6  7
  k   1  1  2  3  4  5  6  7
  i   2  2  1  2  3  4  5  6
  t   3  3  2  1  2  3  4  5
  t   4  4  3  2  1  2  3  4
  e   5  5  4  3  2  2  3  4
  n   6  6  5  4  3  3  2  3
  kitten-
  sitting
  k to s; e to i; insert g;
GATTACA -> GCATGCT: 4
  GATTACA
  GCATGCT
  A to C; T to A; A to G; A to T;
sunday -> saturday: 3
  s--unday
  saturday
  insert a; insert t; n to r;
```

두 구현이 같은 결과를 낸다.

- `kitten`을 `sitting`으로 바꾸려면 세 번 고친다.
- 정렬에서 `-`는 빈 자리다. 위가 `-`면 넣기, 아래가 `-`면 지우기다.
- 동점이면 대각선, 위, 왼쪽 순으로 고른다. 순서를 바꾸면 횟수는 같고 정렬만 달라질 수 있다.

## 바꿔 보기

- 바꾸기의 비용을 2로 올려 보자(표와 복원 두 곳). 지우고 넣는 것과 같아진다.
- 낱말을 바꿔 보자. C는 한 바이트를 한 글자로 세므로 한글은 Python으로 돌린다.

## 다음

주제 14의 예제는 여기까지다. 동적 계획법의 두 조건(겹치는 부분 문제, 최적
부분 구조)은 강의 자료에서 정리한다.
