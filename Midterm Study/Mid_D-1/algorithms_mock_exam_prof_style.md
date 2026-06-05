# 알고리즘응용 중간고사 대비 모의문제 모음

이 문서는 지금까지 제공된 자료를 바탕으로, 교수님 스타일에 맞게 만든 **예상 문제 모음**이다.

반영한 출제 경향:
- 최근 수업 코드의 핵심 주제: **BFS, DFS, AP, PFS, Kruskal, Priority Queue**
- 후기에서 반복 언급된 유형: **코드 빈칸 채우기, 방문 순서, 출력 결과, push/pop/get/put 순서, spanning tree, parent/check 변화**
- 2017년 족보에서 보인 스타일: **연결리스트, 스택, postfix, parse tree, recursive ↔ non-recursive, 동적 메모리 할당**

주의:
- 아래 문제들은 **해설 없이 문제만** 수록했다.
- 실제 시험처럼 **빈칸 + 결과 예측 + 이유 설명**이 섞여 있다.
- 일부 문제는 같은 그래프를 재사용하므로, 한 번 풀고 끝내지 말고 **자료구조 상태 변화**까지 적어보는 연습을 권장한다.

---

## 공통 그래프 1

아래 adjacency list를 사용하는 문제들이 있다.

```text
A : D C B
B : E A
C : F A
D : H A
E : G F B
F : H E C
G : I E
H : I F D
I : H G
```

필요하면 정점 번호는 다음과 같이 둔다.

```text
A=0, B=1, C=2, D=3, E=4, F=5, G=6, H=7, I=8
```

---

# Part 1. BFS

## 문제 1. BFS_adjlist 빈칸 채우기

다음 코드의 빈칸을 채우시오.

```c
void BFS_adjlist(node *a[], int V) {
    init_queue();
    for (int i = 0; i < V; i++)
        check[i] = 0;

    for (int i = 0; i < V; i++) {
        if (check[i] == 0) {
            put(i);
            check[i] = 1;

            while (!queue_empty()) {
                int v = get();
                visit(v);

                for (node *t = a[____①____]; t != NULL; t = t->next) {
                    if (check[t->vertex] == 0) {
                        put(____②____);
                        ____③____;
                    }
                }
            }
        }
    }
}
```

---

## 문제 2. BFS 방문 순서

공통 그래프 1에 대해 `BFS_adjlist()`를 수행한다.

1. 시작 정점이 A일 때 방문 순서를 쓰시오.
2. queue에 들어가는 순서를 단계별로 쓰시오.
3. 각 단계에서 `check[]`가 어떻게 변하는지 간단히 표시하시오.

---

## 문제 3. BFS 코드 이해

다음 질문에 답하시오.

1. `check[t->vertex] = 1;`을 `get()` 이후가 아니라 `put()` 직후에 하는 이유는 무엇인가?
2. `for (node *t = a[v]; ... )`에서 `a[i]`가 아니라 `a[v]`여야 하는 이유는 무엇인가?
3. 바깥쪽 `for (int i = 0; i < V; i++)`가 필요한 이유는 무엇인가?

---

## 문제 4. BFS_adjmatrix 빈칸 채우기

```c
void BFS_adjmatrix(int a[][MAX_NODE], int V) {
    init_queue();
    for (int i = 0; i < V; i++)
        check[i] = 0;

    for (int i = 0; i < V; i++) {
        if (check[i] == 0) {
            put(i);
            check[i] = 1;

            while (!queue_empty()) {
                int v = get();
                visit(v);

                for (int j = 0; j < V; j++) {
                    if (a[____①____][____②____] != 0) {
                        if (check[j] == 0) {
                            put(____③____);
                            ____④____;
                        }
                    }
                }
            }
        }
    }
}
```

---

## 문제 5. BFS spanning tree

공통 그래프 1에 대해 BFS를 수행할 때 만들어지는 spanning tree의 간선을 순서대로 쓰시오.

---

# Part 2. DFS

## 문제 6. Recursive DFS 빈칸 채우기

```c
void DFS_recur_list(node *a[], int V, int i) {
    check[i] = ____①____;
    visit(i);

    for (node *t = a[i]; t != NULL; t = t->next) {
        if (check[t->vertex] == 0)
            ____②____;
    }
}
```

---

## 문제 7. Recursive DFS 방문 순서

공통 그래프 1에 대해 recursive DFS를 수행한다.

