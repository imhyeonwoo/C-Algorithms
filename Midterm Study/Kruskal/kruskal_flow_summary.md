# Kruskal 알고리즘 정리 (현재 코드 기준)

## 1. 전체 목적
이 코드는 **가중치가 있는 무방향 그래프**에서 **최소 신장 트리(MST, Minimum Spanning Tree)** 를 구하기 위해 Kruskal 알고리즘을 구현한 것이다.

Kruskal의 핵심 아이디어는 다음 한 줄로 요약된다.

> **가중치가 가장 작은 edge부터 하나씩 보면서, cycle이 생기지 않으면 선택한다.**

---

## 2. 이 코드에서 중요한 자료구조

### (1) `edge Edge[MAX_NODE]`
모든 edge 정보를 저장한다.

각 원소는 다음 정보를 가진다.

- `v1`: edge의 한쪽 정점
- `v2`: edge의 다른쪽 정점
- `weight`: edge의 가중치

예를 들어 `AB 3` 이 입력되면,

- `v1 = A`
- `v2 = B`
- `weight = 3`

으로 저장된다.

---

### (2) `int heap[MAX_NODE]`
Priority Queue 역할을 하는 heap 배열이다.

주의할 점은, 이 heap에는 **edge 자체가 들어가는 것이 아니라 edge의 번호(index)** 가 들어간다는 점이다.

예를 들어:

- `Edge[0] = AB, 4`
- `Edge[1] = AC, 2`
- `Edge[2] = BC, 1`

이라면 heap에는 `0, 1, 2`가 들어가고,
비교는 `Edge[index].weight` 기준으로 이루어진다.

즉 heap은 결국 **가장 가벼운 edge 번호를 먼저 꺼내기 위한 도구**다.

---

### (3) `int parent[MAX_NODE]`
Union-Find를 위한 배열이다.

이 배열은 **현재 정점들이 어떤 집합으로 묶여 있는지** 관리한다.
Kruskal에서는 어떤 edge를 선택했을 때 cycle이 생기는지를 알아야 하므로, 이 배열이 필요하다.

이 코드에서는 다음처럼 해석하면 된다.

- `parent[x] < 0` 이면 `x`는 자기 집합의 대표(root)
- `parent[x] >= 0` 이면 `x`의 부모는 `parent[x]`

처음에는 모든 정점이 서로 독립된 집합이므로 전부 `-1`로 시작한다.

---

### (4) `int cost`
선택된 MST edge들의 총 가중치를 누적한다.

---

## 3. 전체 실행 흐름

프로그램의 큰 흐름은 다음과 같다.

1. `main()`에서 파일을 연다.
2. `input_edge()`로 모든 edge를 `Edge[]`에 저장한다.
3. `kruskal()`을 호출한다.
4. `kruskal()` 안에서
   - Union-Find 초기화
   - heap 초기화
   - 모든 edge를 heap에 삽입
   - 가장 작은 edge부터 하나씩 꺼내며 cycle 검사
   - cycle이 없으면 edge 선택
   - edge를 `V-1`개 고르면 종료
5. 최종 최소 비용을 출력한다.

---

## 4. 함수 호출 순서 중심으로 보는 전체 흐름

현재 코드 기준으로 함수 흐름을 쓰면 아래와 같다.

```text
main
 ├─ input_edge(Edge, &V, &E)
 └─ kruskal(Edge, V, E)
      ├─ find_init(V)
      ├─ pq_init()
      ├─ for each edge index n = 0..E-1
      │    └─ pq_insert(heap, n)
      │         └─ upheap(heap, nheap)
      └─ while (!pq_empty())
           ├─ pq_extract(heap)
           │    └─ downheap(heap, 1)
           ├─ find_set(e[val].v1, e[val].v2, UNION)
           │    └─ union_set(i, j)   // 서로 다른 집합일 때만
           └─ visit(val)             // 선택된 edge 출력 + cost 누적
```

