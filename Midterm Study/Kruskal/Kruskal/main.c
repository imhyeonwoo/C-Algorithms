#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN (-INT_MAX)

/* flag for find_set() */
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

node *G[MAX_NODE];		// for stroing the graph
int check[MAX_NODE];	// for storing the weigth
int parent[MAX_NODE];	// 현재 정점들이 어떤 집합으로 묶여 있는지 관리
int heap[MAX_NODE];		// Priority Queue 역할을 하는 Heap 배열 -> "edge 번호" 저장
edge Edge[MAX_NODE];	// 모든 edge 정보 저장
FILE *fp;

int nheap = 0;			// # of elements in the heap
int cost = 0;			// MST edge들의 총 가중치 누적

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

/* funciton definitions */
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

/* upheap, downheap 살짝 modified 
  1. heap에는 edge 자체가 아니라 edge 번호가 들어가고
  2. Kruskal은 최소 weight edge 우선이라서 min-heap 방향으로 비교해야 하기 때문
*/
void upheap(int h[], int k) {
	int v = h[k];

	// 부모 edge인 Edge[h[k/2]]의 weigth가 더 크면 부모 끌어내리기
	// weight는 작을수록 좋다!! (비용이라 생각하면됨)
	while (k > 1 && Edge[h[k / 2]].weight > Edge[v].weight) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

void downheap(int h[], int k) {
	int v = h[k];

	while (2 * k <= nheap) {
		int i = k << 1;
		if (i + 1 <= nheap && Edge[h[i + 1]].weight < Edge[h[i]].weight)
			i++;

		if (Edge[v].weight <= Edge[h[i]].weight)
			break;	// 지금 내 비용이 더 작으면 stop

		h[k] = h[i];
		k = i;
	}
	h[k] = v;
}

void pq_insert(int h[], int v) {
	// heap 배열에 v를 맨 마지막에 집어넣기
	h[++nheap] = v;
	upheap(h, nheap);
}

int pq_extract(int h[]) {
	// heap 배열의 root 값 추출하기
	int v = h[1];
	h[1] = h[nheap--];
	downheap(h, 1);

	return v;
}

void input_edge(edge e[], int *V, int *E) {
	/* 파일에서 edge들을 읽어서 Edge[] 배열에 저장 */
	char vertex[3];
	int w;
	printf("Input Number of Nodes and Edges\n");
	fscanf(fp, "%d %d", V, E);

	printf("Input Two Nodes consisting of Edge and its Weight -> ");
	for(int i = 0; i < *E; i++){
		fscanf(fp, "%2s %d", vertex, &w);

		vertex[2] = NULL;	// unnecessary

		// edge 배열 e의 각 원소(간선 정보)를 채움
		e[i].v1 = name2int(vertex[0]);
		e[i].v2 = name2int(vertex[1]);
		e[i].weight = w;
	}
}

void find_init(int elem) {
	/* Union-Find 초기화: 모든 정점을 서로 독립된 집합으로 만든다 */
	for (int i = 0; i < elem; i++)
		parent[i] = -1;   // 처음에는 모든 정점이 자기 집합의 root
}

/* 기본적인 Union-Find Algorithm
   - 이미 같은 집합(root가 같은)인 두 정점을 다시 edge로 연결하면 cycle이 생기므로 선택하면 안 된다.
   - Find는 어떤 원소가 속한 집합의 대표 원소(root)를 찾는 연산이다.
   - Spanning tree는 모든 정점을 연결해야 하므로, root가 다른 두 집합은 union하여 연결한다.
*/
void union_set(int elem, int asso) {
	/* 두 집합 합치기 : elem 쪽 집합의 대표를 asso 밑에 붙여서 두 집합을 하나로 */
	parent[elem] = asso;
}

int find_set(int elem, int asso, int flag) {
	/* 두 정점의 root를 찾고 같은 집합인지 비교 -> (필요하면) union 호출 */
	int i = elem, j = asso;

	// elem의 대표(root) 찾기
	while (parent[i] >= 0)
		i = parent[i];		// 끝나면 i = elem이 속한 집합의 대표
	// asso의 대표(root) 찾기
	while (parent[j] >= 0)
		j = parent[j];		// 끝나면 j = asso이 속한 집합의 대표

	/* i == j : 같은 집합, i != j : 다른 집합 */
	if (flag == UNION && i != j)	// flag == ONLY_FIND : 검사만, flag == UNION : 검사 + (필요하면) union까지
		union_set(i, j);

	return (i != j);
}

void visit(int e) {
	/* edge 채택 + 비용(cost) 누적 */
	printf("%c%c ", int2name(Edge[e].v1), int2name(Edge[e].v2));

	cost += Edge[e].weight;
}

void kruskal(edge e[], int V, int E) {
	int n = 0;		// edge 개수 count 변수

	/* Initialization */
	find_init(V);	// 모든 정점을 독립된 집합으로 초기화
	pq_init();		// 힙 초기화

	/* 모든 edge 번호 heap에 넣기 */
	for (int i = 0; i < E; i++)
		pq_insert(heap, i);

	while (!pq_empty()) {
		int val = pq_extract(heap);		// 가장 작은 weight edge부터 꺼내기 (pq_extract은 heap의 root 추출)
		
		if (find_set(e[val].v1, e[val].v2, UNION)) {	// 현재 edge 양끝의 두 정점의 root를 찾아보고, 서로 다르면 union까지 해라
			visit(val);
			n++;		// 채택한 edge수 증가
		}

		/* terminate condition */
		if (n == V - 1)
			break;
	}
}