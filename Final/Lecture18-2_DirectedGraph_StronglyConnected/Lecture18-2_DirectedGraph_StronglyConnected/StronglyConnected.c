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

node *GL[MAX_NODE];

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

void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

int strong_recur(node *g[], int i);
void strong(node *g[], int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph_strong.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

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

int strong_recur(node *g[], int i) {
	int m, min, k, flag;
	node *t;

	check[i] = min = ++order;

	push(i);

	for (t = g[i]; t; t = t->next) {
		if (check[t->vertex] == 0)			// 아직 방문x 노드 경우
			m = strong_recur(g, t->vertex);
		else								// 이미 방문o 노드 경우
			m = check[t->vertex];

		if (m < min)	// 현재 노드 i에 도달 가능한 가장 작은 방문 번호 갱신
			min = m;
	}

	if (min == check[i]) {	// SCC 확정 조건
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
	printf("\nStrongly Connected Components (Cycles)\n");

	order = 0;
	init_stack();

	// initialization
	for (int i = 0; i < V; i++)
		check[i] = 0;

	// 모든 노드에 대해서 DFS
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			strong_recur(g, i);
	}
}