1. A에서 시작할 때 방문 순서를 쓰시오.
2. 호출 스택의 흐름을 `A -> D -> ...` 형태로 적으시오.
3. 왜 adjacency list의 저장 순서가 DFS 결과에 영향을 주는지 설명하시오.

---

## 문제 8. Non-recursive DFS 빈칸 채우기

```c
void nrDFS_adjlist(node *a[], int V) {
    init_stack();
    for (int i = 0; i < V; i++)
        check[i] = 0;

    for (int i = 0; i < V; i++) {
        if (check[i] == 0) {
            push(i);
            check[i] = 1;

            while (!stack_empty()) {
                int v = ____①____;
                visit(v);

                for (node *t = a[v]; t != NULL; t = t->next) {
                    if (check[t->vertex] == 0) {
                        ____②____;
                        ____③____;
                    }
                }
            }
        }
    }
}
```

---

## 문제 9. Recursive vs Non-recursive DFS

공통 그래프 1에 대해 다음을 비교하시오.

1. recursive DFS 방문 순서
2. non-recursive DFS 방문 순서
3. 두 결과가 달라질 수 있는 이유
4. stack에 push하는 순서를 바꾸면 결과가 어떻게 달라질 수 있는지 설명

---

## 문제 10. DFS에서 check 배열의 역할

다음 질문에 답하시오.

1. DFS에서 `check[i] = 1`은 어떤 의미인가?
2. non-recursive DFS에서 `push()`할 때 check를 바꾸지 않고, `pop()` 이후에 바꾸면 어떤 일이 생길 수 있는가?
3. DFS에서 disconnected graph를 처리하려면 어떤 구조가 필요한가?

---

# Part 3. AP (Articulation Point)

## 문제 11. AP_recur 빈칸 채우기

```c
int AP_recur(node *a[], int i) {
    int min, m;
    check[i] = min = ____①____;

    for (node *t = a[i]; t != NULL; t = t->next) {
        if (i == 0 && check[t->vertex] == 0)
            ____②____;

        if (check[t->vertex] == 0) {
            m = ____③____;
            if (m < min)
                min = m;

            if (____④____ && i != 0)
                printf("* %c %10d %30d\n", int2name(i), check[i], m);
            else
                printf("  %c %10d %30d\n", int2name(i), check[i], m);
        }
        else {
            if (check[t->vertex] < min)
                ____⑤____;
        }
    }
    return min;
}
```

---

## 문제 12. AP의 핵심 변수 의미

다음 변수의 의미를 각각 설명하시오.

1. `order`
2. `check[i]`
3. `min`
4. `m`
5. `son_of_root`

---

## 문제 13. root 예외 설명

AP 탐색에서 root node는 왜 일반 정점과 다른 기준으로 단절점을 판단하는가?

---

## 문제 14. AP 찾기

다음 그래프에서 articulation point를 모두 찾으시오.

```text
A : B
B : D C A
C : B
D : B
```

그리고 `check[]`, `m`, `min`의 관점에서 이유를 설명하시오.

---

## 문제 15. AP 출력표 완성

다음 그래프에 대해 `AP_search()`를 수행했다고 하자.

```text
A : C B
B : D A
C : E A
D : F B
E : G C
F : D
G : E
```

아래 표를 완성하시오.

```text
Node | Order of Visit | Highest Position connected with its children
```

단, root에 대한 판정도 함께 쓰시오.

---

# Part 4. Priority Queue / Heap

## 문제 16. upheap 빈칸 채우기

```c
void upheap(int h[], int k) {
    int v = h[k];
    h[0] = INT_MAX;

    while (h[k / 2] <= v && ____①____) {
        h[k] = ____②____;
        ____③____;
    }
    h[k] = v;
}
```

---

## 문제 17. downheap 빈칸 채우기

```c
void downheap(int h[], int N, int k) {
    int v = h[k];

    while (2 * k <= N) {
        int i = ____①____;
        if (i + 1 <= N && h[i] < h[i + 1])
            i++;

        if (v >= h[i])
            break;

        h[k] = h[i];
        ____②____;
    }
    h[k] = v;
}
```

---

## 문제 18. heap_sort 과정 추적

문자열 `TOSORTALGORITHM`에 대해 heap sort를 수행할 때,

1. 초기 입력 데이터
2. heap construction 이후의 heap 상태
3. extract를 반복하면서 배열이 채워지는 과정
4. 최종 정렬 결과