즉 Kruskal 알고리즘을 실제로 굴리는 중심 함수는 `kruskal()`이고,
나머지 함수들은 그 안에서 필요한 부품처럼 동작한다.

---

## 5. `main()`에서 시작되는 흐름

```c
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_edge(Edge, &V, &E);
	printf("\n\nVisit Order of Minimum Spanning Tree\n");
	kruskal(Edge, V, E);
	printf("\n\nMinimum cost is %d\n", cost);
	fclose(fp);

	return 0;
}
```

### 역할
- 파일을 열고
- edge 정보를 입력받고
- Kruskal을 실행한 뒤
- 최소 비용을 출력한다.

즉 실제 알고리즘 흐름은 `kruskal()`에서 시작된다고 보면 된다.

---

## 6. `input_edge()` : edge 정보 준비

```c
void input_edge(edge e[], int *V, int *E) {
	char vertex[3];
	int w;
	printf("\nInput number of nodes and edges\n");
	fscanf(fp, "%d %d", V, E);
	printf("Input Two Nodes consisting of Edge and its Weight -> ");
	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%s %d", vertex, &w);

		vertex[2] = NULL;

		e[i].v1 = name2int(vertex[0]);
		e[i].v2 = name2int(vertex[1]);
		e[i].weight = w;
	}
}
```

### 역할
파일에서 edge들을 읽어서 `Edge[]` 배열에 저장한다.

예를 들어 파일에

```text
4 5
AB 3
AC 1
BC 2
BD 4
CD 5
```

가 있으면,

- `V = 4`
- `E = 5`

가 되고,

- `Edge[0] = {A, B, 3}`
- `Edge[1] = {A, C, 1}`
- `Edge[2] = {B, C, 2}`
- `Edge[3] = {B, D, 4}`
- `Edge[4] = {C, D, 5}`

처럼 저장된다.

### 참고
`vertex[2] = NULL;` 은 사실 문자열 끝을 표시하려는 의도인데,
문자 하나를 넣는 자리에는 보통 `NULL`보다는 `\0`를 쓰는 것이 더 자연스럽다.

즉 보통은 다음처럼 쓴다.

```c
vertex[2] = '\0';
```

다만 현재 입력이 `AB`처럼 두 글자라면 실질적으로 큰 문제 없이 동작할 수도 있다.

---

## 7. `kruskal()` : 알고리즘 본체

```c
void kruskal(edge e[], int V, int E) {
	int n, val = 0;
	find_init(V);
	pq_init();
	for (n = 0; n < E; n++)
		pq_insert(heap, n);

	n = 0;
	while (!pq_empty()) {
		int val = pq_extract(heap);
		if (find_set(e[val].v1, e[val].v2, UNION)) {
			visit(val);
			n++;
		}
		
		if (n == V - 1)
			break;
	}
}
```

이 함수가 Kruskal 알고리즘의 핵심이다.

### 전체 흐름
1. `find_init(V)`로 모든 정점을 독립된 집합으로 초기화
2. `pq_init()`으로 heap 초기화
3. 모든 edge 번호를 heap에 넣음
4. 가장 작은 weight edge부터 하나씩 꺼냄
5. 해당 edge의 양 끝 정점이 다른 집합이면 채택
6. edge를 `V-1`개 채택하면 종료

---

## 8. `find_init(V)` : Union-Find 초기화

```c
void find_init(int elem) {
	for (int i = 0; i < elem; i++)
		parent[i] = -1;
}
```

### 역할
모든 정점을 처음에는 각각 독립된 집합으로 만든다.

예를 들어 정점이 A, B, C, D라면 초기 상태는

```text
A   B   C   D
```

서로 연결되지 않은 상태다.

배열로는 다음과 같다.

```c
parent[A] = -1;
parent[B] = -1;
parent[C] = -1;
parent[D] = -1;
```

즉 각 정점이 자기 집합의 대표(root)로 시작한다.

---

