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

int check[MAX_NODE];
int stack[MAX];
int top;

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void init_stack();
int stack_empty();
void push(int t);
int pop();

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int g[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void DFS_directed(node *a[], int V);
void warshall(int a[][MAX_NODE], int V);
void warshall_reachability(int a[][MAX_NODE], int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	//input_adjlist(GL, &V, &E);
	//print_adjlist(GL, V);
	//DFS_directed(GL, V);

	input_adjmatrix(GM, &V, &E);
	printf("Original Graph\n");
	print_adjmatrix(GM, V);

	printf("\nWarshall Algorithm\n");
	warshall(GM, V);
	print_adjmatrix(GM, V);
	warshall_reachability(GM, V);

	return 0;
}

/* function definitions */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void init_stack() {
	top = -1;
}

int stack_empty() {
	return (top == -1);
}

void push(int t) {
	if (top >= MAX - 1) {
		printf("Stack Overflow!!!\n");
		return;
	}
	else
		stack[++top] = t;
}

int pop() {
	if (top < 0) {
		printf("Stack Underflow!!!\n");
		return;
	}
	else
		return stack[top--];
}

void visit(int i) {
	printf("%c ", int2name(i));
}

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E) {
	char vertex[3];

	fscanf(fp, "%d %d", V, E);

	// initialization
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			g[i][j] = 0;
	}

	for (int i = 0; i < *V; i++)
		//g[i][i] = 0;
		g[i][i] = 1;		// for warshall

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s", vertex);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		g[x][y] = 1;
	}
}

void print_adjmatrix(int g[][MAX_NODE], int V) {
	//printf("Graph -> Adjacency Matrix\n");
	printf(" ");
	for (int i = 0; i < V; i++)
		printf("%3c", int2name(i));
	printf("\n");

	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (int j = 0; j < V; j++)
			printf("%3d", g[i][j]);
		printf("\n");
	}
}

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	fscanf(fp, "%d %d", V, E);

	// initialization
	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s", vertex);
		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = a[x];
		a[x] = t;
	}
}

void print_adjlist(node *a[], int V) {
	printf("Graph -> Adjacency List\n");
	node *t;
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (t = a[i]; t != NULL; t = t->next)
			printf("%3c", int2name(t->vertex));
		printf("\n");
	}
}

void DFS_directed(node *a[], int V) {
	node *t;
	
	init_stack();
	printf("\nStarting Node | Reachable Nodes");

	for (int i = 0; i < V; i++) {	// 모든 노드에 대해서 DFS 수행
		for (int j = 0; j < V; j++)
			check[j] = 0;

		push(i);
		check[i] = 1;
		printf("\n%7c         ", int2name(i));

		while (!stack_empty()) {
			int v = pop();
			printf("%c ", int2name(v));
			for (t = a[v]; t; t = t->next) {
				if (check[t->vertex] == 0) {
					push(t->vertex);
					check[t->vertex] = 1;
				}
			}
		}
	}
}

void warshall(int a[][MAX_NODE], int V) {
	int x, y, z;
	
	for (y = 0; y < V; y++) {
		for (x = 0; x < V; x++) {
			for (z = 0; z < V; z++)
				if (a[x][y] == 1 && a[y][z] == 1)
					a[x][z] = 1;
		}
	}
}

void warshall_reachability(int a[][MAX_NODE], int V) {
	printf("\nStarting Node | Reachable Nodes");

	for (int i = 0; i < V; i++) {
		printf("\n%7c         ", int2name(i));
		for (int j = 0; j < V; j++) {
			if (a[i][j] == 1)
				printf("%c ", int2name(j));
		}
	}
}