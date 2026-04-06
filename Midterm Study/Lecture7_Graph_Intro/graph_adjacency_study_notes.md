# Graph 정리: Adjacency Matrix / Adjacency List / Pointer / malloc

## 1. 전체 흐름

그래프는 **정점(Vertex, Node)** 과 **간선(Edge)** 으로 이루어진다.

예를 들어 정점이 `A, B, C, D` 이고 간선이 `AB, AC, CD` 라면, 그래프는 다음처럼 생각할 수 있다.

```text
B
|
A -- C -- D
```

코드에서는 보통 문자를 배열 인덱스로 쓰기 위해 다음처럼 바꾼다.

- `A -> 0`
- `B -> 1`
- `C -> 2`
- `D -> 3`

코드의 이 함수들이 그 역할을 한다.

```c
int name2int(char c) {
    return c - 'A';
}

char int2name(int i) {
    return i + 'A';
}
```

즉, 그래프의 핵심은 다음이다.

1. 정점과 간선을 입력받는다.
2. 정점 이름을 숫자로 바꾼다.
3. 연결 관계를 저장한다.
4. 저장된 그래프를 출력하거나 탐색한다.

그래프를 저장하는 대표 방법은 다음 두 가지다.

- **Adjacency Matrix (인접 행렬)**
- **Adjacency List (인접 리스트)**

---

## 2. Adjacency Matrix (인접 행렬)

### 2.1 개념

인접 행렬은 그래프를 $V \times V$ 크기의 2차원 배열로 저장하는 방법이다.

`a[i][j]` 의 의미는 다음과 같다.

- `1` : 정점 `i` 와 정점 `j` 가 연결됨
- `0` : 연결되지 않음

예를 들어 정점이 `A, B, C, D` 이고 간선이 `AB, AC, CD` 라면 인접 행렬은 다음처럼 된다.

```text
    A B C D
A   1 1 1 0
B   1 1 0 0
C   1 0 1 1
D   0 0 1 1
```

대각 성분 `a[i][i]` 도 `1` 로 설정했다.  
즉, 자기 자신과의 연결도 `1` 로 표현하고 있다.

---

### 2.2 관련 코드

```c
#define MAX_NODE 100
int GM[MAX_NODE][MAX_NODE];
```

이 배열이 그래프를 인접 행렬로 저장하는 공간이다.
> `MAX_NODE`는 충분히 큰 값으로 결정
    > - Array의 단점이긴 함
    > - 실질적으로 사용되는 크기는 $V \times V$

---

### 2.3 입력 함수 해석

```c
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
    char vertex[3];
    printf("Input number of Node & Edge : ");
    scanf("%d %d", V, E);

    for (int i = 0; i < *V; i++) {
        for (int j = 0; j < *V; j++) {
            a[i][j] = 0;
        }
    }

    for (int i = 0; i < *V; i++) {
        a[i][i] = 1;
    }

    for (int i = 0; i < *E; i++) {
        printf("Input two node consist of edge -> ");
        scanf("%s", vertex);

        int x = name2int(vertex[0]);
        int y = name2int(vertex[1]);

        a[x][y] = 1;
        a[y][x] = 1;
    }
}
```

#### 흐름

### (1) 정점 수와 간선 수 입력
예를 들어 다음처럼 입력하면:

```text
4 3
```

- `V = 4`
- `E = 3`

> `vertex[3]`으로 둔 이유
    > - C 문자열은 마지막에 문자열 끝을 나타내는 `\0`이 꼭 필요함 (NULL 문자)
    > - 즉, 문자를 2개 입력받아도 배열 크기는 최소 3
---

### (2) 배열 전체를 0으로 초기화

```c
a[i][j] = 0;
```

초기 상태는 다음과 같다.

```text
0 0 0 0
0 0 0 0
0 0 0 0
0 0 0 0
```

---

### (3) 대각선을 1로 설정 (Diagonal Terms)

