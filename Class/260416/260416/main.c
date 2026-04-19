#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN (-INT_MAX)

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
int parent[MAX_NODE];	// for preserving the tree structures
int heap[MAX_NODE];
edge Edge[MAX_NODE];
FILE *fp;

int nheap = 0;			// # of elements in the heap
int cost = 0;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *g[], int *V, int *E);
void print_adjlist(node *g[], int V);
void visit(int e);

//void upheap(int h[], int k);
//void downheap(int h[], int k);
void upheap(edge e[], int k);
void downheap(edge e[], int k);
void insert(int *a, int *N, int v);
int extract(int *a, int *N);
void heap_sort(int *a, int N);

int pq_empty();
void pq_insert(int h[], int v);
int pq_extract(int h[]);
void adjust_heap(int h[], int n);

void print_heap(int h[]);
void print_tree(int parent[], int start, int n);
void print_cost();

void pq_init();
int pq_update(int h[], int v, int p);
void PFS_adjlist(node *g[], int V);

void union_set(int elem, int asso);
int find_set(int elem, int asso, int flag);
void find_init(int elem);
void kruskal(edge e[], int V, int E);
void input_edge(edge e[], int *V, int *E);

/* entry point */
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

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			a[i][j] = 0;
		}
	}

	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%s", vertex);

		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	for (int i = 0; i < V; i++)
		printf("%3c", int2name(i));

	printf("\n");

	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (int j = 0; j < V; j++) {
			printf("%3d", a[i][j]);
		}
		printf("\n");
	}
}

void input_adjlist(node *g[], int *V, int *E) {
	int w;
	char vertex[3];
	node *t;
	printf("Input Number of Nodes & Edges : ");
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++)
		g[i] = NULL;
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of edge and weigth -> ");
		fscanf(fp, "%s %d", vertex, &w);

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->weight = w;
		t->next = g[x];
		g[x] = t;

		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->next = g[x];
		t->weight = w;
		g[x] = t;
	}
}

void print_adjlist(node *g[], int V) {
	for (int i = 0; i < V; i++) {
		printf("\n%c : ", int2name(i));
		for (node *t = g[i]; t != NULL; t = t->next) {
			printf("-> %c:%d ", int2name(t->vertex), t->weight);
		}
	}
}

void visit(int e) {
	printf("%c%c ", int2name(Edge[e].v1), int2name(Edge[e].v2));
	cost += Edge[e].weight;
}

/* Modified */
void upheap(int h[], int k) {
	int v = h[k];

	while (k > 1 && Edge[h[k / 2]].weight > Edge[v].weight) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

/* Modified */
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

void insert(int *a, int *N, int v) {
	a[++(*N)] = v;
	upheap(a, *N);
}

int extract(int *a, int *N) {
	int v = a[1];	// root = max heap에서 가장 큰 값, 반환용
	a[1] = a[(*N)--];
	downheap(a, 1);

	return v;
}

void heap_sort(int *a, int N) {
	int hn = 0;
	for (int i = 1; i <= N; i++)
		insert(a, &hn, a[i]);

	for (int i = hn; i >= 1;i--)
		a[i] = extract(a, &hn);
}

int pq_empty() {
	if (nheap == 0)
		return 1;
	return 0;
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

void adjust_heap(int h[], int n) {
	for (int k = n / 2; k >= 1; k--)
		downheap(h, k);
}

void print_heap(int h[]) {
	printf("\n");
	for (int i = 1; i <= nheap; i++)
		printf("%c:%d ", int2name(h[i]), check[h[i]]);
}

void print_tree(int parent[], int start, int n) {
	printf(" son   ");

	for (int i = 0; i < n; i++)
		printf("%c ", int2name(i));
	printf("\n--------------------------------\n");
	printf("parent  ");

	for (int i = 0; i < n; i++) {
		if (i == start)
			printf(" ");
		else
			printf("%c ", int2name(parent[i]));
	}
}

void pq_init() {
	nheap = 0;
}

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
			adjust_heap(h, nheap);
			return 1;
		}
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
			parent[i] = -1;
			pq_update(heap, i, UNSEEN);

			while (!pq_empty()) {
				print_heap(heap);
				i = pq_extract(heap);

				check[i] = -check[i];
				visit(i);

				for (node *t = g[i]; t != NULL; t = t->next) {
					if (check[t->vertex] < 0) {
						if (pq_update(heap, t->vertex, -t->weight))
							parent[t->vertex] = i;
					}
				}
			}
		}
	}
}

void union_set(int elem, int asso) {
	parent[elem] = asso;
}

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

void find_init(int elem) {
	for (int i = 0; i < elem; i++)
		parent[i] = -1;
}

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