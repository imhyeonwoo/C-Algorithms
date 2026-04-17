#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN (-INT_MAX)	/*
							- check == UNSEEN : 아직 한 번도 PQ에 안 들어감
							- check < 0 : Queue에 있지만 UNSEEN은 아님
							- check > 0 : 확정 방문
							*/
typedef struct _node {
	int vertex;
	int weight;
	struct _node *next;
}node;

node *G[MAX_NODE];		// Graph 전체를 AdjList에 저장
int check[MAX_NODE];	// 방문 여부 + Priority
int parent[MAX_NODE];	// 트리 구조 저장
FILE *fp;

int heap[MAX_NODE];		// 정점 "번호" 저장
int nheap = 0;			// 현재 Heap(Priority Queue) 크기

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjlist(node *g[], int *V, int *E);
void print_adjlist(node *g[], int V);
void visit(int i);

void upheap(int h[], int k);
void downheap(int h[], int N, int k);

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
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjlist(G, &V, &E);
	printf("\n\nOriginal Graph\n");
	print_adjlist(G, V);

	printf("\n\nVisit Order of Minimum Spanning Tree\n");
	PFS_adjlist(G, V);
	print_tree(parent, 0, V);

	printf("\n\nMinimun Cost\n");
	print_cost(V);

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

	printf("Input Number of Nodes & Edges : ");
	fscanf(fp, "%d %d", V, E);

	/* Graph Initialization */
	for (int i = 0; i < *V; i++)
		g[i] = NULL;
	
	for (int i = 0; i < *E; i++) {
		//printf("Input Two Nodes consist of Edge and Weight -> ");
		fscanf(fp, "%s %d", vertex, &w);

		int x = name2int(vertex[0]);
		node *t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = g[x];
		t->weight = w;		/* 추가 */
		g[x] = t;

		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->next = g[x];
		t->weight = w;		/* 추가 */
		g[x] = t;
	}
}

void print_adjlist(node *g[], int V) {
	//printf("\nGraph -> Adjacency List [HEAD : -> NODE:WEIGHT]\n");
	for (int i = 0; i < V; i++) {
		printf("\n%c : ", int2name(i));
		for (node *t = g[i]; t != NULL; t = t->next)
			printf("-> %c:%d ", int2name(t->vertex), t->weight);
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void upheap(int h[], int k) {
	int v = h[k];	// 올려보낼 애

	while (check[h[k / 2]] <= check[v] && k / 2 > 0) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

void downheap(int h[], int N, int k) {
	int v = h[k];

	/* internal node인 동안 */
	while (k <= N / 2) {
		int i = k << 1;
		if (i < N && check[h[i]] < check[h[i + 1]])		// 노드 자체 비교 x -> 노드 우선순위 비교 o
			i++;

		/* terminate condition */
		if (check[v] >= check[h[i]])
			break;
		
		h[k] = h[i];	// 자식에게 자리 양보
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
	// heap 배열에는 정점의 번호가 담겨있음
	//printf("\nHeap Array [NODE:PRIORITY]\n");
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

//void print_cost(int V) {
//	printf("\nVertex  Status   Cost\n");
//	printf("----------------------\n");
//
//	for (int i = 0; i < V; i++) {
//		printf("%c      ", int2name(i));
//
//		if (check[i] == UNSEEN)
//			printf("UNSEEN   -\n");
//		else if (check[i] < 0)
//			printf("FRINGE   %d\n", -check[i]);
//		else
//			printf("TREE     %d\n", check[i]);
//	}
//}
void print_cost(int V) {
	printf("Vertex  Status   Cost\n");
	printf("----------------------\n");

	for (int i = 0; i < V; i++) {
		printf("%c      ", int2name(i));

		if (parent[i] == -1) {
			printf("ROOT     0\n");
		}
		else if (check[i] == UNSEEN) {
			printf("UNSEEN   -\n");
		}
		else if (check[i] < 0) {
			printf("FRINGE   %d\n", -check[i]);
		}
		else {
			printf("TREE     %d\n", check[i]);
		}
	}
}

int pq_extract(int h[]) {
	int v = h[1];
	h[1] = h[nheap--];
	downheap(h, nheap, 1);

	return v;
}

void adjust_heap(int h[], int n) {
	for (int k = n / 2; k >= 1; k--)
		downheap(h, nheap, k);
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
			parent[i] = -1;		// 시작 정점 = root -> parent = -1로 설정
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