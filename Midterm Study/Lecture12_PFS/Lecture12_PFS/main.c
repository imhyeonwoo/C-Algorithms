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

int *G[MAX_NODE];
int check[MAX_NODE];
int parent[MAX_NODE];
FILE *fp;

int nheap = 0;
int heap[MAX_NODE];

/* function prototypes */
/* basic utility */
int name2int(char c);//
char int2name(int i);//
void visit(int i);//
/* graph input/output */
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);//
void print_adjmatrix(int a[][MAX_NODE], int V);//
void input_adjlist(node *g[], int *V, int *E);//
void print_adjlist(node *g[], int V);//
void print_tree(int parent[], int start, int n);
void print_heap(int h[]);
void print_cost();
/* heap basic operations */
void upheap(int h[], int k);//
void downheap(int h[], int k);//
void adjust_heap(int h[], int n);
/* generic heap functions */
void insert(int *a, int *N, int v);//
int extract(int *a, int *N);//
void heap_sort(int *a, int N);//
/* priority queue functions */
void pq_init();//
int pq_empty();//
int pq_extract(int h[]);
int pq_update(int h[], int v, int p);
/* graph algorithm */
void PFS_adjlist(node *g[], int V);

/* main function */
int main(void) {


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
		printf("%c\n : ", int2name(i));
		for (node *t = g[i]; t != NULL; t = t->next) {
			printf("%3c", int2name(t->vertex));
		}
		printf("\n");
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void upheap(int h[], int k) {
	int v = h[k];

	while (check[h[k / 2]] <= check[v] && k / 2 > 0) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

void downheap(int h[], int k) {
	int v = h[k];

	while (k <= nheap / 2) {
		int i = k << 1;

		if (i < nheap && check[h[i]] < check[h[i + 1]])
			i++;

		if (check[v] >= check[h[i]])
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
	int v = a[1];
	a[1] = a[(*N)--];
	downheap(a, *N);

	return v;
}

void heap_sort(int *a, int N) {
	int hn = 0;
	for (int i = 0; i <= N; i++)
		insert(a, &hn, a[i]);

	for (int i = hn; i >= 1; i--)
		a[i] = extract(a, &hn);
}

int pq_empty() {
	return (nheap == 0);	// nheap : heap에 들어 있는 원소의 개수
}

int pq_extract(int h[]) {
	/* pq에서 가장 우선순위 높은 정점 꺼내기 */
	int v = h[1];
	h[1] = h[nheap--];	// extract 함수 떠올리기
	downheap(h, 1);

	return v;
}

void adjust_heap(int h[], int n) {
	/* heap 전체를 다시 heap 조건에 맞게 재정렬 -> ??? */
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

}

void PFS_adjlist(node *g[], int V) {

}