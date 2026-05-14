#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

typedef struct _head {
	int count;
	struct _head *next;
}head;

int GM[MAX_NODE][MAX_NODE];
node *GL[MAX_NODE];
head network[MAX_NODE];		// Store the Indegree for each node

int check[MAX_NODE];
int stack[MAX];
int top;

int order;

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

void DFS_recur_list(node *g[], int V, int i);
void DFS_adjlist(node *g[], int V);

int strong_recur(node *g[], int i);
void strong(node *g[], int V);

/* main function */
int main(void) {
	int V, E;
	//order = 0;		// strong 함수에서 초기화
	fp = fopen("graph_strong.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	DFS_adjlist(GL, V);
	strong(GL, V);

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
	printf("Graph -> Adjacency List\n");
	node *t;
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (t = a[i]; t != NULL; t = t->next)
			printf("%3c", int2name(t->vertex));
		printf("\n");
	}
}

void DFS_recur_list(node *g[], int V, int i) {
	node *t;
	check[i] = 1;
	visit(i);

	for (t = g[i]; t != NULL; t = t->next) {
		if (check[t->vertex] == 0)
			DFS_recur_list(g, V, t->vertex);
	}
}

void DFS_adjlist(node *g[], int V) {
	printf("\nDFS using AdjList (Recursive)\n");
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			DFS_recur_list(g, V, i);
		}
	}
	printf("\n");
}

int strong_recur(node *g[], int i) {
	int m, min, k, flag;
	node *t;
	
	check[i] = min = ++order;
	push(i);

	for (t = g[i]; t != NULL; t = t->next) {
		if (check[t->vertex] == 0)
			m = strong_recur(g, t->vertex);
		else
			m = check[t->vertex];

		if (m < min)
			min = m;
	}

	if (min == check[i]) {
		flag = 0;
		while ((k = pop()) != i) {
			printf("%c ", int2name(k));
			check[k] = MAX_NODE + 1;
			flag = 1;
		}
		if (flag)
			printf("%c\n", int2name(k));
	}

	return min;
}

void strong(node *g[], int V) {
	printf("\nStrongly Connected (Cycles)\n");
	order = 0;
	for (int i = 0; i < V; i++)
		check[i] = 0;
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			strong_recur(g, i);
	}
}