#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN (-INT_MAX)

typedef struct _node {
	int vertex;
	int weight;
	struct _node *next;
}node;

FILE *fp;
node *G[MAX_NODE];
int check[MAX_NODE];
int parent[MAX_NODE];

int heap[MAX_NODE];
int nheap;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjlist(node *g[], int *V, int *E);
void print_adjlist(node *g[], int V);
void visit(int i);

void upheap(int h[], int k);
void downheap(int h[], int k);

void pq_init();
int pq_empty();
int pq_extract(int h[]);
void adjust_heap(int h[], int n);
int pq_update(int h[], int v, int p);
void print_heap(int h[]);
void PFS_adjlist(node *g[], int V);
void print_tree(int parent[], int start, int n);

/* entry point */
int main(void) {
	int V, E;
	fp = fopen("graph1.txt", "rt");

	input_adjlist(G, &V, &E);
	printf("Original Graph\n");
	print_adjlist(G, V);

	printf("Visit order of Minimum Spanning Tree\n");
	PFS_adjlist(G, V);
	print_tree(parent, 0, V);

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

void input_adjlist(node *g[], int *V, int *E) {
	char vertex[3];
	int w;
	node *t;

	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++)
		g[i] = NULL;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s %d", vertex, &w);

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->weight = w;
		t->next = g[x];
		g[x] = t;

		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->weight = w;
		t->next = g[x];
		g[x] = t;
	}
}

void print_adjlist(node *g[], int V) {
	for (int i = 0; i < V; i++) {
		printf("%c : ", int2name(i));
		for (node *t = g[i]; t != NULL; t = t->next)
			printf("-> %c:%d ", int2name(t->vertex), t->weight);
		printf("\n");
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void upheap(int h[], int k) {
	int v = h[k];
	//while (k / 2 > 0 && h[k / 2] < h[k]) {
	//	h[k] = h[k / 2];
	//	k /= 2;
	//}
	while (k / 2 > 0 && check[h[k / 2]] < check[v]) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

void downheap(int h[], int k) {
	int v = h[k];
	while (2 * k <= nheap) {
		int i = k << 1;
		if (i + 1 <= nheap && check[h[i]] < check[h[i + 1]])
			i++;

		if (check[v] >= check[h[i]])
			break;

		h[k] = h[i];
		k = i;
	}
	h[k] = v;
}

void pq_init() {
	nheap = 0;
}

int pq_empty() {
	return (nheap == 0);
}

int pq_extract(int h[]) {
	int v = h[1];
	h[1] = h[nheap--];
	downheap(h, 1);

	return v;
}

void adjust_heap(int h[], int n) {
	for (int i = n / 2; i >= 1; i--)
		downheap(h, i);
}	// -> 전역 정렬까지는 안됨 -> PFS에서는 root 추출이 핵심이지 정렬이 목적이 아님!!

int pq_update(int h[], int v, int p) {
	// case1 : 처음인 경우
	if (check[v] == UNSEEN) {
		h[++nheap] = v;
		check[v] = p;
		upheap(h, nheap);
		return 1;
	}
	else {
		// case2 : PQ에는 있지만 p가 더 좋네?
		if (check[v] < p) {
			check[v] = p;
			adjust_heap(h, nheap);
			return 1;
		}
		// case3 : 어쩌라고??
		else
			return 0;
	}
}

void print_heap(int h[]) {
	for (int i = 1; i <= nheap; i++)
		printf("%c:%d ", int2name(h[i]), check[h[i]]);
}

void PFS_adjlist(node *g[], int V) {
	// 초기화
	pq_init();
	for (int i = 0; i < V; i++) {
		check[i] = UNSEEN;
		parent[i] = 0;
	}

	/*
	1. 아직 방문 안한 애 시작점
	2. PQ에 삽입
	while(!PQ Empty)
		3. heap에서 우선순위 가장 높은 애 추출
		4. 그 정점 방문 확정
		5. 그 정점 인접 정점 조사
			- 이때 heap 다시 정렬됨
		6. 더 좋은 연결이면 우선순위 갱신
			- parent도 갱신되면 갱신
	*/
	for (int i = 0; i < V; i++) {
		if (check[i] == UNSEEN) {
			parent[i] = -1;
			pq_update(heap, i, UNSEEN);

			while (!pq_empty()) {
				print_heap(heap);
				int v = pq_extract(heap);
				check[v] = -check[v];
				visit(v);

				for (node *t = g[v]; t != NULL; t = t->next) {
					if (check[t->vertex] < 0) {
						if (pq_update(heap, t->vertex, -t->weight))
							parent[t->vertex] = v;
					}
				}
			}
		}
	}
}

void print_tree(int parent[], int start, int n) {
	printf("\n   son  ");

	for (int i = 0; i < n; i++)
		printf("%c ", int2name(i));

	printf("\n------------------------------------\n");
	printf("parent ");
	for (int i = 0; i < n; i++) {
		if (parent[i] < 0)
			printf("-  ");
		else
			printf("%c ", int2name(parent[i]));
	}
	printf("\n");
}