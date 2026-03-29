# Connected Component Analysis / Flood Fill 정리
_기준 코드: 사용자가 작성한 C 코드_

---

## 1. 전체 코드의 역할 한 줄 요약

이 코드는 2차원 배열 `canvas`를 전체 탐색하면서,
값이 `1`인 칸들을 **서로 연결된 덩어리(component)** 단위로 찾아서
각 덩어리에 `2, 3, 4, ...` 같은 **label**을 붙이는 코드다.

즉,

- `0` : 배경(background)
- `1` : 아직 라벨링되지 않은 물체(또는 영역)
- `2, 3, 4, ...` : 서로 다른 connected component 번호

를 의미한다.

---

## 2. 기준 코드

```c
#include <stdio.h>
#include <stdlib.h>

#define ROW 7
#define COL 7

int canvas[ROW][COL] = {0, 0, 0, 0, 0, 0, 0, 
                        0, 0, 1, 1, 1, 0, 0, 
                        0, 1, 0, 0, 0, 1, 0, 
                        0, 1, 0, 0, 0, 1, 0, 
                        0, 1, 0, 0, 1, 0, 0, 
                        0, 0, 1, 1, 1, 0, 0, 
                        0, 0, 0, 0, 0, 0, 0};

/* Function Prototypes */
void display_canvas(int canvas[][7]);
void fill(int x, int y, int label);     // (x,y)를 label로 채우는 함수
void connected_component();

/* Main Function */
int main(void) {
    connected_component();

    display_canvas(canvas);

    return 0;
}

/* Function Implementations */
void display_canvas(int canvas[][7]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%-2d", canvas[i][j]);
        }
        printf("\n");
    }
}

void fill(int x, int y, int label) {
    /* Terminate Condition */
    if (canvas[y][x] != 1)
        return;
    // 현재 칸을 label로
    canvas[y][x] = label;
    /* Call Myself */
    fill(x - 1, y, label);
    fill(x + 1, y, label);
    fill(x, y - 1, label);
    fill(x, y + 1, label);
}

void connected_component() {
    int label = 2;  // 첫 label은 2로 지정

    // 전체 탐색
    for (int y = 0; y < ROW; y++) {
        for (int x = 0; x < COL; x++) {
            if (canvas[y][x] == 1) {
                fill(x, y, label);
                label++;
            }
        }
    }
}
```

---

## 3. 이 코드가 푸는 문제: Connected Component Analysis

### 3-1. Connected Component가 무엇인가?

2차원 배열에서 어떤 값들(여기서는 `1`)이 **상하좌우로 연결**되어 있으면
그것을 하나의 **connected component(연결 요소, 연결 덩어리)**라고 본다.

예를 들어:

```text
0 0 1 1 0
0 0 1 0 0
1 0 0 0 1
1 1 0 1 1
0 0 0 0 0
```

이 배열에는 `1`들이 여러 덩어리로 나뉘어 있다.
각 덩어리를 따로 구분하려면 label을 붙여야 한다.

---

## 4. `canvas[y][x]`와 `(x, y)`가 왜 헷갈리는가?

이건 가장 중요한 부분 중 하나다.

### 4-1. `(x, y)`는 좌표

수학 좌표처럼 생각하면:

- `x` : 가로 방향
- `y` : 세로 방향

즉 `(x, y)`는 "가로 x칸, 세로 y칸 간 위치"를 의미한다.

예:

```text
(x = 4, y = 3)
```

는 가로로 4칸, 세로로 3칸 간 위치다.

### 4-2. 그런데 배열은 `[row][col]`

C의 2차원 배열은 다음 형태로 접근한다.

```c
array[row][col]
```

즉:

- 첫 번째 인덱스 = 행(row) = 세로 = `y`
- 두 번째 인덱스 = 열(col) = 가로 = `x`

그래서 좌표 `(x, y)`는 배열에서는:

```c
canvas[y][x]
```

가 된다.

