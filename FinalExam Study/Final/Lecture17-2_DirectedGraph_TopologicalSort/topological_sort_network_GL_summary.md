# Topological Sorting에서 `network[k].next = GL[k]`가 중요한 이유

## 1. 핵심 결론

```c
// 기존 인접 리스트 GL을 TopoSort용 배열 network에 연결
for (int k = 0; k < V; k++) {
    network[k].next = GL[k];
}
```

이 코드는 **Topological Sort가 사용할 `network[]` 배열에 기존 그래프 연결 정보를 붙여주는 코드**이다.

한 줄로 정리하면:

```text
GL[k]            = k번 정점에서 나가는 간선 목록
network[k].count = k번 정점의 indegree, 즉 선행 작업 수
network[k].next  = k번 정점에서 나가는 간선 목록
```

따라서 `network[k].next = GL[k];`를 해줘야 `network[]`가 다음 두 정보를 모두 갖게 된다.

```text
1. indegree 정보
2. adjacency list 연결 정보
```

Topological Sorting에서는 이 두 정보가 모두 필요하다.

---

## 2. 왜 `GL`만으로 부족한가?

기존 인접 리스트 `GL`은 보통 이렇게 생겼다.

```c
typedef struct _node {
    int vertex;
    struct _node *next;
} node;

node *GL[MAX_NODE];
```

여기서 `GL[k]`의 의미는 다음과 같다.

```text
GL[k] = k번 정점에서 나가는 간선들의 연결 리스트
```

예를 들어 그래프가 다음과 같다고 하자.

```text
A -> B
A -> C
B -> D
```

그러면 인접 리스트는 대략 다음과 같다.

```text
GL[A] : B -> C -> NULL
GL[B] : D -> NULL
GL[C] : NULL
GL[D] : NULL
```

즉, `GL`은 **각 정점에서 어디로 갈 수 있는지**는 알려준다.

하지만 Topological Sorting에서는 이것만으로 부족하다.

Topological Sorting에서는 각 정점의 **indegree**도 필요하다.

```text
indegree = 들어오는 간선 개수
         = 선행 작업의 수
         = 아직 처리되지 않은 이전 작업의 수
```

그래서 강의자료 형식에서는 `head network[]`를 따로 사용한다.

```c
typedef struct _head {
    int count;
    struct _node *next;
} head;

head network[MAX_NODE];
```

여기서 `network[k]`는 다음 두 정보를 함께 갖는다.

```text
network[k].count : k번 정점의 indegree
network[k].next  : k번 정점에서 나가는 간선 목록
```

---

## 3. `network[k].next = GL[k]`의 정확한 의미

```c
network[k].next = GL[k];
```

이 코드는 연결 리스트를 새로 복사하는 코드가 아니다.

그냥 **포인터를 연결하는 코드**이다.

예를 들어 다음과 같은 인접 리스트가 있다고 하자.

```text
GL[A] ---------> B -> C -> NULL
```

여기에 다음 코드를 실행하면:

```c
network[A].next = GL[A];
```

구조는 이렇게 된다.

```text
GL[A] ----------> B -> C -> NULL
                  ^
network[A].next --|
```

즉, `GL[A]`와 `network[A].next`가 같은 연결 리스트를 가리킨다.

따라서 이후 Topological Sort 함수 안에서는 `GL`을 직접 사용하지 않고도, `network[j].next`를 통해 `j`번 정점에서 나가는 간선들을 확인할 수 있다.

---

## 4. Topological Sorting에서 이 연결 정보가 쓰이는 부분

Topological Sort의 핵심 코드는 보통 다음과 같다.

```c
j = pop();
printf("%c ", int2name(j));

for (ptr = net[j].next; ptr != NULL; ptr = ptr->next) {
    k = ptr->vertex;
    net[k].count--;

    if (net[k].count == 0)
        push(k);
}
```

여기서 `j = pop();`은 다음 뜻이다.

```text
j번 작업을 처리했다.
```

그러면 `j`에서 나가는 간선들을 제거한 것과 같다.

예를 들어 다음 관계가 있다고 하자.

