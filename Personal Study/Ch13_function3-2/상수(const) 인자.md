## 함수의 인자로 상수(const) 경우
```c
#include <stdio.h>

int read_val(const int val);

int main(void) {
    int a;
    scanf("%d", &a);
    read_val(a);

    return 0;
}

int read_val(const int val) {
    val = 5;
    return 0;
}
```
---
### `const`의 의미
- `const`란 **값을 변경할 수 없다**는 의미
- 예
  ```c
  const int a = 10;
  ```
  - 이 경우
  ```c
  a = 20;
  ```
  은 불가능함 $\rightarrow$ 컴파일 에러

- 컴파일러에게 규칙임
  - `const`를 변수 type 앞에 붙이게 되면 컴파일러에게 **"이 변수에 쓰기(write)를 허용하지 마라"**라고 지시하는 것!
- 실제 메모리에서는?

---
### 언제 `const`를 사용할까?
- 단순히 "값을 못 바꾸게 한다" 이상의 의미가 있음

**1. 함수에서 "읽기 전용 데이터"를 보장할 때**
```c
void print_array(const int *arr, int n) {
    for(int i = 0; i < n; i++)
        printf("%d ", arr[i]);
}
```
- 여기서 const의 의미 : 이 함수는 arr 데이터를 절대 수정하지 않는다!
- 따라서 `arr[0] = 10;`을 하게되면 컴파일 에러
- 즉, 이 함수가 내 데이터를 망가뜨리지 않는다는 보장

**2. 큰 데이터를 복사하지 않으면서 보호할 때**
```c
typedef struct {
    int x;
    int y;
} Point;
```
- 이런 것들은 나중에...


### 컴파일러 최적화
- `const`는 컴파일러에게 힌트를 줌 : 이 값은 절대 안 바뀜
  - 레지스터에 저장
  - 메모리 접근 감소
  - 코드 최적화