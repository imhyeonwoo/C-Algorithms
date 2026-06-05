# DFS / 단절점(AP) 모의문제 모음

아래 문제들은 업로드한 DFS / AP 코드 스타일을 기준으로 만든 교수님 스타일 모의문제입니다.  
핵심은 다음 5가지입니다.

- 코드 빈칸 채우기
- 방문 순서 쓰기
- stack 변화 쓰기
- `check[]`, `order`, `min`, `m`, `son_of_root` 해석
- 단절점 판별과 DFS tree 이해

기준 코드: 업로드한 DFS / AP 코드 구조를 반영함.

---

# 공통 그래프 1

다음 adjacency list를 공통 그래프 1이라 하자.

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

정점 이름은 A부터 I까지이며, 무방향 그래프이다.

---

# 공통 그래프 2

다음 adjacency list를 공통 그래프 2라 하자.

```text
A : B
B : D C A
C : B
D : B
```

---

# 공통 그래프 3

다음 adjacency list를 공통 그래프 3이라 하자.

```text
A : C B
B : E D A
C : F A
D : B
E : G B
F : C
G : E
```

---

# 1. DFS recursive adjlist 빈칸 채우기 (10점)

다음 코드는 adjacency list에 대한 recursive DFS이다.

```c
void DFS_recur_list(node *a[], int V, int i) {
    node *t;
    ___①___;
    visit(i);

    for (t = a[i]; t != NULL; t = t->next) {
        if (check[t->vertex] == 0)
            ___②___;
    }
}
```

1. 빈칸 ①, ②를 채우시오.
2. `visit(i)`를 재귀호출 뒤에 두면 traversal 성격이 어떻게 달라지는지 간단히 설명하시오.

---

# 2. DFS adjlist 방문 순서 (12점)

공통 그래프 1에 대해 다음 함수를 수행한다.

```c
void DFS_adjlist(node *a[], int V) {
    for (int i = 0; i < V; i++)
        check[i] = 0;

    for (int i = 0; i < V; i++) {
        if (check[i] == 0) {
            DFS_recur_list(a, V, i);
        }
    }
}
```

1. 시작 정점이 A일 때 방문 순서를 쓰시오.
2. 각 정점이 처음 방문될 때의 DFS tree 간선을 순서대로 쓰시오.
3. `for (int i = 0; i < V; i++)` 바깥 반복문이 필요한 이유를 설명하시오.

---

# 3. DFS non-recursive adjlist 빈칸 채우기 (12점)

다음은 non-recursive DFS 코드의 일부이다.

```c
void nrDFS_adjlist(node *a[], int V) {
    node *t;
    init_stack();
    for (int i = 0; i < V; i++)
        check[i] = 0;

    for (int i = 0; i < V; i++) {
        if (check[i] == 0) {
            ___①___;
            ___②___;

            while (!stack_empty()) {
                int v = ___③___;
                visit(v);

                for (t = a[v]; t != NULL; t = t->next) {
                    if (check[t->vertex] == 0) {
                        ___④___;
                        ___⑤___;
                    }
                }
            }
        }
    }
}
```

1. 빈칸 ①~⑤를 채우시오.
2. 왜 `check[t->vertex] = 1`을 `push()` 직후에 하는지 설명하시오.

---

# 4. DFS non-recursive 방문 순서 + stack 변화 (15점)

공통 그래프 1에 대해 `nrDFS_adjlist()`를 수행한다.

1. 방문 순서를 쓰시오.
2. 각 단계에서 stack에 들어가는(push) 순서를 쓰시오.
3. 각 단계에서 pop되는 정점을 순서대로 쓰시오.
4. recursive DFS 결과와 다를 수 있는 이유를 설명하시오.

---

# 5. DFS adjmatrix 빈칸 채우기 (10점)

다음은 adjacency matrix에 대한 recursive DFS이다.

```c
void DFS_recur_matrix(int a[][MAX_NODE], int V, int i) {
    check[i] = 1;
    visit(i);

    for (int j = 0; j < V; j++) {
        if (___①___)
            if (___②___)
                ___③___;
    }
}
```

1. 빈칸 ①, ②, ③을 채우시오.
2. adjacency list DFS와 adjacency matrix DFS의 순서가 달라질 수 있는 이유를 설명하시오.

---

# 6. disconnected graph DFS (10점)

다음 그래프를 생각하자.

```text
A : B
B : A
C : D
D : C
E :
```

1. `DFS_adjlist()`를 수행할 때 전체 방문 순서를 쓰시오.
2. connected component가 몇 개인지 쓰시오.
3. 바깥쪽 `for(i=0; i<V; i++)`가 없으면 어떤 문제가 생기는지 설명하시오.

---

# 7. stack 함수 빈칸 채우기 (8점)

