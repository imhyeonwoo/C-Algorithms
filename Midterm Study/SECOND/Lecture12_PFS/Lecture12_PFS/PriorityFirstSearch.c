#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN -INT_MAX

typedef struct _node {
	int vertex;
	int weight;
	struct _node *next;
}node;

FILE *fp;
node *G[MAX_NODE];	// adjlist 형태의 Graph 저장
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
//void downheap(int h[], int N, int k);
void downheap(int h[], int k);

void pq_init();
int pq_empty();
int pq_extract(int h[]);
void adjust_heap(int h[], int n);
int pq_update(int h[], int v, int p);
void PFS_adjlist(node *g[], int V);

void print_heap(int h[]);
void print_tree(int parent[], int start, int n);
void print_cost(int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjlist(G, &V, &E);
	printf("\nOriginal Graph\n");
	print_adjlist(G, V);

	printf("\n\nVisit Order of Minimum Spanning Tree\n");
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
	node *t;
	for (int i = 0; i < V; i++) {
		printf("\n%c : ", int2name(i));
		for (t = g[i]; t != NULL; t = t->next)
			printf("-> %c:%d ", int2name(t->vertex), t->weight);
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void upheap(int h[], int k) {
	int v = h[k];
	while (check[h[k / 2]] < check[v] && k / 2 > 0) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

void downheap(int h[], int k) {
	int v = h[k];
	while (2 * k <= nheap) {
		int i = k << 1;
		if (check[h[i]] < check[h[i + 1]])
			i++;

		// terminate condition
		if (check[v] > check[h[i]])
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
	/* heap 배열에서 root 추출 */
	int v = h[1];
	h[1] = h[nheap--];
	downheap(h, 1);

	return v;
}

void adjust_heap(int h[], int n) {
	/* 모든 internal node에 대해서 downheap */
	for (int i = nheap / 2; i >= 1; i--)
		downheap(h, i);
}

int pq_update(int h[], int v, int p) {
	/* v노드의 우선순위를 가능하다면 p로 반영 */
	// case1 : 처음 보는 녀석
	if (check[v] == UNSEEN) {
		h[++nheap] = v;	// PQ에 삽입
		check[v] = p;	// v의 우선순위는 자연스럽게 p로
		upheap(h, nheap);
		return 1;
	}
	else {
		// case2 : PQ에 있음 + p가 현재 우선순위보다 높음
		if (check[v] < p) {
			check[v] = p;
			adjust_heap(h, nheap);
			return 1;
		}
		// case3 : PQ에 있음 + 현재 우선순위가 이미 더 높음
		else
			return 0;
	}
}

void PFS_adjlist(node *g[], int V) {
	pq_init();
	for (int i = 0; i < V; i++) {
		check[i] = UNSEEN;
		parent[i] = 0;
	}

	for (int i = 0; i < V; i++) {
		if (check[i] == UNSEEN) {
			parent[i] = -1;			// 각 connected components의 root의 부모는 -1로
			pq_update(heap, i, UNSEEN);

			while (!pq_empty()) {
				print_heap(heap);
				int v = pq_extract(heap);

				check[v] = -check[v];
				visit(v);

				for (node *t = g[v]; t != NULL; t = t->next) {
					if (check[t->vertex] < 0) { // UNSEEN or 이미 방문한 경우
						if (pq_update(heap, t->vertex, -t->weight))
							parent[t->vertex] = v;
					}
				}
			}
		}
	}
}

void print_heap(int h[]) {
	printf("\n");
	for (int i = 1; i <= nheap; i++)
		printf("%c:%d ", int2name(h[i]), check[h[i]]);
}
 
void print_tree(int parent[], int start, int n) {
	printf("\n  son  ");

	for (int i = 0; i < n; i++)
		printf("%c ", int2name(i));

	printf("\n--------------------------------\n");
	printf("parent ");
	for (int i = 0; i < n; i++) {
		if (parent[i] < 0)
			printf("- ");
		else
			printf("%c ", int2name(parent[i]));
	}
	printf("\n");
}