```c
a[i][i] = 1;
```

결과:

```text
1 0 0 0
0 1 0 0
0 0 1 0
0 0 0 1
```

---

### (4) 간선을 하나씩 입력해서 반영

예를 들어 `AB` 를 입력하면:

- `x = name2int('A') = 0`
- `y = name2int('B') = 1`

무방향 그래프이므로 양쪽 모두 `1` 로 설정한다. (**Symmetric Characteristic**)

```c
a[x][y] = 1;
a[y][x] = 1;
```

즉,

- `a[0][1] = 1`
- `a[1][0] = 1`

---

### (5) 전체 예시

입력:

```text
4 3
AB
AC
CD
```

최종 행렬:

```text
1 1 1 0
1 1 0 0
1 0 1 1
0 0 1 1
```

---

### 2.4 출력 함수 해석

```c
void print_adjmatrix(int a[][MAX_NODE], int V) {
    int i, j;

    for (i = 0; i < V; i++)
        printf("%3c", int2name(i));

    printf("\n");

    for (i = 0; i < V; i++) {
        printf("%3c", int2name(i));
        for (j = 0; j < V; j++)
            printf("%3d", a[i][j]);
        printf("\n");
    }
}
```

이 함수는 행과 열에 `A, B, C, ...` 를 붙여서 인접 행렬을 보기 좋게 출력한다.

---

### 2.5 장단점

#### 장점
- `a[i][j]` 로 연결 여부를 바로 확인 가능
- 구현이 직관적임

#### 단점
- 정점 수가 많으면 메모리를 많이 씀
- 실제 간선 수가 적어도 $V \times V$ 공간이 필요

---

## 3. Adjacency List (인접 리스트)

### 3.1 개념

인접 리스트는 각 정점마다 **자기와 연결된 정점들의 목록** 을 저장하는 방법이다.

같은 그래프

```text
B
|
A -- C -- D
```

를 인접 리스트로 표현하면:

```text
A: B, C
B: A
C: A, D
D: C
```

즉, 각 정점마다 연결된 이웃만 저장한다.

---

### 3.2 핵심 구조

구조체:

```c
typedef struct _node {
    int vertex;
    struct _node *next;
} node;
```

이 구조체는 연결 리스트의 노드 하나를 의미한다.

- `vertex` : 연결된 정점 번호
- `next` : 다음 노드를 가리키는 포인터

그리고 이 배열:

```c
node *GL[MAX_NODE];
```

의 의미는 다음과 같다.

- `GL[0]` : `A` 의 연결 리스트 시작 주소
- `GL[1]` : `B` 의 연결 리스트 시작 주소
- `GL[2]` : `C` 의 연결 리스트 시작 주소
- ...

즉, **각 정점마다 연결 리스트의 head를 저장하는 배열** 이다.
> **Array of Pointers** whos size is V
    > - 누구랑 연결되었는가? $\Leftrightarrow$ 각각이 **Pointer**
    > - Simple Linked List 개념 파악하기

---

### 3.3 그림으로 보기

예를 들어 다음 상태:

```text
A: C, B
B: A
C: D, A
D: C
```

메모리적으로는 이렇게 생각할 수 있다.

```text
GL[0] -> [2 | next] -> [1 | NULL]
GL[1] -> [0 | NULL]
GL[2] -> [3 | next] -> [0 | NULL]
GL[3] -> [2 | NULL]
```

여기서 숫자는 정점 번호다.

- `0 = A`
- `1 = B`
- `2 = C`
- `3 = D`

---

### 3.4 입력 함수 해석