## 9. `pq_init()` : heap 비우기

```c
void pq_init() {
	nheap = 0;
}
```

### 역할
heap을 빈 상태로 만든다.

---

## 10. `for (n = 0; n < E; n++) pq_insert(heap, n);`

이 부분은 모든 edge를 heap에 넣는 단계다.

여기서 `n`은 edge 번호다.
즉:

- `0번 edge`
- `1번 edge`
- `2번 edge`
- ...

를 순서대로 heap에 넣는다.

중요한 점은 **heap에 저장되는 값은 edge 번호이고, 정렬 기준은 edge의 weight** 라는 점이다.

즉 이 반복문이 끝나면,

> **가장 weight가 작은 edge부터 꺼낼 수 있는 상태**

가 된다.

---

## 11. `pq_insert()` 와 `upheap()`

### `pq_insert()`

```c
void pq_insert(int h[], int v) {
	h[++nheap] = v;
	upheap(h, nheap);
}
```

### 역할
새 edge 번호 `v`를 heap 맨 뒤에 넣고, `upheap()`으로 heap 성질을 복구한다.

---

### `upheap()`

```c
void upheap(int h[], int k) {
	int v = h[k];

	while (k > 1 && Edge[h[k / 2]].weight > Edge[v].weight) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}
```

### 역할
heap 맨 뒤에 새로 들어온 edge를 위로 올리면서, min-heap 성질을 유지한다.

### 왜 이렇게 비교하나?
heap에는 edge 번호가 들어 있으므로,
실제 비교는

```c
Edge[index].weight
```

로 해야 한다.

즉 부모 edge의 weight가 더 크면, 더 작은 weight를 가진 현재 edge가 위로 올라간다.

---

## 12. `while (!pq_empty())`

이제 heap에서 edge를 하나씩 꺼내며 검사하는 단계다.

```c
while (!pq_empty()) {
	int val = pq_extract(heap);
	if (find_set(e[val].v1, e[val].v2, UNION)) {
		visit(val);
		n++;
	}
	
	if (n == V - 1)
		break;
}
```

이 부분이 Kruskal 알고리즘의 핵심 반복문이다.

### 반복문 안에서 하는 일
1. 가장 작은 edge 하나 꺼냄
2. 그 edge의 양 끝 정점이 같은 집합인지 확인
3. 다른 집합이면 채택하고 union 수행
4. 채택한 edge 수가 `V-1`이면 종료

---

## 13. `pq_empty()`

```c
int pq_empty() {
	if (nheap == 0)
		return 1;
	return 0;
}
```

### 역할
heap이 비었는지 확인한다.

- 비었으면 `1`
- 아니면 `0`

---

## 14. `pq_extract()` 와 `downheap()`

### `pq_extract()`

```c
int pq_extract(int h[]) {
	int v = h[1];
	h[1] = h[nheap--];
	downheap(h, 1);
	return v;
}
```

### 역할
heap의 루트, 즉 **현재 가장 작은 weight를 가진 edge 번호**를 꺼낸다.

동작 순서는 다음과 같다.

1. 루트를 저장
2. 마지막 원소를 루트로 올림
3. `downheap()`으로 heap 재정렬
4. 원래 루트 반환

---

### `downheap()`

```c
void downheap(int h[], int k) {
	int v = h[k];

	while (k <= nheap / 2) {
		int i = 2 * k;

		if (i < nheap && Edge[h[i]].weight > Edge[h[i + 1]].weight)
			i++;

		if (Edge[v].weight <= Edge[h[i]].weight)
			break;

		h[k] = h[i];
		k = i;
	}
	h[k] = v;
}
```

### 역할
루트로 올라온 원소를 아래로 내리면서 min-heap 성질을 유지한다.

### 핵심 포인트
왼쪽 자식과 오른쪽 자식 중 더 작은 weight를 가진 쪽을 선택한 뒤,
현재 값보다 더 작으면 swap 방향으로 내려간다.

