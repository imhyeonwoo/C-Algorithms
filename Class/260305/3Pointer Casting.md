### Pointer Casting (just intro)

- void pointer
    - void : 타입이 없다
    - void pointer : 타입이 없는 포인터
    - 엄청 중요
    - 함수를 generalization하는데 매우 중요

- Why? momory management in the embedded systems

### Basic formations
```c
float f;
float *pf = &f;
int *pi;

pi = (int *)pf;
```
- Think about meaning of this statement
    - what is *pi?

---
```c
#include <stdio.h>

void main() {
    char buffer[8];
    int *pi;

    pi = (int *)buffer;
    *pi = 12;
    *(pi+1) = 34;
    printf("%d\n%d\n", *pi, *(pi+1));
}
```
- pointer는 타입이 있을까?
    - 타입 없음
    - 주소임 -> 즉, 정수임 (범위도 메모리 크기만큼 정해져있음)
    - 주소를 갔을 때 거기 있는 값이 float, int 등... -> recursive와 관련??

---
### 참고
```c
int a;
float b;

a = 9;
b = a;
```
- 임베디드 환경에서는 매우 위험
- 틀린거임!

---
## Summary

### Basic concept of array and pointer
- same except for `static` vs `dynamic`
- remember usage of array and pointer
- remember the definition of pointer
> Pointer is a local variable containing the memory address of the variable

- 교수님처럼 메모리 그림 그려서하기
- 마음대로 assign해서 값 바꾸는거 연습하기
- 내가 스스로 Compiler가 되도록 하자!

---
## Next Class
- 함수, momory allocation 다룰 예정