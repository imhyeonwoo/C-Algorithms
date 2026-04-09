# BFS 구현 시 핵심 정리 (Adjacency List / Matrix)

## 1. 핵심 결론
- BFS에서 이웃을 탐색할 때는 **항상 현재 노드 `v` 기준**으로 탐색해야 한다.
- 즉,
  - ❌ `a[i]`, `a[i][j]` 사용 → 잘못된 경우 발생
  - ✅ `a[v]`, `a[v][j]` 사용 → 올바른 BFS

---

## 2. 변수 역할 구분 (매우 중요)
- `i` : BFS를 시작할 **시작 정점 후보**
- `v` : 큐에서 꺼낸 **현재 처리 중인 정점**

👉 이 둘을 섞으면 버그 발생

---

## 3. Adjacency List BFS (정답 코드)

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

                for (node *t = a[v]; t != NULL; t = t->next) {
                    if (check[t->vertex] == 0) {
                        put(t->vertex);
                        check[t->vertex] = 1;
                    }
                }
            }
        }
    }
}
```

---

## 4. Adjacency Matrix BFS (정답 코드)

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
                    if (a[v][j] != 0) {
                        if (check[j] == 0) {
                            put(j);
                            check[j] = 1;
                        }
                    }
                }
            }
        }
    }
}
```

---

## 5. 틀린 코드 패턴

```c
if (a[i][j] != 0)   // ❌ 잘못된 코드
```

👉 문제:
- 항상 시작 노드 `i` 기준으로만 탐색
- BFS가 확장되지 않음

---

## 6. 왜 가끔 맞는 것처럼 보이냐?

다음 경우에는 우연히 맞을 수 있음:

1. 단순한 직선 그래프
2. 완전 연결 그래프

👉 하지만 일반 그래프에서는 틀림

---

## 7. 반례 (중요)

그래프:

A - B - C - D

- 올바른 BFS: A B C D
- 잘못된 코드: A B (여기서 멈춤)

---

## 8. BFS 핵심 원리

BFS는 다음 흐름:

1. 시작 노드 enqueue
2. dequeue
3. 현재 노드의 이웃 탐색
4. 이웃 enqueue
5. 반복

👉 항상 **현재 노드 기준 탐색**

---

## 9. 포인터 관련 핵심

```c
typedef struct _dnode {
    int vertex;
    struct _dnode *next;
} node;
```

- `node *t` : 노드의 주소 (포인터)
- `t = t->next` : 다음 노드로 이동

👉 연결리스트는 반드시 포인터로 순회

---

## 10. 한 줄 정리

> BFS에서는 반드시 **현재 노드 v 기준으로 이웃을 탐색해야 한다.**
