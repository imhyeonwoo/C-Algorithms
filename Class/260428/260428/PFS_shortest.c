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
int edge_weight(node *g[], int u, int v);
void print_cost(node *g[], int parent[], int n);
FILE *open_graph_file(void);

/* entry point */
int main(void) {
	int V, E;
	fp = open_graph_file();
	if (fp == NULL) {
		fprintf(stderr, "Failed to open graph.txt\n");
		return 1;
	}

	input_adjlist(G, &V, &E);
	printf("Original Graph\n");
	print_adjlist(G, V);

	printf("Visit order of Minimum Spanning Tree\n");
	PFS_adjlist(G, V);
	print_tree(parent, 0, V);
	print_cost(G, parent, V);

	fclose(fp);

	return 0;
}

FILE *open_graph_file(void) {
	const char *paths[] = {
		"graph.txt",
		"260428\\graph.txt",
		"..\\..\\260428\\graph.txt"
	};

	for (int i = 0; i < (int)(sizeof(paths) / sizeof(paths[0])); i++) {
		FILE *candidate = fopen(paths[i], "rt");
		if (candidate != NULL)
			return candidate;
	}

	return NULL;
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

		/* terminate condition */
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
	/* 모든 internal node들에 대해서 정렬 */
	for (int i = n / 2; i >= 1; i--)
		downheap(h, i);
}

int pq_update(int h[], int v, int p) {
	/* heap 배열 안의 v 노드의 우선순위를 가능하면 p로 반영 */
	// case1 : 아직 PQ에 들어가본적 없는 애
	if (check[v] == UNSEEN) {
		h[++nheap] = v;
		check[v] = p;
		upheap(h, nheap);
		return 1;
	}
	// case2 : 이미 PQ에 있는 경우
	else {
		// case2-1 : 확정 방문 x 경우
		if (check[v] < p) {
			check[v] = p;
			adjust_heap(h, nheap);
			return 1;
		}
		// case2-2 : 이미 좋아
		else
			return 0;
	}
}

void print_heap(int h[]) {
	printf("\n");
	for (int i = 1; i <= nheap; i++)
		printf("%c:%d ", int2name(h[i]), check[h[i]]);
}

void PFS_adjlist(node *g[], int V) {
	/* 초기화 */
	pq_init();
	for (int i = 0; i <= V; i++) {
		check[i] = UNSEEN;
		parent[i] = 0;
	}

	for (int i = 0; i < V; i++) {
		if (check[i] == UNSEEN) {			// connected component의 root
			parent[i] = -1;		// root의 부모는 -1로 설정
			pq_update(heap, i, 0);

			while (!pq_empty()) {
				print_heap(heap);			// 현재 heap 상태 출력
				int v = pq_extract(heap);	// heap의 root 추출

				check[v] = -check[v];		// 방문 확정된 애는 양수로 바꿔줌 (213번줄에서 -t->weight로 음수로 들어옴)
				visit(v);					// 방문 확정

				/* 현재 정점 v에 인접한 정점들을 조사해서 앞으로 방문할 후보들(PQ)을 갱신 */
				for (node *t = g[v]; t != NULL; t = t->next) {
					if (check[t->vertex] < 0)	// 방문 확정 안된 애들
						if (pq_update(heap, t->vertex, -t->weight-check[v]))
							parent[t->vertex] = v;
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

int edge_weight(node *g[], int u, int v) {
	for (node *t = g[u]; t != NULL; t = t->next) {
		if (t->vertex == v)
			return t->weight;
	}

	return -1;
}

void print_cost(node *g[], int parent[], int n) {
	int total = 0;

	printf("\nTree edges\n");
	for (int i = 0; i < n; i++) {
		if (parent[i] < 0)
			continue;

		int weight = edge_weight(g, i, parent[i]);
		if (weight < 0) {
			printf("%c-%c : not found\n", int2name(parent[i]), int2name(i));
			continue;
		}

		total += weight;
		printf("%c-%c : %d\n", int2name(parent[i]), int2name(i), weight);
	}

	printf("Total cost: %d\n", total);
}
