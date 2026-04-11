# Recursive $\rightarrow$ Non-Recursive
- 핵심 : **Stack**을 직접 구현한다

```c
#define MAX 20
int stack[MAX];
int top;        // index for the top of the stack
```

## `nr_fill()` 함수
- 재귀 호출이 하던 일을 직접 Stack으로 **흉내**내기!
- 재귀 버전의 `recur_fill(int x, int y)`
    - `recur_fill(x-1, y)`
    - `recur_fill(x+1, y)`
    - `recur_fill(x, y-1)`
    - `recur_fill(x, y+1)`
    - 즉, (x,y) 처리 $\rightarrow$ 왼쪽 호출 $\rightarrow$ 오른쪽 호출 $\rightarrow$ 위쪽 호출 $\rightarrow$ 아래쪽 호출
- 이거를 어떻게 비재귀로 구현할 수 있을까??

### 함수 호출 대신 "다음에 할 일"을 Stack에 저장
#### 1. 함수 시작
- 재귀 : `recur_fill(4, 3);`
- 비재귀 : `push(4);` $\rightarrow$ `push(3);`
#### 2. Terminate Condition
- 재귀 : `if(종료 조건) return;`
- 비재귀 : `if(종료 조건) continue;`
#### 3. 재귀 호출
| 재귀 | 비재귀|
| --- | --- |
| recur_fill(x-1, y); | push(x-1); push(y); |
| recur_fill(x+1, y); | push(x+1); push(y); |
| recur_fill(x, y-1); | push(x); push(y-1); |
| recur_fill(x, y+1); | push(x); push(y+1); |

- 재귀함수 `rucur_fill`의 경우 : 함수 호출 $\rightarrow$ 다음 작업 만듦
- 비재귀함수 `nr_fill`의 경우 : Stack에 다음 작업을 저장

```c
void nr_fill(int x, int y) {
    init_stack();

    /* Seed 등록 : seed 좌표 stack에 저장 */
    push(x); push(y);       // 함수 인자 Point p : seed 좌표

    while (!stack_empty()) {
        /* 중점 구하기 */
        int cy = pop();
        int cx = pop();

        /* Boundary Check */
        if (cx < 0 || cx >= 7 || cy < 0 || cy >= 7)
            continue;

        /* Terminate Condition :*/
        if (canvas[cy][cx] == 1 || canvas[cy][cx] == 3)
            continue;

        /* 현재 지점 Fill */
        canvas[cy][cx] = 3;

        /* 재귀 순서 : LEFT -> RIGHT -> UP -> DOWN */
        // LIFO -> 따라서 반대로 push
        push(cx);     push(cy + 1);   // down
        push(cx);     push(cy - 1);   // up
        push(cx + 1); push(cy);       // right
        push(cx - 1); push(cy);       // left
    }
}
```

> 왜 `canvas[cy][cx]`일까?
    > - canvas[row][col] = canvas[y][x]
    > - 수학 : `(x,y)`
    > - C 배열 : `array[row][col] = array[y][x]`