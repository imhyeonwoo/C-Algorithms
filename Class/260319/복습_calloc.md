## 메모리 동적 할당 + 포인터 개념
- 전체 코드
```c
int *canvas = (int *)calloc(BLK * BLK, sizeof(int));
```
### 1. 포인터 선언
```c
int *canvas
```
- 의미 : `int`형 데이터를 가리키는 포인터 변수
- 즉, canvas $\rightarrow$ 어떤 int 배열의 시작 주소를 가리킴

---

### 2. calloc 함수
```c
calloc(BLK * BLK, sizeof(int))
```
- 의미 : 메모리를 할당하면서 0으로 초기화가지 해주는 함수
---
#### calloc 구조
```c
void* calloc(개수, 크기);
```
- 해석
  - 개수 $\times$ 크기 만큼의 메모리를 할당
  - 0으로 초기화
  - 반환형 : `void*` (어떤 형이든 가리킬 수 있는 포인터)
- 현재 `BLK == 20`이므로 `20 * 20 = 400`개의 `int`형 변수를 위한 메모리를 할당
  - 따라서 총 메모리 : $400 \times 4 = 1600$ bytes

---

### 3. 형변환(Casting)
```c
(int *)calloc(...)
```
- 의미 : `void*`를 `int*`로 형변환
  - `void*` : 타입이 없는 주소
  - `int*` : `int`형 데이터를 가리키는 포인터

> 참고 : C에서는 사실 casting 없어도됨
> C++에서는 반드시 필요

---

### 전체 해석
```
int 400개를 저장할 수 있는 메모리를 만들고
그 주소를 canvas 포인터에 저장한다.

그리고 모든 값을 0으로 초기화한다.
```

> `malloc`와의 차이점 : 초기화 여부
> - `malloc` : 쓰레기값(garbage value) 그대로
> - `calloc` : 0으로 초기화

---

### 메모리 구조 그림
```
canvas → [0][0][0]...[0]  (400개)
          ↑
         주소
```
- 실제로는
```
canvas[0]
canvas[1]
canvas[2]
...
canvas[399]
```
- 즉, 1차원 배열처럼 사용 가능

---

### 2차원 배열처럼 사용하기
```c
canvas[y * BLK + x]
```
- y : 행
- x : 열
- BLK : 한 행의 크기(열의 개수)
- 왜 `y * BLK`를 할까?
  - 한 행에 `BLK`개가 들어있음
  ```
  0행:  0   1   2   3   4  ... 19
  1행: 20  21  22  23  24 ... 39
  2행: 40  41  42  43  44 ... 59
  3행: 60  61  62  63  64 ... 79
  ...
  ```
  - 1차원 배열에서 2차원 배열의 특정 위치로 가려면
  - `y`번째 행으로 가려면 `y * BLK`만큼 건너뛰어야 함
  - `x`번째 열로 가려면 `x`만큼 더 가야 함
  - 즉, `y * BLK + x`만큼 건너뛰면 2차원 배열의 `(y, x)` 위치에 도달
- 예
  - `(x=3, y=2)` 위치를 찾고 싶다
  - 먼저 2행으로 가기
    - 한 행에 20칸 $\rightarrow$ $2 \times 20 = 40$칸 건너뛰어야 함
  - 거기서 3번째 열로 가기
    - 3칸 더 가야 함
  - 총 $40 + 3 = 43$칸 건너뛰면 됨
  - 즉, `canvas[43]`이 `(x=3, y=2)` 위치

![image](https://blog.kakaocdn.net/dna/chbgc9/btqWOf7kFQ5/AAAAAAAAAAAAAAAAAAAAAMS839YiZAiRu8yAbvkAfpOatuO7yOhmiCC4UDyrZ_qU/img.png?credential=yqXZFxpELC7KVnFOS48ylbz2pIh7yKj8&expires=1774969199&allow_ip=&allow_referer=&signature=R4sKyTWFfO4D76vIFIYgb4lTvc4%3D)