```text
C -> D
C -> E
C -> F
C -> G
```

`C`를 처리하면 `D, E, F, G` 입장에서는 선행 작업 하나가 끝난 것이다.

따라서 다음처럼 indegree를 줄인다.

```text
D.count--
E.count--
F.count--
G.count--
```

그런데 이 작업을 하려면 Topological Sort 함수가 반드시 다음 정보를 알아야 한다.

```text
C에서 나가는 간선이 D, E, F, G로 향한다.
```

이 정보를 주는 것이 바로:

```c
network[C].next
```

이고, 이 값은 main에서 다음 코드로 연결해준 것이다.

```c
network[k].next = GL[k];
```

따라서 이 코드가 없으면 `net[j].next`가 제대로 설정되지 않아서, `j`와 연결된 다음 노드들의 indegree를 줄일 수 없다.

---

## 5. 강의자료 예제 형식으로 보기

강의자료의 Topological Sorting 예제는 집 짓기 작업 순서이다.

작업 관계를 간선으로 쓰면 다음과 같다.

```text
A -> B
B -> C

C -> D
C -> E
C -> F
C -> G

F -> H
F -> I
F -> J

E -> K
H -> K
I -> K
J -> K

K -> L
```

이때 인접 리스트 `GL`은 대략 다음과 같은 의미를 가진다.

```text
GL[A] : B
GL[B] : C
GL[C] : D -> E -> F -> G
GL[D] : NULL
GL[E] : K
GL[F] : H -> I -> J
GL[G] : NULL
GL[H] : K
GL[I] : K
GL[J] : K
GL[K] : L
GL[L] : NULL
```

그리고 indegree는 다음과 같다.

```text
A : 0
B : 1
C : 1
D : 1
E : 1
F : 1
G : 1
H : 1
I : 1
J : 1
K : 4
L : 1
```

Topological Sort에서는 이 두 정보를 합쳐서 `network[]`에 저장한다.

```text
network[A].count = 0
network[A].next  = GL[A] = B

network[B].count = 1
network[B].next  = GL[B] = C

network[C].count = 1
network[C].next  = GL[C] = D -> E -> F -> G

...
```

즉, `network[]`는 다음처럼 생각하면 된다.

```text
network[i] = i번 정점의 indegree + i번 정점에서 나가는 간선 목록
```

---

## 6. 작은 예제로 직접 보기

다음 그래프를 생각하자.

```text
A -> B
A -> C
B -> D
C -> D
```

### 6.1 인접 리스트 GL

```text
GL[A] : B -> C
GL[B] : D
GL[C] : D
GL[D] : NULL
```

### 6.2 indegree

```text
A : 0
B : 1
C : 1
D : 2
```

### 6.3 network 연결

main에서 다음 코드를 실행한다.

```c
for (int k = 0; k < V; k++) {
    network[k].next = GL[k];
}
```

그러면:

```text
network[A].next = GL[A] = B -> C
network[B].next = GL[B] = D
network[C].next = GL[C] = D
network[D].next = GL[D] = NULL
```

그리고 `set_count_indegree(network, V)`를 통해 count가 채워지면:

```text
network[A].count = 0
network[B].count = 1
network[C].count = 1
network[D].count = 2
```

---

## 7. 작은 예제에서 Topological Sort 진행

초기 indegree:

```text
A:0, B:1, C:1, D:2
```

indegree가 0인 A를 stack에 넣는다.

```text
stack: A
```

### Step 1. A 처리

```text
출력: A
```

`network[A].next`를 따라가면:

```text
B -> C
```

따라서:

```text
B.count: 1 -> 0
C.count: 1 -> 0
```

B와 C는 이제 indegree가 0이므로 stack에 들어간다.

---

### Step 2. B 또는 C 처리

B와 C는 둘 다 가능하다.

만약 B를 먼저 처리하면:

```text
출력: A B
```

`network[B].next`는:

```text
D
```

따라서:

```text
D.count: 2 -> 1
```

D는 아직 indegree가 0이 아니므로 처리 불가능하다.

---

### Step 3. C 처리

```text
출력: A B C
```