를 쓰시오.

---

## 문제 19. heap에서 extract가 필요한 이유

다음 질문에 답하시오.

1. insert를 하면서 이미 heap이 만들어졌는데, 왜 다시 `extract()`를 해야 정렬이 되는가?
2. 왜 정렬 결과를 뒤에서부터 채우는가?
3. max-heap과 min-heap에서 결과 배열 방향이 어떻게 달라지는가?

---

# Part 5. PFS

## 문제 20. PFS 핵심 코드 빈칸 채우기

```c
int pq_update(int h[], int v, int p) {
    if (check[v] == UNSEEN) {
        h[++nheap] = v;
        check[v] = p;
        upheap(h, nheap);
        return 1;
    }
    else {
        if (check[v] < p) {
            check[v] = p;
            ____①____;
            return 1;
        }
        else
            return 0;
    }
}
```

```c
void PFS_adjlist(node *g[], int V) {
    pq_init();
    for (int i = 0; i <= V; i++) {
        check[i] = UNSEEN;
        parent[i] = 0;
    }

    for (int i = 0; i < V; i++) {
        if (check[i] == UNSEEN) {
            parent[i] = -1;
            pq_update(heap, i, UNSEEN);

            while (!pq_empty()) {
                int v = pq_extract(heap);
                check[v] = ____②____;
                visit(v);

                for (node *t = g[v]; t != NULL; t = t->next) {
                    if (check[t->vertex] < 0)
                        if (pq_update(heap, t->vertex, ____③____))
                            parent[t->vertex] = v;
                }
            }
        }
    }
}
```

---

## 문제 21. PFS에서 check[]의 의미

PFS 코드에서 `check[]`는 단순 방문 배열이 아니다.

1. `UNSEEN`
2. 음수 값
3. 양수 값

이 각각 무엇을 의미하는지 설명하시오.

---

## 문제 22. adjust_heap의 역할

`pq_update()`에서 priority가 더 좋아졌을 때 `adjust_heap()`을 호출하는 이유를 설명하시오.

---

## 문제 23. PFS 방문 순서와 parent 배열

다음 weighted graph에 대해 PFS를 수행하시오.

```text
A : C:1 B:4
B : F:4 A:4
C : D:2 A:1
D : G:4 F:4 C:2 A:2
E : F:4 A:3
F : K:4 J:2 B:4 E:4 D:4
G : J:4 I:3 H:3 D:4
H : I:2 G:3
I : J:2 G:3 H:2
J : F:2 K:1 I:2 G:4
K : F:4 J:1
```

1. 방문 순서를 쓰시오.
2. 각 단계의 heap 상태를 쓰시오.
3. 최종 `parent[]`를 쓰시오.
4. 만들어진 spanning tree를 그리시오.

---

## 문제 24. PFS 개념 비교

다음 질문에 답하시오.

1. BFS의 queue와 PFS의 priority queue 차이
2. DFS와 PFS의 방문 기준 차이
3. PFS에서 `parent[]`가 왜 필요한지

---

# Part 6. Kruskal + Union-Find

## 문제 25. Kruskal 핵심 코드 빈칸 채우기

```c
void kruskal(edge e[], int V, int E) {
    int n = 0;

    find_init(V);
    pq_init();

    for (n = 0; n < E; n++)
        ____①____;

    n = 0;
    while (!pq_empty()) {
        int val = ____②____;

        if (find_set(e[val].v1, e[val].v2, UNION)) {
            ____③____;
            n++;
        }

        if (n == ____④____)
            break;
    }
}
```

---

## 문제 26. Kruskal의 heap에는 무엇이 들어가는가

다음 질문에 답하시오.

1. Kruskal의 heap에는 edge 자체가 들어가는가, edge 번호가 들어가는가?
2. 왜 그런 방식으로 구현하는가?
3. 비교는 무엇을 기준으로 하는가?

---

## 문제 27. Union-Find 함수 이해

다음 함수들의 역할을 설명하시오.

1. `find_init(int elem)`
2. `union_set(int elem, int asso)`
3. `find_set(int elem, int asso, int flag)`

또한 `parent[i] = -1`의 의미를 설명하시오.

---

## 문제 28. Kruskal 실행 결과

다음 edge 목록에 대해 Kruskal 알고리즘을 수행하시오.