즉 결과적으로 heap의 루트에는 항상 **가장 작은 weight edge**가 오게 된다.

---

## 15. `find_set()` : cycle 검사 + 필요 시 union

```c
int find_set(int elem, int asso, int flag) {
	int i = elem, j = asso;
	while (parent[i] >= 0)
		i = parent[i];
	while (parent[j] >= 0)
		j = parent[j];

	if (flag == UNION && i != j)
		union_set(i, j);

	return (i != j);
}
```

### 역할
이 함수는 Kruskal에서 가장 중요한 판정 함수다.

현재 edge의 양 끝 정점이

- 서로 다른 집합인지
- 같은 집합인지

확인한다.

그리고 `flag == UNION`이면,
다른 집합일 때 실제로 둘을 합친다.

---

### 동작 과정
#### 1) `elem`의 대표(root) 찾기

```c
while (parent[i] >= 0)
	i = parent[i];
```

#### 2) `asso`의 대표(root) 찾기

```c
while (parent[j] >= 0)
	j = parent[j];
```

여기까지 끝나면

- `i` = `elem`이 속한 집합의 대표
- `j` = `asso`가 속한 집합의 대표

가 된다.

#### 3) 대표 비교
- `i == j` 이면 같은 집합
- `i != j` 이면 다른 집합

즉:

- 같으면 현재 edge를 넣으면 cycle 발생
- 다르면 현재 edge를 넣어도 cycle 없음

#### 4) 서로 다른 집합이면 union

```c
if (flag == UNION && i != j)
	union_set(i, j);
```

#### 5) 결과 반환

```c
return (i != j);
```

즉:

- 서로 다른 집합이면 `1`
- 같은 집합이면 `0`

을 반환한다.

---

## 16. `union_set()` : 두 집합 합치기

```c
void union_set(int elem, int asso) {
	parent[elem] = asso;
}
```

### 역할
`elem` 쪽 집합의 대표를 `asso` 밑에 붙여서 두 집합을 하나로 합친다.

예를 들어:

합치기 전:

```text
A    B
```

배열:

```c
parent[A] = -1;
parent[B] = -1;
```

`union_set(A, B)` 후:

```c
parent[A] = B;
parent[B] = -1;
```

즉 A는 이제 대표가 아니고, B가 대표가 된다.

### 주의
이 함수는 단순히 붙이기만 한다.

- rank 비교 없음
- size 비교 없음
- path compression 없음

즉 가장 단순한 형태의 union이다.

---

## 17. `visit()` : edge 채택 + 비용 누적

```c
void visit(int e) {
	printf("%c%c ", int2name(Edge[e].v1), int2name(Edge[e].v2));
	cost += Edge[e].weight;
}
```

### 역할
현재 edge를 MST에 채택했음을 출력하고,
그 edge의 weight를 총 비용에 더한다.

즉 Kruskal에서 `visit(val)`이 호출되었다는 것은,

> **이 edge는 cycle을 만들지 않아서 MST에 포함되었다**

는 뜻이다.

---

## 18. Kruskal 전체 알고리즘을 코드 흐름으로 다시 정리

아래는 현재 코드가 실제로 수행하는 흐름을 순서대로 적은 것이다.

### 1단계. 입력
`input_edge()`가 파일에서 모든 edge 정보를 읽어 `Edge[]`에 저장한다.

### 2단계. 집합 초기화
`find_init(V)`가 모든 정점을 독립된 집합으로 만든다.

### 3단계. heap 초기화
`pq_init()`가 우선순위 큐를 비운다.

### 4단계. 모든 edge를 heap에 넣음
`for (n = 0; n < E; n++) pq_insert(heap, n);`

즉 edge 번호 0부터 E-1까지를 heap에 넣어,
가장 작은 weight edge부터 꺼낼 수 있게 한다.

### 5단계. 가장 작은 edge부터 반복 검사
`while (!pq_empty())`

반복문 안에서:

#### (1) 가장 작은 edge 꺼냄
`val = pq_extract(heap)`

#### (2) 양 끝 정점이 서로 다른 집합인지 검사
`find_set(e[val].v1, e[val].v2, UNION)`

- 다르면: cycle 없음 → union 수행 → `1` 반환
- 같으면: cycle 발생 → `0` 반환

#### (3) cycle이 없으면 edge 선택
`visit(val)`

#### (4) 선택한 edge 수 증가
`n++`

#### (5) MST 완성되면 종료
`if (n == V - 1) break;`

---

## 19. 예시로 보는 동작 흐름

그래프가 다음과 같다고 하자.

```text
AB 4
AC 2
BC 1
BD 5
CD 3
```

정점은 A, B, C, D 이므로 `V = 4`.
MST는 edge를 총 `V-1 = 3`개 선택하면 된다.

### weight 순으로 edge를 보면
1. `BC(1)`
2. `AC(2)`
3. `CD(3)`
4. `AB(4)`
5. `BD(5)`

### 선택 과정
#### 1) `BC(1)`
- B와 C는 다른 집합
- 선택

현재 집합:
- `{B, C}`
- `{A}`
- `{D}`

#### 2) `AC(2)`
- A와 C는 다른 집합
- 선택

현재 집합:
- `{A, B, C}`
- `{D}`

#### 3) `CD(3)`
- C와 D는 다른 집합
- 선택

현재 집합:
- `{A, B, C, D}`

이제 edge를 3개 선택했으므로 종료.

MST edge는:
- `BC`
- `AC`
- `CD`

총 비용은 `1 + 2 + 3 = 6`

---

## 20. 이 코드에서 꼭 기억해야 할 핵심

### 핵심 1
heap에는 edge가 아니라 **edge 번호**가 들어간다.

### 핵심 2
heap 비교 기준은 `Edge[index].weight` 이다.

### 핵심 3
`find_set()`은 단순 find만 하는 게 아니라,
현재 코드에서는 **서로 다른 집합이면 union까지 수행**한다.

### 핵심 4
`visit()`이 호출되었다는 것은,
그 edge가 MST에 실제로 채택되었다는 뜻이다.

### 핵심 5
Kruskal은 결국 아래 3줄 반복이다.

```text
가장 가벼운 edge 꺼내기
cycle 검사
괜찮으면 선택
```

---

## 21. 함수별 역할 한눈에 보기

| 함수 | 역할 |
|---|---|
| `input_edge()` | 파일에서 edge 정보 읽어서 `Edge[]` 저장 |
| `kruskal()` | Kruskal 알고리즘 전체 실행 |
| `find_init()` | 모든 정점을 독립 집합으로 초기화 |
| `pq_init()` | heap 비우기 |
| `pq_insert()` | edge 번호를 heap에 삽입 |
| `upheap()` | 삽입 후 heap 정렬 유지 |
| `pq_extract()` | 가장 작은 weight edge 번호 추출 |
| `downheap()` | 추출 후 heap 정렬 유지 |
| `find_set()` | 두 정점이 같은 집합인지 검사하고 필요 시 union |
| `union_set()` | 두 집합을 하나로 합침 |
| `visit()` | 채택된 edge 출력 + 비용 누적 |

---

## 22. 최종 요약

현재 코드에서 Kruskal은 다음 순서로 동작한다.

1. edge 입력 받기
2. 정점들을 각자 독립된 집합으로 초기화
3. 모든 edge를 heap에 넣기
4. 가장 가벼운 edge부터 하나씩 꺼내기
5. 그 edge가 cycle을 만들지 않으면 선택
6. 집합을 합쳐 현재 연결 상태 반영
7. edge를 `V-1`개 고르면 종료
8. 누적된 비용이 최소 신장 트리의 총 비용이 됨

즉 이 코드는 **heap + union-find** 를 이용하여 Kruskal 알고리즘을 구현한 것이다.