`network[C].next`는:

```text
D
```

따라서:

```text
D.count: 1 -> 0
```

이제 D가 처리 가능하다.

---

### Step 4. D 처리

```text
출력: A B C D
```

`network[D].next`는 NULL이므로 더 줄일 indegree가 없다.

최종 결과:

```text
A -> B -> C -> D
```

단, B와 C의 순서는 바뀔 수 있다.

```text
A -> C -> B -> D
```

이것도 올바른 Topological Order이다.

---

## 8. 이 코드가 없으면 생기는 문제

만약 main에서 다음 코드를 안 쓴다면:

```c
for (int k = 0; k < V; k++) {
    network[k].next = GL[k];
}
```

`network[k].next`는 다음 중 하나가 된다.

```text
1. NULL
2. 초기화되지 않은 쓰레기 포인터
```

그러면 Topological Sort 내부의 이 반복문이 제대로 동작하지 않는다.

```c
for (ptr = net[j].next; ptr != NULL; ptr = ptr->next) {
    k = ptr->vertex;
    net[k].count--;

    if (net[k].count == 0)
        push(k);
}
```

문제가 되는 이유:

```text
j를 처리해도 j 다음 노드들의 indegree를 줄이지 못함
```

예를 들어 `A -> B`가 있을 때 A를 처리하면 B의 indegree가 1에서 0으로 줄어야 한다.

그런데 `network[A].next`가 비어 있으면 B를 찾을 수 없다.

결과적으로:

```text
B.count가 계속 1로 남음
B가 stack에 들어가지 않음
정렬이 중간에 멈추거나 잘못됨
```

---

## 9. 손풀이와 코드 연결

손으로 풀 때는 보통 이렇게 한다.

```text
1. indegree가 0인 노드를 선택한다.
2. 그 노드를 결과에 쓴다.
3. 그 노드에서 나가는 간선을 지운다.
4. 연결된 노드들의 indegree를 1씩 줄인다.
```

코드에서는 이 과정이 이렇게 대응된다.

| 손풀이 | 코드 |
|---|---|
| indegree가 0인 노드 찾기 | `if (!net[i].count) push(i);` |
| 노드 선택 | `j = pop();` |
| 결과에 쓰기 | `printf("%c ", int2name(j));` |
| 나가는 간선 확인 | `for (ptr = net[j].next; ptr; ptr = ptr->next)` |
| 연결된 노드 찾기 | `k = ptr->vertex;` |
| indegree 감소 | `net[k].count--;` |
| 새로 indegree 0이면 후보 등록 | `if (!net[k].count) push(k);` |

여기서 `network[k].next = GL[k];`는 특히 이 부분을 가능하게 한다.

```c
for (ptr = net[j].next; ptr; ptr = ptr->next)
```

즉, **처리한 노드에서 나가는 간선을 따라가서 다음 노드들의 indegree를 줄이는 과정**을 가능하게 한다.

---


---

## 10. `set_count_indegree()` 함수 계산 방식

Topological Sorting을 시작하기 전에 반드시 각 정점의 indegree를 계산해야 한다.

네 코드에서는 이 함수가 그 역할을 한다.

```c
void set_count_indegree(head net[], int V) {    // 각 정점들의 indegree 계산 -> network[i].count에 저장
    int count;
    node *t;

    for (int i = 0; i < V; i++) {              // i 정점 indegree 계산
        count = 0;

        for (int j = 0; j < V; j++) {          // 모든 정점 j의 adjacency list 검사
            for (t = net[j].next; t; t = t->next) {
                if (t->vertex == i)            // j의 리스트 안에 i 정점이 존재
                    count++;                   // j -> i 간선 존재 => i의 indegree 증가
            }
        }

        net[i].count = count;                  // 최종 indegree 저장
    }
}
```

핵심 의미는 다음과 같다.

```text
net[i].count = i번 정점으로 들어오는 간선 개수
             = i번 작업의 선행 작업 수
```

즉, `set_count_indegree()`는 각 정점 `i`에 대해 다음 질문을 한다.

