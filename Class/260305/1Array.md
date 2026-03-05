### Quiz1
```c
#include <stdio.h>

void main() {
    int a =9;   // = : assign -> 값을 copy
    int b = 39; // 
    /*
    메모리 표를 그리기
    C는 절대 주소 알 필요 없음 -> 상대적인 주소만 알면됨
    */
    int *pt;    // 포인터

    pt = &a;    // a의 주소 몇 번지야?
    b = *pt;    // dereferencing : pt가 가리키는 주소의 값을 가져와서 b에 저장해줘

    printf("b value = %d\n", b);
}
```

- array와 pointer는 static이냐 dynamic이냐만 차이가 있음
    - array : static
    - pointer : dynamic
- 본질은 같고 표현이 다른 것이다!
- **Necessity of array** : introduce the concept of memory
    - array의 이름 : 시작하는 주소만 가지고 있음
    - array의 크기 : 메모리 크기
    - array의 타입 : 메모리 타입

---

### Quiz2
```c
#include <stdio.h>

void main() {
    int a = 9;   // = : assign -> 값을 copy
    int b = &a;
    int *pt;    // 포인터

    pt = b;

    printf("b value = %f\n", *pt);
}
```

---
### Array Declaration
- using the [] with definition of its size
- Type / Name / Size

```c
int score[10];

const int size = 10;    // const가 중요함
int score[size];
// int score[N]; -> 문법 오류
```
- `const int`가 중요한 이유
- macro?

### Access to the array
- Be careful handling the index of the array
```c
#include <stdio.h>

void main() {
    int score[5];

    score[0] = 95;
    score[1] = 95;
    score[2] = 95;
    score[3] = 95;
    score[4] = 95;
}
```

```c
#include <stdio.h>
#define SIZE 5

void main() {
    int j;
    int score[SIZE];

    for (j = 0; j < SIZE; j++) {
        score[j] = 95;
    }
}
```
---
### Initialization of array
- Basic formation : int score[] = {1, 2, 3, 4, 5};

- it can be useful for the case using a lot of elements
For example, int score[]=[31,45,67,53];
- we use size()

### Array operations
- copy elements of the array
```c
int a[SIZE] = [1,2,3,4,5];
int b[SIZE];

b=a;    // what does it mean?
```
- 등호는 copy인데 왜 array가 copy가 안될까?
    - 메모리 그림 그리기
    ```
    a-> 1 |-----------|
        2 |-----------|
    b-> 3 |-----------|
        4 |-----1------|
        5 |-----2------|
        6 |-----3------|
        7 |-----4------|
        8 |-----5------|
        9 |-----------|
        10|-----------|
    ```
- b가 copy는 못하지만 hallucination이 가능하다!
    - 메모리 상에서 copy 못함

---

```c
int a[SIZE] = [1,2,3,4,5];
int b[SIZE];

for(int i=0; i<SIZE; i++) {
    b[i] = a[i];
}
```
- copy하기 위해서는 요소 별로 copy를 해야 함