```c
void input_adjlist(node *a[], int *V, int *E) {
    char vertex[3];
    node *t;
    printf("Input number of Node & Edge : ");
    scanf("%d %d", V, E);

    for (int i = 0; i < *V; i++)
        a[i] = NULL;

    for (int i = 0; i < *E; i++) {
        printf("Input two node consist of edge -> ");
        scanf("%s", vertex);

        int x = name2int(vertex[0]);
        t = (node *)malloc(sizeof(node));
        t->vertex = name2int(vertex[1]);
        t->next = a[x];
        a[x] = t;

        x = name2int(vertex[1]);
        t = (node *)malloc(sizeof(node));
        t->vertex = name2int(vertex[0]);
        t->next = a[x];
        a[x] = t;
    }
}
```

---

### 3.5 흐름 해석

#### (1) 모든 head를 `NULL` 로 초기화

```c
for (int i = 0; i < *V; i++)
    a[i] = NULL;
```

의미:

```text
GL[0] = NULL
GL[1] = NULL
GL[2] = NULL
GL[3] = NULL
```

즉, 아직 연결된 정점이 아무것도 없음.

---

#### (2) 간선 `AB` 입력

먼저 `A -> B` 방향을 추가한다.

```c
int x = name2int(vertex[0]);   // A -> 0
t = (node *)malloc(sizeof(node));
t->vertex = name2int(vertex[1]);  // B -> 1
t->next = a[x];
a[x] = t;
```

처음에는 `a[0] = NULL` 이므로:

```text
t -> [1 | NULL]
GL[0] -> [1 | NULL]
```
#### malloc
```c
t = (node *)malloc(sizeof(node));
```
- 의미:
    - `node` 구조체 1개 크기만큼 메모리 할당
    - 그 메모리의 시작 주소를 받아옴
    - 그 주소를 `t`에 저장

- `sizeof(node)` : `node` 구조체의 크기(byte)를 구함
- `malloc(sizeof(node))` : 그 크기만큼 메모리 동적으로 할당
    - 반환값은 **"새 메모리의 주소"**
    - 타입은 원래 `void *`
- `(node *)` : `malloc`이 준 주소를 **type casting**


---

#### (3) 무방향 그래프이므로 `B -> A` 도 추가

```c
x = name2int(vertex[1]);   // B -> 1
t = (node *)malloc(sizeof(node));
t->vertex = name2int(vertex[0]);  // A -> 0
t->next = a[x];
a[x] = t;
```

결과:

```text
GL[1] -> [0 | NULL]
```

---

#### (4) 다음 간선 `AC` 입력

`A -> C` 를 추가할 때 기존 `GL[0]` 에 이미 `[1 | NULL]` 이 있다.

```c
t->next = a[0];
a[0] = t;
```

결과:

```text
GL[0] -> [2 | next] -> [1 | NULL]
```

즉, 새 노드를 항상 **맨 앞에 삽입(head insertion)** 하는 방식이다.

---

### 3.6 왜 앞에 삽입하나?

이 방식은 다음 두 줄로 끝난다.

```c
t->next = a[x];
a[x] = t;
```

즉, 시간 복잡도는 $O(1)$ 이다.

만약 뒤에 삽입하려면 리스트 끝까지 이동해야 하므로 느려진다.

---

### 3.7 출력 함수의 문제점

코드:

```c
void print_adjlist(node *a[], int V) {
    int i, j;

    printf("\n");
    for (i = 0; i < V; i++) {
        printf("%3c", int2name(i));
        while (a[i] != NULL) {
            printf("%3c", int2name(a[i]->vertex));
            a[i] = a[i]->next;
        }
        printf("\n");
    }
}
```

이 코드는 출력은 되지만 문제가 있다.

#### 문제점
`a[i]` 자체를 이동시켜버린다.

즉, 출력 후에는 `GL[i]` 가 원래 head를 잃어버리게 된다.

---

### 3.8 올바른 출력 방식

```c
void print_adjlist(node *a[], int V) {
    int i;
    node *temp;

    printf("\n");
    for (i = 0; i < V; i++) {
        printf("%3c", int2name(i));
        temp = a[i];
        while (temp != NULL) {
            printf("%3c", int2name(temp->vertex));
            temp = temp->next;
        }
        printf("\n");
    }
}
```