```text
AB 4
AC 1
AD 2
AE 3
BF 4
CD 2
DF 4
DG 4
EF 4
FJ 2
FK 4
GH 3
GI 3
HI 2
IJ 2
JK 1
GJ 4
```

1. 선택되는 edge 순서를 쓰시오.
2. cycle이 생겨서 버려지는 edge를 표시하시오.
3. 최소 비용을 구하시오.
4. 각 단계에서 집합(parent 구조)이 어떻게 변하는지 쓰시오.

---

## 문제 29. find_set의 return 값 의미

`find_set(e[val].v1, e[val].v2, UNION)`의 return 값이 참이라는 것은 정확히 무슨 뜻인가?

---

## 문제 30. Kruskal vs PFS

두 알고리즘 모두 spanning tree를 만든다.

1. 공통점
2. 차이점
3. cycle 판정 방식의 차이
4. 자료구조 사용 차이

를 설명하시오.

---

# Part 7. Region Filling / Flood Filling

## 문제 31. Recursive flood filling 개념

2차원 배열에서 recursive flood filling을 수행할 때,

1. 종료 조건이 왜 필요한가?
2. 방문 표시를 언제 해야 하는가?
3. 상하좌우 재귀 호출 순서가 결과에 어떤 영향을 줄 수 있는가?

설명하시오.

---

## 문제 32. Stack 기반 non-recursive flood filling

recursive flood filling을 stack 기반으로 바꾸고자 한다.

다음 빈칸을 채우시오.

```c
push(start);
while (!stack_empty()) {
    point p = ____①____;
    if (is_valid(p) && not_filled(p)) {
        fill(p);
        ____②____;
        ____③____;
        ____④____;
        ____⑤____;
    }
}
```

단, 네 방향 이웃을 모두 고려하시오.

---

## 문제 33. Recursive ↔ Non-recursive 비교

flood filling에서 recursive 방식과 stack 방식의 차이를 설명하시오.

---

# Part 8. 2017 스타일 응용 문제

## 문제 34. Josephus - 원형 연결리스트 빈칸 채우기

```c
typedef struct _node {
    char key;
    struct _node *next;
} node;

node *head;

void make_list(char k) {
    node *t;
    char j;

    t = ____①____;
    t->key = 'A';
    head = t;

    for (j = 'B'; j <= k; j++) {
        t->next = ____②____;
        t = t->next;
        t->key = j;
    }
    ____③____;
}

void delete_after(node *t) {
    node *s;
    s = t->next;
    t->next = t->next->next;
    ____④____;
}
```

---

## 문제 35. Josephus 결과

`joseph('J', 4)`를 수행할 때 제거되는 문자의 순서를 쓰시오.

---

## 문제 36. postfix 계산 빈칸 채우기

```c
int calc_postfix(char *p) {
    int j;
    init_stack();
    while (*p) {
        if (*p >= '0' && *p <= '9') {
            j = atoi(p);
            push(j);
            ____①____;
        }
        else if (*p == '+') {
            push(____②____);
            ____①____;
        }
        else if (*p == '-') {
            j = ____③____;
            push(____④____);
            ____①____;
        }
        else if (*p == '*') {
            push(____⑤____);
            ____①____;
        }
        else {
            ____①____;
        }
    }
    ____⑥____;
}
```

---

## 문제 37. postfix 계산 결과

입력이 다음일 때 출력 결과를 구하시오.

```c
char input[] = "1 2 3 * -";
```

또한 stack의 변화를 단계별로 쓰시오.

---

## 문제 38. parse tree 생성 빈칸 채우기

postfix 식으로 parse tree를 만드는 코드이다.

```c
node *make_parse_tree(char *p) {
    node *t;
    while (*p != '\0') {
        if (*p == ' ') {
            p++;
            continue;
        }

        t = ____①____;
        t->key = ____②____;
        t->left = tail;
        t->right = tail;

        if (is_operator(*p)) {
            ____③____;
            ____④____;
        }
        push(t);
        p++;
    }
    ____⑤____;
}
```

---

## 문제 39. parse tree 그리기

다음 postfix 식에 대해 parse tree를 그리시오.

```text
A B C * D - +
```

또한 preorder 결과를 쓰시오.

---

## 문제 40. recursive preorder를 non-recursive로 바꾸기

다음 recursive preorder를 stack 기반 non-recursive로 바꾸는 문제이다.