```text
다른 정점들의 연결 리스트 안에 i가 몇 번 등장하는가?
```

왜냐하면 어떤 정점 `j`의 연결 리스트 안에 `i`가 있다는 것은:

```text
j -> i 간선이 있다
```

라는 뜻이고, 이것은 `i` 입장에서는 들어오는 간선 하나가 있다는 뜻이기 때문이다.

---

## 11. `set_count_indegree()` 손계산 예시

다음 그래프를 보자.

```text
A -> B
A -> C
B -> D
C -> D
```

인접 리스트는 다음과 같다.

```text
net[A].next : B -> C
net[B].next : D
net[C].next : D
net[D].next : NULL
```

이제 `set_count_indegree(net, V)`가 어떻게 계산하는지 보자.

### 11.1 A의 indegree 계산

A가 다른 리스트에 등장하는지 찾는다.

```text
net[A].next : B -> C      A 없음
net[B].next : D           A 없음
net[C].next : D           A 없음
net[D].next : NULL        A 없음
```

따라서:

```text
A.count = 0
```

---

### 11.2 B의 indegree 계산

B가 다른 리스트에 등장하는지 찾는다.

```text
net[A].next : B -> C      B 있음 => count++
net[B].next : D           B 없음
net[C].next : D           B 없음
net[D].next : NULL        B 없음
```

따라서:

```text
B.count = 1
```

의미:

```text
A -> B 간선 하나가 있으므로 B의 indegree는 1
```

---

### 11.3 C의 indegree 계산

C가 다른 리스트에 등장하는지 찾는다.

```text
net[A].next : B -> C      C 있음 => count++
net[B].next : D           C 없음
net[C].next : D           C 없음
net[D].next : NULL        C 없음
```

따라서:

```text
C.count = 1
```

의미:

```text
A -> C 간선 하나가 있으므로 C의 indegree는 1
```

---

### 11.4 D의 indegree 계산

D가 다른 리스트에 등장하는지 찾는다.

```text
net[A].next : B -> C      D 없음
net[B].next : D           D 있음 => count++
net[C].next : D           D 있음 => count++
net[D].next : NULL        D 없음
```

따라서:

```text
D.count = 2
```

의미:

```text
B -> D
C -> D
```

두 간선이 D로 들어오므로 D의 indegree는 2이다.

최종 indegree는 다음과 같다.

```text
A : 0
B : 1
C : 1
D : 2
```

---

## 12. 강의자료 예제로 `set_count_indegree()` 이해하기

강의자료의 집 짓기 예제는 다음 간선 관계를 가진다.

```text
A -> B
B -> C

C -> D
C -> E
C -> F
C -> G

F -> H
F -> I
F -> J

E -> K
H -> K
I -> K
J -> K

K -> L
```

이때 `set_count_indegree()`는 각 정점에 대해 모든 리스트를 훑으면서 그 정점이 몇 번 등장하는지 센다.

예를 들어 `K`의 indegree를 계산할 때는 모든 리스트에서 `K`를 찾는다.

```text
net[E].next : K      => count++
net[H].next : K      => count++
net[I].next : K      => count++
net[J].next : K      => count++
```

따라서:

```text
K.count = 4
```

의미:

```text
K는 E, H, I, J가 모두 끝나야 시작 가능하다.
```

전체 indegree는 다음과 같다.

```text
A : 0
B : 1
C : 1
D : 1
E : 1
F : 1
G : 1
H : 1
I : 1
J : 1
K : 4
L : 1
```

---

## 13. `toposort()` 함수 전체 흐름

네 코드의 `toposort()`는 다음 순서로 동작한다.

```c
void toposort(head net[], int V) {
    node *ptr;

    init_stack();
    set_count_indegree(net, V);

    for (int i = 0; i < V; i++) {
        if (!net[i].count)           // indegree == 0인 starting node
            push(i);
    }

    for (int i = 0; i < V; i++) {
        if (stack_empty()) {
            printf("\nGraph has a cycle. Topological sorting is impossible.\n");
            return;
        }
        else {
            int v = pop();           // 현재 처리 가능한 노드, 즉 indegree 0인 노드
            printf("%c ", int2name(v));

            for (ptr = net[v].next; ptr; ptr = ptr->next) {
                int k = ptr->vertex; // v의 후속 노드
                net[k].count--;      // v -> k 간선을 제거한 효과

                if (!net[k].count)
                    push(k);
            }
        }
    }
}
```

