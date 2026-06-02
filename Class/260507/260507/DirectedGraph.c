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
void visit(int i);

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int g[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void DFS_directed(node *a[], int V);
void warshall_matrix(int a[][MAX_NODE], int V);
void warshall_list(node *a[], int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	DFS_directed(GL, V);

	//printf("Original Graph (Adjacency Matrix)\n");
	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);

	//printf("\nWarshall Algorithm using Adjmatrix\n");
	//warshall_matrix(GM, V);
	//print_adjmatrix(GM, V);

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
	else {
		stack[++top] = t;
	}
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
	//printf("Visit %c\n", int2name(i));
	printf("%c ", int2name(i));
}

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	//printf("Input # of Nodes and Edges : ");
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			g[i][j] = 0;
	}

	for (int i = 0; i < *V; i++)
		g[i][i] = 1;

	for (int i = 0; i < *E; i++) {
		//printf("Input Two Nodes consisting of Edge -> ");
		fscanf(fp, "%2s", vertex);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);

		g[x][y] = 1;
	}
}

void print_adjmatrix(int g[][MAX_NODE], int V) {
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

	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%s", vertex);
		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = a[x];
		a[x] = t;
	}
}

void print_adjlist(node *a[], int V) {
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
	printf("\nStarting Node | Reachable Nodes\n");
	for (int i = 0; i < V; i++) {
		for (int j = 0; j < V; j++) { 
			check[j] = 0;
		}

		push(i);
		check[i] = 1;
		printf("\n%7c         ", int2name(i));
		while (!stack_empty()) {
			int v = pop();
			visit(v);
			for (t = a[v]; t != NULL; t = t->next) {
				if (check[t->vertex] == 0) {
					push(t->vertex);
					check[t->vertex] = 1;
				}
			}
		}
	}
}

/* Warshall Algorithm
- If G[x][y] and G[y][z] are 1
- then G[x][z] can be set to 1
*/

void warshall(int a[][MAX_NODE], int V) {
	int x, y, k;

	for (y = 0; y < V; y++) {          // y: 중간 경유 정점
		for (x = 0; x < V; x++) {      // x: 출발 정점
			for (k = 0; k < V; k++) {  // k: 도착 정점
				if (a[x][y] == 1 && a[y][k] == 1)
					a[x][k] = 1;
			}
		}
	}
}

// List 버전의 warshall도 만들어보기
//void warshall_list(node *a[], int V) {
//	int x, y, k;
//	node *t;
//	for (x = 0; x < V; x++) {
//
//	}
//}