`temp` 를 따로 만들어서 순회해야 원래 리스트가 보존된다.

---

### 3.9 장단점

#### 장점
- 실제 연결된 정점만 저장하므로 메모리 효율적
- 희소 그래프에서 유리함

#### 단점
- 연결 여부를 바로 확인하기 어렵다
- 포인터와 연결 리스트 개념이 필요해서 처음엔 어렵다

---

## 4. 포인터 개념

인접 리스트가 어려운 이유는 사실 그래프 때문이 아니라 **포인터 + 연결 리스트** 때문이다.

---

### 4.1 포인터란?

포인터는 **주소를 저장하는 변수** 다.

예를 들어:

```c
int a = 10;
int *p = &a;
```

- `a` 는 정수값 `10` 을 저장
- `p` 는 `a` 의 주소를 저장

즉, 포인터는 "어디 있는지"를 기억하는 변수다.

---

### 4.2 구조체 포인터

```c
node *t;
```

의 의미는:

> `node` 구조체를 가리킬 수 있는 포인터 변수 `t`

---

### 4.3 연결 리스트에서 왜 포인터가 필요한가?

연결 리스트는 노드들이 메모리상에서 붙어 있지 않아도 된다.

각 노드는 다음 노드의 주소만 알고 있으면 된다.

즉:

```text
[데이터 | 다음 노드 주소]
```

형태로 이어진다.

그래서 포인터가 필요하다.

---

## 5. malloc

### 5.1 malloc이란?

`malloc` 은 실행 중에 필요한 만큼 메모리를 할당하는 함수다.

```c
malloc(sizeof(node))
```

의 의미는:

> `node` 구조체 하나가 들어갈 메모리 공간을 만들어 달라

---

### 5.2 왜 인접 리스트에서 malloc을 쓰나?

각 정점이 몇 개의 이웃을 가질지 미리 정확히 알 수 없기 때문이다.

예를 들어:

- 어떤 정점은 연결이 1개일 수도 있고
- 어떤 정점은 연결이 20개일 수도 있음

즉, 실행 전에 크기를 고정하기 어렵다.

그래서 **간선을 입력받을 때마다 필요한 노드를 하나씩 동적으로 생성** 해야 한다.

---

### 5.3 코드 해석

```c
t = (node *)malloc(sizeof(node));
```

이 코드는:

1. `node` 하나를 저장할 메모리 공간을 힙(heap)에 생성
2. 그 시작 주소를 반환
3. 그 주소를 `t` 에 저장

즉, `t` 는 새로 생성된 노드를 가리키게 된다.

---

## 6. `->` 연산자

### 6.1 왜 쓰는가?

`t` 가 구조체 자체가 아니라 **구조체를 가리키는 포인터** 이기 때문이다.

예를 들어 구조체 변수 자체라면:

```c
node t;
t.vertex = 1;
```

하지만 구조체 포인터라면:

```c
node *t;
t->vertex = 1;
```

---

### 6.2 의미

```c
t->vertex
```

의 의미:

> `t` 가 가리키는 구조체의 `vertex` 멤버

사실 내부적으로는 다음과 같다.

```c
(*t).vertex
```

즉, `->` 는 포인터가 가리키는 구조체 안으로 들어가는 문법이다.

---

## 7. 인접 리스트 코드에서 malloc, 포인터, `->` 가 어떻게 쓰이는가

다음 코드를 보자.

```c
t = (node *)malloc(sizeof(node));
t->vertex = name2int(vertex[1]);
t->next = a[x];
a[x] = t;
```

이 4줄의 의미는 다음과 같다.

---

### (1) 새 노드 생성

```c
t = (node *)malloc(sizeof(node));
```

메모리 어딘가에 새 노드 하나 생성

```text
t -> [vertex=? | next=?]
```

---

### (2) 연결할 정점 번호 저장