```c
void init_stack() {
    top = ___①___;
}

int stack_empty() {
    return (top == ___②___);
}

void push(int t) {
    if (top >= MAX - 1) {
        printf("Stack Overflow!!!\n");
        return;
    }
    else {
        stack[++top] = ___③___;
    }
}

int pop() {
    if (top < 0) {
        printf("Stack Underflow!!!\n");
        return;
    }
    else
        return ___④___;
}
```

1. 빈칸 ①~④를 채우시오.
2. `push()`와 `pop()`의 시간복잡도를 쓰시오.

---

# 8. AP 코드 빈칸 채우기 (15점)

다음은 단절점 탐색 코드의 일부이다.

```c
int AP_recur(node *a[], int i) {
    int min, m;
    check[i] = min = ___①___;

    for (node *t = a[i]; t != NULL; t = t->next) {
        if (i == 0 && check[t->vertex] == 0)
            ___②___;

        if (check[t->vertex] == 0) {
            m = ___③___;
            if (m < min)
                min = ___④___;

            if (m >= check[i] && i != 0)
                printf("* %c %10d %30d\n", int2name(i), check[i], m);
            else
                printf("  %c %10d %30d\n", int2name(i), check[i], m);
        }
        else {
            if (check[t->vertex] < min)
                min = ___⑤___;
        }
    }
    return min;
}
```

1. 빈칸 ①~⑤를 채우시오.
2. `m >= check[i]`의 의미를 말로 설명하시오.

---

# 9. AP_search 함수 빈칸 채우기 (10점)

```c
void AP_search(node *a[], int V) {
    for (int i = 0; i < V; i++)
        check[i] = 0;
    ___①___;

    AP_recur(a, 0);

    if (___②___)
        printf("\n* ");
    else
        printf("\n  ");
    printf("%c number of son : %d\n", int2name(0), son_of_root);
}
```

1. 빈칸 ①, ②를 채우시오.
2. 왜 root 정점은 일반 정점과 다른 조건으로 단절점을 판정하는지 설명하시오.

---

# 10. 공통 그래프 2의 단절점 찾기 (15점)

공통 그래프 2에 대해 `AP_search()`를 수행한다.

1. DFS 방문 순서를 쓰시오.
2. 출력되는 표에서 어떤 정점이 `*` 표시되는지 쓰시오.
3. root의 `number of son` 값을 쓰시오.
4. 최종 단절점을 모두 쓰시오.

---

# 11. 공통 그래프 1의 단절점 찾기 (20점)

공통 그래프 1에 대해 `AP_search()`를 수행한다.

1. DFS 방문 순서를 쓰시오.
2. 각 정점의 `check[i]` 방문 순서를 쓰시오.
3. 단절점이 되는 정점을 모두 쓰시오.
4. root가 단절점인지 여부를 판정하시오.
5. 각 단절점에 대해 왜 단절점인지 한 줄씩 설명하시오.

---

# 12. min과 m의 의미 설명 (10점)

다음 물음에 답하시오.

1. `min`은 무엇을 뜻하는가?
2. `m`은 무엇을 뜻하는가?
3. 왜 non-tree edge를 만나면 `min = check[t->vertex]` 방향의 갱신이 가능한가?
4. `min < check[i]`이면 어떤 의미인지 설명하시오.

---

# 13. tree edge / non-tree edge 구분 (12점)

공통 그래프 1에서 recursive DFS를 수행한다고 하자.

1. tree edge를 모두 쓰시오.
2. non-tree edge를 3개 이상 쓰시오.
3. AP 알고리즘에서 tree edge와 non-tree edge를 다르게 처리하는 이유를 설명하시오.

---

# 14. DFS traversal 결과 예측 (12점)

다음 그래프에 대해 adjacency list가 아래 순서로 저장되어 있다고 하자.

```text
A : C B
B : E D A
C : A
D : B
E : B
```

1. recursive DFS 방문 순서를 쓰시오.
2. non-recursive DFS 방문 순서를 쓰시오.
3. 두 결과가 다르면 왜 다른지 설명하시오.

---

# 15. adjacency list 생성과 방문순서 (10점)

다음 입력 edge 순서대로 `input_adjlist()`에 넣는다고 하자.

```text
AB
AC
AD
BE
CF
DH
EF
FH
EG
GI
IH
```

1. 최종 adjacency list를 각 정점별로 쓰시오.
2. 이 adjacency list를 기준으로 recursive DFS 방문 순서를 쓰시오.
3. 입력 순서가 바뀌면 방문 순서가 달라질 수 있는 이유를 설명하시오.

---

# 16. DFS spanning tree 문제 (10점)

공통 그래프 1에 대해 recursive DFS를 수행할 때 만들어지는 spanning tree 간선을 순서대로 쓰시오.

---

# 17. 단절점 판별 참/거짓 (각 2점, 총 10점)

다음 문장의 참/거짓을 쓰시오.