```c
void preorder(node *t) {
    init_stack();
    push(t);
    while (____①____) {
        t = ____②____;
        if (t != tail) {
            visit(t);
            push(t->right);
            push(t->left);
        }
    }
}
```

빈칸을 채우고, 왜 `right`를 먼저 push하는지 설명하시오.

---

## 문제 41. 구조체 메모리 할당

```c
typedef struct _model {
    int val;
    float *color;
} model;

void main() {
    int k;
    model *object;

    ____①____;
    for (k = 0; k < 5; k++) {
        ____②____;
    }
}
```

다음 조건을 만족하도록 빈칸을 채우시오.

- `object`는 5개의 `model`을 가리킨다.
- 각 `model`의 `color`는 float 3개를 가리킨다.
- `calloc()`을 사용한다.

---

# Part 9. 종합 서술형

## 문제 42. 방문 순서가 왜 달라지는가

같은 그래프라도 BFS, recursive DFS, non-recursive DFS, PFS의 방문 순서는 달라질 수 있다.
그 이유를 자료구조 관점에서 설명하시오.

---

## 문제 43. check 배열의 역할 비교

다음 알고리즘에서 `check[]`가 어떤 역할을 하는지 비교하시오.

1. BFS
2. DFS
3. AP
4. PFS

---

## 문제 44. parent 배열의 역할 비교

다음 알고리즘에서 `parent[]`가 어떤 의미를 가지는지 설명하시오.

1. DFS tree
2. PFS tree
3. Union-Find in Kruskal

---

## 문제 45. 시험 직전 최종 점검 문제

다음 항목 각각에 대해, 종이에 코드 없이 설명할 수 있으면 O, 아니면 X로 표시하시오.

1. BFS에서 `put`과 `get`의 순서
2. non-recursive DFS에서 `push`와 `pop`의 의미
3. AP에서 root 예외가 필요한 이유
4. PFS에서 `adjust_heap()`이 필요한 이유
5. Kruskal에서 cycle 판정 방법
6. Union-Find에서 root를 찾는 방법
7. heap sort에서 extract가 필요한 이유
8. postfix 계산에서 `-` 연산 시 pop 순서가 중요한 이유
9. parse tree에서 operator를 만나면 왜 pop 두 번 하는지
10. recursive preorder에서 non-recursive로 바꿀 때 stack에 어떤 순서로 넣어야 하는지

---

# 보너스 실전 세트

## 문제 46. 실전형 빈칸 패키지

다음 키워드에 대해 시험처럼 한 줄씩 직접 써 보시오.

1. `queue_empty()`의 반환 조건
2. `stack_empty()`의 반환 조건
3. `put()`에서 새 노드를 tail 앞에 연결하는 코드
4. `get()`에서 맨 앞 노드를 제거하는 코드
5. `upheap()`의 while 조건
6. `downheap()`에서 더 좋은 child 선택 코드
7. `find_set()`에서 root 찾는 while문
8. `delete_after()`에서 free 코드
9. `pq_extract()`의 핵심 세 줄
10. `AP_search()`에서 root 판정 코드

---

## 문제 47. 실전형 결과 예측 패키지

다음 각각에 대해 결과를 예측하시오.

1. BFS 방문순서
2. recursive DFS 방문순서
3. non-recursive DFS 방문순서
4. AP 목록
5. PFS 방문순서
6. Kruskal 선택 edge 순서
7. postfix 계산 결과
8. parse tree preorder 결과

---

## 문제 48. 실전형 이유 설명 패키지

다음 문장을 각각 2~4줄로 설명하시오.

1. 왜 BFS는 queue를 쓰는가?
2. 왜 DFS는 stack/recursion을 쓰는가?
3. 왜 AP는 DFS 기반으로 찾는가?
4. 왜 PFS는 priority queue를 쓰는가?
5. 왜 Kruskal은 Union-Find를 쓰는가?

---

# 마무리 체크

이 문서의 문제를 풀 때는 다음 방식으로 연습하는 것을 권장한다.

1. **빈칸만 맞히지 말고, 그 줄이 왜 필요한지 말로 설명하기**
2. **방문 순서를 쓸 때 queue/stack/heap 상태까지 같이 적기**
3. **AP, PFS, Kruskal은 check/parent 값이 어떻게 변하는지 함께 보기**
4. **old-style 문제(Josephus/postfix/parse tree)도 버리지 않기**

