#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

int GM[MAX_NODE][MAX_NODE];
node *GL[MAX_NODE];

int stack[MAX];
int top;
int check[MAX_NODE];

int order;
int son_of_root;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void visit(int i);

void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);

int AP_recur(node *a[], int i);
void AP_search(node *a[], int V);

/* entry point */
int main(void) {
	int V, E;
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);
	DFS_adjlist(GL, V);
	AP_search(GL, V);

	return 0;
}

/* function definitions */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	printf("Input # of Nodes & Edges : ");
	scanf("%d %d", V, E);

	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);

		int x = name2int(vertex[0]);
		node *t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = a[x];
		a[x] = t;
		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->next = a[x];
		a[x] = t;
	}
}

void print_adjlist(node *a[], int V) {
	printf("\nGraph -> Adjacency List\n");
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (node *t = a[i]; t != NULL; t = t->next) {
			printf("%3c", int2name(t->vertex));
		}
		printf("\n");
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void DFS_recur_list(node *a[], int V, int i) {
	check[i] = 1;
	visit(i);

	for (node *t = a[i]; t != NULL; t = t->next) {
		if (check[t->vertex] == 0)
			DFS_recur_list(a, V, t->vertex);
	}
}

void DFS_adjlist(node *a[], int V) {
	printf("\nDFS using Adjacency List (Recursive)\n");
	int cnt = 0;

	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			++cnt;
			DFS_recur_list(a, V, i);
		}
	}
	printf("Number of Components : %d\n", cnt);
}

int AP_recur(node *a[], int i) {
	node *t;
	int min, m;
	check[i] = min = ++order;

	for (t = a[i]; t != NULL; t = t->next) {
		// root 노드의 자식 수 세기
		if (i == 0 && check[t->vertex] == 0)
			son_of_root++;

		// Tree Edge
		if (check[t->vertex] == 0) {
			m = AP_recur(a, t->vertex);

			if (m < min)
				min = m;

			// AP 여부 확인
			if (min >= check[i] && i != 0)
				printf("* %c %10d : %d\n", int2name(i), check[i], m);
			else
				printf("  %c %10d : %d\n", int2name(i), check[i], m);
		}
		// Non-tree Edge
		else {
			if (min > check[t->vertex])
				min = check[t->vertex];
		}
	}

	return min;
}

void AP_search(node *a[], int V) {
	for (int i = 0; i < V; i++)
		check[i] = 0;
	order = son_of_root = 0;

	AP_recur(a, 0);

	if (son_of_root > 1)
		printf("\n* ");
	else
		printf("\n  ");

	printf("%c son : %d\n", int2name(0), son_of_root);
}