```c
t->vertex = name2int(vertex[1]);
```

예를 들어 `B` 라면:

```text
t -> [vertex=1 | next=?]
```

---

### (3) 기존 리스트와 연결

```c
t->next = a[x];
```

새 노드의 `next` 가 기존 head를 가리키게 함

예:

```text
기존:
GL[0] -> [1 | NULL]

새 노드:
[2 | ?]

연결 후:
[2 | next] -> [1 | NULL]
```

---

### (4) head를 새 노드로 변경

```c
a[x] = t;
```

결과:

```text
GL[0] -> [2 | next] -> [1 | NULL]
```

---

### 7.1 한 문장 요약

이 4줄은 결국 다음 뜻이다.

> 새 노드를 만들어서 기존 리스트 맨 앞에 붙인다.

---

## 8. Matrix vs List 비교

| 항목 | Adjacency Matrix | Adjacency List |
|------|------------------|----------------|
| 저장 방식 | 2차원 배열 | 배열 + 연결 리스트 |
| 연결 확인 | 빠름, $O(1)$ | 느릴 수 있음 |
| 메모리 사용 | 큼 | 효율적 |
| 구현 난이도 | 쉬움 | 포인터 때문에 어려움 |
| 희소 그래프 | 비효율적 | 유리함 |

---

## 9. 꼭 기억해야 할 핵심 정리

### Adjacency Matrix
- 그래프를 $V \times V$ 배열로 저장
- `a[i][j]` 로 연결 여부 확인
- 무방향 그래프면 대칭

---

### Adjacency List
- 각 정점마다 연결된 정점 목록 저장
- `GL[i]` 는 `i` 번 정점의 연결 리스트 head
- 실제 연결된 정점만 저장하므로 메모리 효율적

---

### 포인터
- 주소를 저장하는 변수
- 연결 리스트에서 다음 노드를 가리키기 위해 필요

---

### malloc
- 실행 중 필요한 만큼 메모리 할당
- 인접 리스트 노드를 하나씩 생성할 때 사용

---

### `->`
- 구조체 포인터가 가리키는 멤버에 접근
- `t->vertex` 는 `(*t).vertex` 와 같은 의미

---

### 인접 리스트 삽입 핵심 2줄
```c
t->next = a[x];
a[x] = t;
```

의미:

> 새 노드를 리스트 맨 앞에 삽입

---

## 10. 수정 권장 코드

### 인접 리스트 출력 함수 수정본

```c
void print_adjlist(node *a[], int V) {
    int i;
    node *temp;

    printf("\n");
    for (i = 0; i < V; i++) {
        printf("%3c", int2name(i));
        temp = a[i];
        while (temp != NULL) {
            printf("%3c", int2name(temp->vertex));
            temp = temp->next;
        }
        printf("\n");
    }
}
```

---

## 11. 공부할 때 추천 관점

인접 리스트를 볼 때는 “그래프”라고 생각해서 더 헷갈릴 수 있다.  
처음에는 이렇게 생각하는 게 좋다.

> `GL[i]` 는 그냥 연결 리스트 head다.

즉,

- 그래프는 나중 문제
- 먼저는 연결 리스트 구조를 읽는 연습

이렇게 접근하면 훨씬 이해가 잘 된다.

---

## 12. 마지막 요약

이번 내용의 가장 중요한 핵심은 다음이다.

1. 그래프는 연결 관계를 저장하는 자료구조다.
2. 인접 행렬은 배열 기반이라 직관적이다.
3. 인접 리스트는 연결 리스트 기반이라 메모리 효율적이다.
4. 인접 리스트가 어려운 이유는 포인터, malloc, `->` 때문이다.
5. 다음 두 줄이 인접 리스트의 핵심이다.

```c
t->next = a[x];
a[x] = t;
```

즉,  
**새 노드를 만들어서 기존 리스트 앞에 붙이는 것** 이 인접 리스트 삽입의 핵심이다.
