## 포인터

### Interpret the following statement
- if you can do that, that's all!
- Pointer is a **local variable** (that stores the memory address of another variable)

```c
int p;      // 실제 value
int *p;     // 주소만 들어갈 수 있음
int **p;    // 포인터의 주소만 들어갈 수 있음
```
- 세 개 모두 local variable -> **메모리에서 방 하나** 차지
- 방에 들어가 있는 애들만 다른거임!

- `&` : address operator

### Simple Practice
```c
int j = 9;
int *p = &j;
```
- j, p 모두 메모리에서 아무 곳에서 방 한 칸 차지
    - j는 value
    - p는 주소 

        $\downarrow$
```c
int j = 9;
int *p;

p = &j;
```
---
### Value indicated by the pointer
- dereference operator : `*`
- we can refer the value indicated by the pointer
- always try to draw the procedure related to the pointer

- 예제 맞는지 ai한테 확인하기
```c
#include <stdio.h>

void main() {
    int j = 9;
    int *p = &j;    

    printf("j = %d\n", j);
    printf("p = %d\n", p);
    printf("*p = %d\n", *p);
}
```

### Simple practice
- Assign a specific value to the variable indicated by the pointer

```c
#include <stdio.h>

void main() {
    int j = 9;
    int *p;

    p = &j;
    printf("j = %d\n", j);

    *p = 39;
    printf("j = %d\n", j);
}
```
- copy는 덮어쓰기 때문에 이전 값 지워짐

---
### Transform notations - cont'd
- do not use a specific value for the address
    - CPU reserves some spaces for the system management

- Initialization of pointers is recommended
    - Random assignment yields the address of the system memory sometimes
    - 시스템 메모리 건들면 안됨 (visual studio에서 막긴함)

- 절대 주소가 아닌 상대 주소 사용!!
- a[1]만 어딨는지 알면됨!!
    - a[2]는 a[1]의 주소 + 1
    - `+1`은 size of (type)이 담겨있음!!

- 타입(?)
    - double, int의 방 크기는 다름
    - 메모리 주소가 달라질 수 있음
- 나는 상대 주소만 신경 쓰면됨!

---
### Pointer Operations - Addition and Subtraction
- adaptive access is available even though memory structure is linear
    - ex) int *p and the value of p is 1,000 -> how about p+1?

```c
#include <stdio.h>

void main() {
    char *pc;
    int *pi;
    float *pf;

    pc = (char *)1000;
    pi = (int *)1000;
    pf = (float *)1000;

    printf("pc = %d\n", pc);
    printf("pi = %d\n", pi);
    printf("pf = %d\n", pf);
}
```
- `1 * size(int)` is hidden
#### why do we use (char*) 등?
- 왜 사용할까?? -> 작성하기!

---

### Combination with the incremental operator
- discriminate following two operations : p++ and (*p)++

- think about the precedence of operators

```c
#include <stdio.h>

void main() {
    int j = 9;
    int *p = &j;

    printf("j = %d, p = %d\n", j, p);
    (*p)++;
    printf("j = %d, p = %d\n", j, p);

    printf("j = %d, p = %d\n", j, p);
    *p++;
    printf("j = %d, p = %d\n", j, p);
}
```
```
j = 9, p = -758121548
j = 10, p = -758121548
j = 10, p = -758121548
j = 10, p = -758121544
```

---
### Simple Practice
```c
#include <stdio.h>

void main() {
    int a = 9;
    int *pt1, *pt2;

    pt1 = &a;
    pt2 = &a + 1;
    *pt2 = 39;

    printf("%d\n", *(pt1+1));
    printf("%d\n", *(pt1)+1);
}
```