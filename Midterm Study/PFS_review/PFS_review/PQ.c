#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN (-INT_MAX)

typedef struct _node {
	int vertex;
	int weigth;
	struct _node *next;
}node;

FILE *fp;

node *G[MAX_NODE];
int check[MAX_NODE];
int parent[MAX_NODE];

int heap[MAX_NODE];
int nheap;		// current size of heap array

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjlist(node *g[], int *V, int *E);
void print_adjlist(node *g[], int V);
void visit(int i);

void upheap(int h[], int k);
//void downheap(int h[], int N, int k);
void downheap(int h[], int k);	// N은 nheap으로

void pq_init();
int pq_empty();
void print_heap(int h[]);
void print_tree(int parent[], int start, int n);
void print_cost(int V);

int pq_extract(int h[]);	// heap에서 가장 높은 우선순위(root) 추출
void adjust_heap(int h[], int n);
int pq_update(int h[], int v, int p);	// 정점 v를 새로운 priority p로 update
void PFS_adjlist(node *g[], int V);

/* entry point */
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

void input_adjlist(node *g[], int *V, int *E) {
	char vertex[3];
	int w;	// weight
	
	printf("Input Number of Nodes and Edges : ");
	fscanf(fp, "%d %d", V, E);

	/* Initialization */
	for (int i = 0; i < *V; i++)
		g[i] = NULL;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes and Weight -> ");
		fscanf(fp, "%s %d", vertex, &w);
		node *t;

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->weigth = w;
		t->next = g[x];
		g[x] = t;

		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->weigth = w;
		t->next = g[x];
		g[x] = t;
	}
}

void print_adjlist(node *g[], int V) {
	node *t;
	for (int i = 0; i < V; i++) {
		printf("\n%c : ", int2name(i));
		for (t = g[i]; t != NULL; t = t->next)
			printf("-> %c:%d ", int2name(t->vertex), t->weigth);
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
		// 오른쪽 자식도 있나?
		if (i + 1 <= nheap && check[h[i]] < check[h[i + 1]])
			i++;
		
		// terminate condition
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
	printf("\parent ");
	for (int i = 0; i < n; i++) {
		if (i == start)
			printf("  ");
		else
			printf("%c ", int2name(parent[i]));
	}
	printf("\n");
}

void print_cost(int V) {

}

int pq_extract(int h[]) {
	int v = h[1];
	h[v] = h[nheap--];
	downheap(h, 1);

	return v;
}

/*아래쪽 internal node부터 downheap을 하면, 먼저 작은 subtree들이 heap이 되고, 그걸 바탕으로 위쪽 큰 subtree들도 heap으로 만들 수 있다*/
void adjust_heap(int h[], int n) {
	for (int k = n / 2; k >= 1; k--)
		downheap(h, k);
}

int pq_update(int h[], int v, int p) {
	/* 정점 v를 가능하면 우선순위 p로 반영 */
	// case 1 : 처음 보는 경우
	if (check[v] == UNSEEN) {
		h[++nheap] = v;
		check[v] = p;
		upheap(h, nheap);
		return 1;
	}
	// case 2 : 이미 PQ에 들어가 있을 떄
	else {
		// case 2-1 : p가 더 좋네?
		if (check[v] < p) {
			check[v] = p;
			adjust_heap(h, nheap);
			return 1;
		}
		// case 2-2 : 지금 괜찮은데? -> 아무 변화 없음
		else
			return 0;
	}
}

void PFS_adjlist(node *g[], int V) {
	pq_init();
	for (int i = 1; i <= nheap; i++) {
		check[i] = UNSEEN;
		parent[i] = 0;
	}

}