![image](https://blog.kakaocdn.net/dna/chbgc9/btqWOf7kFQ5/AAAAAAAAAAAAAAAAAAAAAMS839YiZAiRu8yAbvkAfpOatuO7yOhmiCC4UDyrZ_qU/img.png?credential=yqXZFxpELC7KVnFOS48ylbz2pIh7yKj8&expires=1774969199&allow_ip=&allow_referer=&signature=R4sKyTWFfO4D76vIFIYgb4lTvc4%3D)

### 4-3. 왜 `[x][y]`가 아니냐?

배열은 좌표계가 아니라 **행-열(row-col)** 구조이기 때문이다.

예를 들어:

```c
int arr[3][4];
```

는 이렇게 생긴다.

```text
arr[0][0] arr[0][1] arr[0][2] arr[0][3]
arr[1][0] arr[1][1] arr[1][2] arr[1][3]
arr[2][0] arr[2][1] arr[2][2] arr[2][3]
```

여기서:

- 첫 번째 인덱스 = 몇 번째 줄인지
- 두 번째 인덱스 = 그 줄 안에서 몇 번째 칸인지

따라서 `(x, y)` 좌표를 배열에 넣으면 반드시 `[y][x]`가 된다.

### 4-4. 한 줄로 외우기

> 좌표 `(x, y)` → 배열에서는 `[y][x]`

또는

> 세로 먼저, 가로 나중

---

## 5. `display_canvas()`에서 왜 `canvas[i][j]`인가?

```c
void display_canvas(int canvas[][7]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%-2d", canvas[i][j]);
        }
        printf("\n");
    }
}
```

여기서:

- `i`는 row(행), 즉 `y`
- `j`는 col(열), 즉 `x`

즉 사실상 이것도

```c
canvas[y][x]
```

와 같은 형태다.

단지 변수 이름이 `x`, `y`가 아니라 `i`, `j`일 뿐이다.

---

## 6. `connected_component()`의 역할

```c
void connected_component() {
    int label = 2;

    for (int y = 0; y < ROW; y++) {
        for (int x = 0; x < COL; x++) {
            if (canvas[y][x] == 1) {
                fill(x, y, label);
                label++;
            }
        }
    }
}
```

이 함수는 **전체 배열을 한 칸씩 훑는 함수**다.

### 6-1. 왜 전체 탐색이 필요한가?

Connected component는 하나만 있는 게 아니라 여러 개 있을 수 있다.

따라서:

- 배열 전체를 다 보면서
- **아직** 라벨링되지 않은 `1`을 만나면
- 그 지점에서 새로운 component를 시작해야 한다.

### 6-2. `label = 2`부터 시작하는 이유

현재 배열의 의미를 이렇게 정했기 때문이다.

- `0` : 배경
- `1` : 아직 방문 안 한 component
- `2 이상` : 라벨링된 component 번호

그래서 첫 component는 `2`,
다음 component는 `3`,
그다음은 `4` ...

이렇게 된다.

### 6-3. `label++`는 왜 여기서 하나?

```c
if (canvas[y][x] == 1) {
    fill(x, y, label);
    label++;
}
```

이건 엄청 중요하다.

`fill(x, y, label)`은 **하나의 connected component 전체를 전부 같은 label로 바꾸는 함수**다.

즉 `fill()`이 끝났다는 뜻은:

> 하나의 덩어리를 다 처리했다

는 뜻이다.

그래서 그 다음 새로운 component를 위해 label을 1 증가시키는 것이다.

### 6-4. 왜 `label++`를 `fill()` 안에서 하면 안 되나?

`fill()` 안은 **같은 component 내부를 계속 퍼져나가는 과정**이다.

그 안에서 `label++`를 하면 같은 component 안에서도 숫자가 바뀌어버린다.
그러면 하나의 덩어리가 서로 다른 label로 쪼개지는 문제가 생긴다.

즉:

- `fill()` : 한 덩어리 전체를 같은 번호로 칠해야 함
- `connected_component()` : 새로운 덩어리를 만났을 때만 label 증가

---

## 7. `fill()`의 역할

```c
void fill(int x, int y, int label) {
    if (canvas[y][x] != 1)
        return;

    canvas[y][x] = label;

    fill(x - 1, y, label);
    fill(x + 1, y, label);
    fill(x, y - 1, label);
    fill(x, y + 1, label);
}
```

이 함수는 **하나의 connected component를 재귀적으로 전부 label로 바꾸는 함수**다.

즉:

> `(x, y)`에서 시작해서 연결된 모든 `1`을 `label`로 바꿔라

라는 의미다.

---

## 8. `fill()`의 종료 조건(Terminate Condition)

```c
if (canvas[y][x] != 1)
    return;
```

이 뜻은:

- 현재 칸이 `1`이 아니면
- 더 이상 진행하지 말고 함수 종료

이다.

### 8-1. 왜 `!= 1`이면 종료하나?

우리는 현재 "아직 라벨링되지 않은 물체"만 처리하고 싶다.

현재 값이 `1`이 아니라면 다음 둘 중 하나다.

- `0` : 배경
- `2, 3, 4, ...` : 이미 처리된 칸

둘 다 더 이상 fill을 진행하면 안 된다.

그래서 `return`한다.

### 8-2. 이 종료 조건이 없으면 어떻게 되나?

종료 조건이 없으면:

- 배열 밖으로 나가거나
- 이미 처리한 칸을 계속 다시 방문하거나
- 무한 재귀에 빠질 수 있다.

즉 재귀 함수에서 **종료 조건은 필수**다.

---

## 9. `return`의 의미

`fill()` 안에서의 `return`은:

```c
if (canvas[y][x] != 1)
    return;
```

이 함수 호출을 **즉시 끝내고 원래 호출한 곳으로 돌아가라**는 뜻이다.

즉,

- 더 처리할 필요 없는 칸을 만났으니
- 이 경로는 여기서 중단
- 다른 방향 탐색으로 돌아감

을 의미한다.

### 9-1. `return`은 재귀에서 왜 중요한가?

재귀는 함수가 자기 자신을 계속 호출한다.
그런데 언젠가는 멈춰야 한다.

`return`이 바로 그 멈추는 장치다.

> 재귀에서는 `return`이 가지(branch)를 끊는 역할을 한다.

---

## 10. 재귀가 실제로 무슨 뜻인가?

재귀(recursion)는 **함수가 자기 자신을 다시 호출하는 것**이다.

여기서는:

```c
fill(x - 1, y, label);
fill(x + 1, y, label);
fill(x, y - 1, label);
fill(x, y + 1, label);
```

이 4줄이 재귀 호출이다.

즉 현재 칸을 처리한 뒤,
왼쪽/오른쪽/위/아래 이웃 칸에 대해서도 **똑같은 문제를 다시 시킨다**는 뜻이다.

### 10-1. 재귀의 핵심 사고 방식

`fill(x, y, label)`은 이렇게 해석하면 된다.

> "`(x, y)`에서 시작해서 연결된 모든 1을 label로 바꾸는 문제"

그러면 왼쪽 칸도, 오른쪽 칸도, 위 칸도, 아래 칸도 결국 똑같은 문제다.

즉:

- 현재 칸 처리
- 그 다음 네 방향 칸에서도 같은 문제 수행

이게 재귀의 본질이다.

### 10-2. 재귀 호출은 변수 `x`, `y`를 바꾸는 게 아니다

예를 들어:

```c
fill(x - 1, y, label);
fill(x + 1, y, label);
```

이걸 보고 "먼저 `x-1` 했다가, 그다음 `x+1` 하면 원래 x로 돌아오는 거 아닌가?"라고 헷갈리기 쉽다.

하지만 아니다.

C 함수 호출은 **값 전달(pass by value)** 이다.

즉:

- 원래 `x`, `y`는 그대로 있고
- `x - 1`, `x + 1` 계산 결과를 **복사해서 새 함수에 전달**하는 것이다.

예:

```c
fill(4, 3, 2);
```

안에서

```c
fill(x - 1, y, label);
```

은 실제로:

```c
fill(3, 3, 2);
```

을 호출하는 것이다.

이 호출이 끝나면 원래 함수의 `x=4`, `y=3`은 그대로 유지된다.

---

## 11. Flood Fill과 Connected Component의 관계

너가 이전에 공부한 flood fill은:

> seed 하나에서 시작해서 연결된 영역 전체를 채우는 것

이었다.

Connected Component는 이걸 한 단계 확장한 것이다.

즉:

- 전체 배열을 보다가
- seed가 될 수 있는 `1`을 만나면
- 거기서 flood fill 실행
- 하나의 component 전체를 라벨링

하는 구조다.

즉,

> Connected Component Analysis = Flood Fill을 여러 번 수행하는 것

이다.

---

## 12. `continue`는 언제 쓰는가?

현재 재귀 버전 코드에는 `continue`가 없다.
하지만 나중에 **non-recursive(stack/while문)** 버전으로 바꾸면 `continue`가 등장한다.

예를 들면:

```c
while (!is_stack_empty()) {
    cy = pop();
    cx = pop();

    if (cx < 0 || cx >= COL || cy < 0 || cy >= ROW)
        continue;

    if (canvas[cy][cx] != 1)
        continue;

    canvas[cy][cx] = label;

    ...
}
```

여기서 `continue`는:

> 이 좌표는 처리할 필요가 없으니, 아래 코드는 건너뛰고 while문의 다음 반복으로 가라

는 뜻이다.

### 12-1. `return`과 `continue`의 차이

#### `return`
- 함수 전체를 끝냄

#### `continue`
- 현재 반복 한 번만 건너뛰고
- 다음 반복으로 넘어감

즉:

- 재귀 함수에서는 보통 `return`
- while 반복문에서는 비슷한 역할로 `continue`

를 많이 쓴다.

---

## 13. 꼭 알아야 할 빠진 부분: 범위 체크(boundary check)

현재 코드에는 이 부분이 빠져 있다.

현재 `fill()`은 다음과 같다.

```c
void fill(int x, int y, int label) {
    if (canvas[y][x] != 1)
        return;

    canvas[y][x] = label;

    fill(x - 1, y, label);
    fill(x + 1, y, label);
    fill(x, y - 1, label);
    fill(x, y + 1, label);
}
```

이 코드는 `x`나 `y`가 배열 범위를 벗어났을 때 위험하다.

예를 들어:

- `x = -1`
- `x = COL`
- `y = -1`
- `y = ROW`

같은 값이 들어오면 `canvas[y][x]` 접근 자체가 잘못된다.

그래서 먼저 반드시 범위 체크를 해야 한다.

### 13-1. 안전한 `fill()` 버전

```c
void fill(int x, int y, int label) {
    if (x < 0 || x >= COL || y < 0 || y >= ROW)
        return;

    if (canvas[y][x] != 1)
        return;

    canvas[y][x] = label;

    fill(x - 1, y, label);
    fill(x + 1, y, label);
    fill(x, y - 1, label);
    fill(x, y + 1, label);
}
```

이게 더 올바른 형태다.

---

## 14. 함수 역할을 분리해서 이해해야 한다

이 문제에서 가장 헷갈리는 이유는
**서로 역할이 다른 두 함수가 함께 있기 때문**이다.

### 14-1. `connected_component()`
역할:
- 전체 배열을 스캔
- 새 component 시작점 찾기
- label 관리

즉, **전체 관리자**

### 14-2. `fill()`
역할:
- 특정 시작점(seed)에서 연결된 칸 전부 라벨링

즉, **한 덩어리 처리 담당**

### 14-3. 한 문장으로 정리

> `connected_component()`는 전체를 보고, `fill()`은 한 덩어리를 처리한다.

이걸 구분하지 못하면:

- for문을 `fill()` 안에 넣거나
- `label++`를 `fill()` 안에서 하거나
- 좌표가 섞이거나

하는 문제가 생긴다.

---

## 15. 실제 동작 흐름 예시

초기 배열:

```text
0 0 0 0 0 0 0
0 0 1 1 1 0 0
0 1 0 0 0 1 0
0 1 0 0 0 1 0
0 1 0 0 1 0 0
0 0 1 1 1 0 0
0 0 0 0 0 0 0
```

### 15-1. 첫 번째 `1` 발견

예를 들어 `(x=2, y=1)`에서 처음 `1`을 만났다고 하자.

그러면:

```c
fill(2, 1, 2);
```

실행

이 함수는 `(2,1)`과 연결된 모든 `1`을 전부 `2`로 바꾼다.

### 15-2. fill 종료 후

이제 첫 번째 component는 전부 `2`가 되었다.

그 다음:

```c
label++;
```

해서 `label = 3`

### 15-3. 다음 아직 남아있는 `1`을 찾음

또 다른 덩어리에서 `1`을 찾으면

```c
fill(x, y, 3);
```

실행해서 그 덩어리를 전부 `3`으로 바꾼다.

이 과정을 반복하면:

- 첫 번째 덩어리 = 2
- 두 번째 덩어리 = 3
- 세 번째 덩어리 = 4

처럼 분리된다.

---

## 16. 이 코드에서 꼭 기억해야 할 핵심 문장들

### 16-1. 좌표와 배열
> `(x, y)` 좌표는 배열에서 `[y][x]`

### 16-2. `fill()`의 역할
> 하나의 connected component 전체를 같은 label로 칠한다

### 16-3. `connected_component()`의 역할
> 배열 전체를 보면서 새로운 component 시작점을 찾는다

### 16-4. `return`
> 이 함수 호출을 여기서 끝내고 돌아가라

### 16-5. 재귀
> 현재 문제를 해결한 뒤, 더 작은 같은 문제를 자기 자신에게 다시 시킨다

### 16-6. `label++`
> 새로운 component를 시작할 때만 증가해야 한다

---

## 17. 최종적으로 추천하는 안전한 코드

```c
#include <stdio.h>
#include <stdlib.h>

#define ROW 7
#define COL 7

int canvas[ROW][COL] = {
    0, 0, 0, 0, 0, 0, 0, 
    0, 0, 1, 1, 1, 0, 0, 
    0, 1, 0, 0, 0, 1, 0, 
    0, 1, 0, 0, 0, 1, 0, 
    0, 1, 0, 0, 1, 0, 0, 
    0, 0, 1, 1, 1, 0, 0, 
    0, 0, 0, 0, 0, 0, 0
};

void display_canvas(int canvas[][COL]);
void fill(int x, int y, int label);
void connected_component(void);

int main(void) {
    connected_component();
    display_canvas(canvas);
    return 0;
}

void display_canvas(int canvas[][COL]) {
    for (int y = 0; y < ROW; y++) {
        for (int x = 0; x < COL; x++) {
            printf("%-2d", canvas[y][x]);
        }
        printf("\n");
    }
}

void fill(int x, int y, int label) {
    if (x < 0 || x >= COL || y < 0 || y >= ROW)
        return;

    if (canvas[y][x] != 1)
        return;

    canvas[y][x] = label;

    fill(x - 1, y, label);
    fill(x + 1, y, label);
    fill(x, y - 1, label);
    fill(x, y + 1, label);
}

void connected_component(void) {
    int label = 2;

    for (int y = 0; y < ROW; y++) {
        for (int x = 0; x < COL; x++) {
            if (canvas[y][x] == 1) {
                fill(x, y, label);
                label++;
            }
        }
    }
}
```

---

## 18. 마무리

이 문제는 단순히 C 문법 문제가 아니라:

- 2차원 배열 접근
- 좌표 개념
- 재귀 호출
- 종료 조건
- 함수 역할 분리
- flood fill 아이디어
- connected component 라벨링

이 한꺼번에 들어 있는 문제다.

처음에 헷갈리는 게 정상이다.
중요한 건 한 번에 다 외우려 하지 말고 아래만 먼저 고정하는 것이다.

1. `(x, y)` → `canvas[y][x]`
2. `fill()`은 한 덩어리 처리
3. `connected_component()`는 전체 탐색
4. `return`은 재귀 종료
5. `label++`는 새 덩어리 시작 후에만

이 다섯 개가 잡히면 이 문제는 거의 끝난다.