1. DFS에서 어떤 정점이 한 번 방문되면 `check[i]`는 다시 0이 될 수 있다.
2. non-recursive DFS에서는 stack에 같은 정점이 여러 번 들어갈 수도 있으므로, 보통 push할 때 방문 표시를 한다.
3. root 정점은 자식이 1개 이상이면 항상 단절점이다.
4. `m >= check[i]`이면 일반 정점 `i`는 단절점 후보가 된다.
5. non-tree edge는 조상으로 우회할 수 있는 가능성을 뜻한다.

---

# 18. 서술형: 교수님 스타일 핵심 설명 (10점)

다음 4개를 짧고 정확하게 설명하시오.

1. recursive DFS와 non-recursive DFS의 차이
2. stack을 사용하는 이유
3. AP에서 root를 따로 처리하는 이유
4. `order`가 필요한 이유

---

# 19. 코드 추적 문제 1 (15점)

다음 그래프를 사용한다.

```text
A : B
B : D C A
C : E B
D : B
E : C
```

`DFS_adjlist()`를 수행할 때 다음을 쓰시오.

1. 방문 순서
2. 각 정점의 `check[]` 변화
3. DFS tree 간선
4. 단절점

---

# 20. 코드 추적 문제 2 (15점)

다음 그래프를 사용한다.

```text
A : C B
B : D A
C : F E A
D : B
E : C
F : C
```

`nrDFS_adjlist()`를 수행할 때 다음을 쓰시오.

1. push 순서
2. pop 순서
3. 방문 순서
4. spanning tree 간선

---

# 21. AP 출력 형식 맞추기 (15점)

공통 그래프 2에 대해 다음 출력 형식을 완성하시오.

```text
Find Articulation Points
Node | Order of Visit | Highest Position connected with its children
  ?          ?                              ?
* ?          ?                              ?
  ?          ?                              ?

* A number of son : ?
```

각 `?`를 채우시오.

---

# 22. root가 단절점이 아닌 경우 예시 (10점)

다음 그래프를 직접 하나 설계하시오.

조건:
- root를 A로 두고 DFS 시작
- root A의 자식 수가 1
- root A는 단절점이 아님
- 다른 단절점은 1개 이상 존재

그리고 그 그래프에 대해
1. adjacency list를 쓰고
2. DFS 방문 순서를 쓰고
3. 단절점을 쓰시오.

---

# 23. root가 단절점인 경우 예시 (10점)

다음 조건을 만족하는 그래프를 직접 하나 설계하시오.

- root를 A로 두고 DFS 시작
- `son_of_root > 1`
- A가 단절점임

그리고
1. adjacency list
2. DFS 방문 순서
3. `son_of_root`
4. 단절점 목록

을 쓰시오.

---

# 24. AP 로직 설명형 (12점)

다음 문장을 코드와 연결하여 설명하시오.

자식 subtree가 나를 못 넘는다 <=> 나한테 의존한다 <=> 나는 단절점이다

설명에 반드시 다음 용어를 포함하시오.

- `m`
- `check[i]`
- 조상
- 우회 경로
- subtree

---

# 25. 종합 문제 (30점)

공통 그래프 1에 대해 다음을 모두 수행하시오.

1. recursive DFS 방문 순서
2. non-recursive DFS 방문 순서
3. DFS spanning tree 간선
4. AP 탐색 시 각 정점의 방문 순서(`check`)
5. 단절점 목록
6. root의 자식 수
7. adjacency list 순서가 바뀌면 결과가 왜 달라질 수 있는지 설명

---

# 추가 연습용 짧은 문제

## A. 한 줄 빈칸

1. `check[i] = min = ________;`
2. `if (i == 0 && check[t->vertex] == 0) ________;`
3. `while (!__________) {`
4. `int v = ________;`
5. `if (check[t->vertex] == 0) ________(t->vertex);`

## B. 한 줄 설명

1. `order`
2. `son_of_root`
3. `min`
4. `m`
5. `non-tree edge`

## C. 자주 틀리는 포인트

1. root 단절점 조건
2. push할 때 check를 바꾸는 이유
3. adjacency list 순서와 방문 순서 관계
4. recursive DFS와 non-recursive DFS의 차이
5. 단절점과 단순 방문순서를 혼동하지 않기

---

# 공부 팁

이 파일의 문제는 다음 순서로 푸는 것을 추천함.

1. 1~7번: DFS 기본 코드/방문순서/stack
2. 8~14번: AP 로직 이해
3. 15~21번: 코드 추적 + 출력형
4. 22~25번: 서술/종합

특히 시험 직전에는 아래 3개를 반복하는 것이 좋음.

- `DFS_adjlist`, `nrDFS_adjlist`, `AP_recur`를 빈 종이에 직접 쓰기
- 그래프 하나 보고 방문순서/stack/단절점 동시에 추적하기
- root와 일반 정점의 단절점 조건 구분하기