핵심은 다음 세 단계이다.

```text
1. set_count_indegree()로 모든 정점의 indegree를 계산한다.
2. indegree가 0인 정점을 stack에 넣는다.
3. 하나씩 pop하면서, 그 정점에서 나가는 간선을 제거한 것처럼 후속 노드의 indegree를 줄인다.
```

---

## 14. `toposort()`에서 `net[v].next`가 중요한 이유

이 부분을 보자.

```c
for (ptr = net[v].next; ptr; ptr = ptr->next) {
    int k = ptr->vertex;
    net[k].count--;

    if (!net[k].count)
        push(k);
}
```

`v`를 pop했다는 것은:

```text
v 작업을 처리했다.
```

라는 뜻이다.

그러면 `v`에서 나가는 간선들은 제거된 것과 같다.

예를 들어:

```text
C -> D
C -> E
C -> F
C -> G
```

에서 `C`를 처리하면 다음 변화가 일어나야 한다.

```text
D.count--
E.count--
F.count--
G.count--
```

이때 `D, E, F, G`를 어떻게 찾는가?

```text
net[C].next
```

를 따라가서 찾는다.

따라서 main에서 미리 다음 연결이 되어 있어야 한다.

```c
network[k].next = GL[k];
```

즉:

```text
GL[k]에 있던 k의 후속 노드 목록을
network[k].next에서도 볼 수 있게 연결한다.
```

---

## 15. `set_count_indegree()`와 `toposort()`의 관계

둘은 역할이 다르다.

| 함수 | 역할 |
|---|---|
| `set_count_indegree(net, V)` | 각 정점의 초기 indegree를 계산해서 `net[i].count`에 저장 |
| `toposort(net, V)` | indegree가 0인 정점을 처리하고, 후속 노드들의 indegree를 줄이며 순서 출력 |

조금 더 코드 흐름에 맞춰 보면:

```text
set_count_indegree()
= 시작 전에 각 노드가 몇 개의 선행 작업을 갖는지 계산

if (!net[i].count) push(i)
= 선행 작업이 없는 노드들을 시작 후보로 등록

v = pop()
= 현재 할 수 있는 작업 하나를 처리

for (ptr = net[v].next; ptr; ptr = ptr->next)
= v가 끝났으므로 v를 선행 작업으로 갖던 후속 작업들을 찾음

net[k].count--
= 후속 작업 k의 남은 선행 작업 수를 1개 줄임

if (!net[k].count) push(k)
= 이제 모든 선행 작업이 끝난 k를 처리 후보로 등록
```

---

## 16. 전체 흐름을 강의자료 예제로 보기

강의자료 예제에서 초기 indegree는 다음과 같다.

```text
A:0, B:1, C:1, D:1, E:1, F:1, G:1,
H:1, I:1, J:1, K:4, L:1
```

초기에 stack에 들어가는 노드:

```text
A
```

이후 진행은 다음과 같다.

```text
A 처리 -> B.count: 1 -> 0
B 처리 -> C.count: 1 -> 0
C 처리 -> D.count: 1 -> 0, E.count: 1 -> 0, F.count: 1 -> 0, G.count: 1 -> 0
D 처리 -> 변화 없음
E 처리 -> K.count: 4 -> 3
F 처리 -> H.count: 1 -> 0, I.count: 1 -> 0, J.count: 1 -> 0
H 처리 -> K.count: 3 -> 2
I 처리 -> K.count: 2 -> 1
J 처리 -> K.count: 1 -> 0
K 처리 -> L.count: 1 -> 0
L 처리 -> 변화 없음
G 처리 -> 변화 없음
```

가능한 출력 예시는 다음과 같다.

```text
A B C D E F H I J K L G
```

단, Topological Sorting은 답이 하나로 고정되지 않는다.

