#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN -INT_MAX

#define UNION 1
#define ONLY_FIND 0

typedef struct _node {
	int vertex;
	int weight;
	struct _node *next;
}node;

typedef struct _edge {
	int v1, v2;
	int weight;
}edge;

FILE *fp;
node *G[MAX_NODE];		// AdjList 저장
int check[MAX_NODE];	// weight 저장
int parent[MAX_NODE];
int heap[MAX_NODE];

edge Edge[MAX_NODE];

int nheap = 0;
int cost = 0;

/* function prototypes */
int name2int(char c);
char int2name(int i);

void pq_init();
int pq_empty();
void upheap(int h[], int k);
void downheap(int h[], int k);
void pq_insert(int h[], int v);
int pq_extract(int h[]);

void input_edge(edge e[], int *V, int *E);

void find_init(int elem);
void union_set(int elem, int asso);
int find_set(int elem, int asso, int flag);
void visit(int e);

void kruskal(edge e[], int V, int E);

/* main function */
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

/* function definitions */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void pq_init() {
	nheap = 0;
}

int pq_empty() {
	return (nheap == 0);
}

/* Kruskal Algorithm 
- heap에는 egde가 아닌 egde의 번호가 들어감
- Kruskal은 최소 weight edge 우선 -> 여태와 반대로 min-heap임!!
	- weight가 "작은게" 좋은거다 라고 생각
*/
void upheap(int h[], int k) {
	int v = h[k];	// h[] : Edge 번호 저장
	
	while (k / 2 > 0 && Edge[h[k / 2]].weight > Edge[v].weight) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

void downheap(int h[], int k) {
	int v = h[k];

	while (2 * k <= nheap) {
		int i = k << 1;
		if (i + 1 <= nheap && Edge[h[i]].weight > Edge[h[i + 1]].weight)
			i++;

		// terminate condition
		if (Edge[v].weight < Edge[h[i]].weight)
			break;

		h[k] = h[i];
		k = i;
	}
	h[k] = v;
}

void pq_insert(int h[], int v) {
	h[++nheap] = v;
	upheap(h, nheap);
}

int pq_extract(int h[]) {
	int v = h[1];
	h[1] = h[nheap--];
	downheap(h, 1);

	return v;
}

void input_edge(edge e[], int *V, int *E) {
	/* VertexVertex Weight 형식으로 저장된 입력 -> Edge 배열(e[])에 저장 */
	char vertex[3];
	int w;
	printf("Input Number of Nodes and Edges\n");
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *E; i++) {
		//printf("Input Two Nodes consisting of Edge and its Weight -> ");
		fscanf(fp, "%2s %d", vertex, &w);

		/* edge 타입의 배열 e[]의 각 원소 채우기 */
		e[i].v1 = name2int(vertex[0]);
		e[i].v2 = name2int(vertex[1]);
		e[i].weight = w;
	}
}

/*	< Union-Find Algorithm >
- 이미 같은 집합(즉, root가 같은)인 두 정점을 다시 edge로 연결하면 cycle이 생김
- Find : 어떤 원소가 속한 집합의 "대표 원소(root)를 찾기"
- Union : Spanning Tree는 모든 정점이 연결되어 있어야함 -> "root가 다른" 두 집합을 하나로 합치기
*/

void find_init(int elem) {
	/* Union-Find 초기화 : 모든 정점을 처음에 각각 독립된 집합으로 만들기 */
	for (int i = 0; i < elem; i++)
		parent[i] = -1;		// 이전에 root의 부모는 -1로 하기로 했었음
}

void union_set(int elem, int asso) {
	/* elem이 속한 root를 asso가 속한 root에 붙여버리기 : 아래 find_set 함수랑 같이 봐야함 */
	parent[elem] = asso;
}

int find_set(int elem, int asso, int flag) {
	/* 두 정점의 root를 찾고 같은 집합인지 비교 -> 필요하면 flag 설정해서 union 호출 */
	int i = elem, j = asso;

	// elem이 속한 집합의 root 찾기
	while (parent[i] >= 0)
		i = parent[i];
	// asso가 속한 집합의 root 찾기
	while (parent[j] >= 0)
		j = parent[j];
							// i, j 각각이 elem과 asso가 속한 집합의 root임
	/* i==j : 같은 집합, i!=j : 다른 집합 */
	if (flag == UNION && i != j)	// flag는 호출 시 사용자가 정하기
		union_set(i, j);

	return (i != j);
}

void visit(int e) {
	printf("%c%c ", int2name(Edge[e].v1), int2name(Edge[e].v2));
	cost += Edge[e].weight;
}

void kruskal(edge e[], int V, int E) {
	int n = 0;

	// Initialization
	find_init(V);	// 각 노드 독립된 집합으로
	pq_init();

	// 모든 edge(총 E개) 번호 heap construction
	for (n = 0; n < E; n++)
		pq_insert(heap, n);
	//for (int i = 0; i < E; i++)
	//	pq_insert(heap, i);

	n = 0;		// edge 개수 카운팅 -> (V-1)개 되면 종료해야해서
	while (!pq_empty()) {
		int val = pq_extract(heap);	// 가장 "작은" weight edge부터

		if (find_set(e[val].v1, e[val].v2, UNION)) {
			//현재 edge의 양끝 정점들의 각각의 root 찾아보고 다르면 union까지 해라
			/* e[val].v1과 e[val].v2가 서로 다른 집합이면 이 edge를 넣어도 cycle 안 생김 */
			visit(val);
			n++;
		}

		if (n == V - 1)
			break;
	}
}