예를 들어 `C` 처리 후 `D, E, F, G`가 모두 indegree 0이 되므로, 이들의 처리 순서는 stack 구현 방식이나 입력 순서에 따라 달라질 수 있다.

중요한 것은 모든 간선 `u -> v`에 대해 항상 `u`가 `v`보다 먼저 출력되어야 한다는 점이다.

---

## 17. cycle 판정 부분

`toposort()` 안의 이 부분은 cycle을 검사하는 역할을 한다.

```c
if (stack_empty()) {
    printf("\nGraph has a cycle. Topological sorting is impossible.\n");
    return;
}
```

아직 출력해야 할 노드가 남아 있는데 stack이 비어 있다는 것은:

```text
indegree가 0인 노드가 없다.
```

라는 뜻이다.

이 상황은 보통 cycle이 있다는 뜻이다.

예를 들어:

```text
A -> B
B -> C
C -> A
```

이면 초기 indegree는 다음과 같다.

```text
A : 1
B : 1
C : 1
```

indegree가 0인 노드가 하나도 없다.

따라서 시작할 수 있는 작업이 없고, topological sorting은 불가능하다.

---

## 18. 시험 손풀이에서 코드와 연결하는 방법

시험에서 코드 설명 문제가 나오면 다음처럼 연결하면 된다.

```text
set_count_indegree()
- 모든 정점 i에 대해
- 모든 정점 j의 adjacency list를 검사한다.
- 리스트 안에 i가 있으면 j -> i 간선이 있다는 뜻이다.
- 따라서 i의 indegree를 1 증가시킨다.
- 최종 count를 net[i].count에 저장한다.

network[k].next = GL[k]
- 기존 GL의 연결 리스트를 network에서도 사용하게 한다.
- Topological Sort에서 후속 노드를 찾기 위해 필요하다.

toposort()
- indegree 0인 노드를 stack에 넣는다.
- pop해서 출력한다.
- 그 노드에서 나가는 간선을 제거한 효과로 후속 노드들의 count를 감소시킨다.
- 새로 count가 0이 되면 stack에 넣는다.
```

손으로 풀 때는 다음만 기억하면 된다.

```text
count = indegree = 남은 선행 작업 수
next  = 후속 작업 목록

노드 하나 처리
=> next를 따라가며 후속 작업들의 count를 1씩 감소
=> count가 0이 되면 다음 처리 후보
```


---

## 19. 최종 요약

```c
for (int k = 0; k < V; k++) {
    network[k].next = GL[k];
}
```

이 코드는 Topological Sorting에서 매우 중요하다.

역할은 다음과 같다.

```text
기존 인접 리스트 GL의 연결 정보를
Topological Sort용 network 배열에 연결한다.
```

그리고 `set_count_indegree()`는 이 연결 정보를 이용해 각 정점의 indegree를 계산한다.

```text
set_count_indegree()
= 모든 리스트를 훑으면서 각 정점으로 들어오는 간선 수를 계산
= 결과를 network[i].count에 저장
```

결과적으로 `network[]`는 다음 구조가 된다.

```text
network[k].count = k번 정점의 indegree, 즉 남은 선행 작업 수
network[k].next  = k번 정점에서 나가는 간선 목록, 즉 후속 작업 목록
```

Topological Sort는 다음 두 작업을 반복한다.

```text
1. count가 0인 노드를 처리한다.
2. next를 따라가며 연결된 노드들의 count를 1씩 줄인다.
```

따라서 세 요소가 모두 연결되어야 한다.

```text
GL[k]
= 원래 그래프의 연결 리스트

network[k].next = GL[k]
= Topological Sort에서도 연결 리스트를 사용할 수 있게 함

network[k].count
= set_count_indegree()가 계산한 indegree
```

한 줄 결론:

```text
GL은 그래프 연결 정보이고,
network는 Topological Sort를 위해 indegree와 연결 정보를 함께 들고 있는 배열이다.
set_count_indegree()는 network[i].count를 채우고,
network[k].next = GL[k]는 후속 노드를 따라갈 수 있게 해준다.
```
