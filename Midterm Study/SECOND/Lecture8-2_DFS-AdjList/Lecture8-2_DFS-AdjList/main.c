#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

int stack[MAX];
int top;

int check[MAX_NODE];

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];

/* Declarations */
int name2int(char c);
char int2name(int i);
void visit(int i);

void init_stack();
int stack_empty();
int push(int t);
int pop();

void input_adjlist(int *a[], int *V, int *E);
void print_adjlist(int *a[], int V);

void DFS_recur_list(node *a[], int V, int i);	// 노드 i에 인접한 connected list 탐색
void DFS_adjlist(node *a[], int V);				// 모든 노드에 대해서
void nr_DFS_adjlist(node *a[], int V);

/* Main */
int main(void) {
	int V, E;
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	DFS_adjlist(GL, V);
	nr_DFS_adjlist(GL, V);

    return 0;
}

/* Definitions*/
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void init_stack() {
	top = -1;
}

int stack_empty() {
	return (top < 0);
}

int push(int t) {
	if (top >= MAX - 1) {
		printf("Stack Overflow\n");
		return -1;
	}
	else {
		stack[++top] = t;
		return t;
	}
}

int pop() {
	if (top < 0) {
		printf("Stack Underflow\n");
		return -1;
	}
	else
		return stack[top--];
}

void input_adjlist(int *a[], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	/* Initialization */
	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		node *t;
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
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

void print_adjlist(int *a[], int V) {
	node *temp;
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		temp = a[i];
		for (node *t = temp; t != NULL; t = t->next) {
			printf("%3c", int2name(t->vertex));
		}
		printf("\n");
	}
}

void DFS_recur_list(node *a[], int V, int i) {
	check[i] = 1;
	visit(i);

	for (node *t = a[i]; t != NULL; t = t->next) {
		// 이미 방문했는지 체크
		if (check[t->vertex] == 0)
			DFS_recur_list(a, V, t->vertex);
	}
}

void DFS_adjlist(node *a[], int V) {
	printf("\nDFS using Adjacency List (Recursive)\n");

	for (int i = 0; i < V; i++)
		check[i] = 0;
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_list(a, V, i);
	}
}

void nr_DFS_adjlist(node *a[], int V) {
	printf("\nDFS using Adjacency List (Non-Recursive)\n");

	init_stack();
	for (int i = 0; i < V; i++)
		check[i] = 0;
	/*
	for(각 시작 정점)
		시작 정점을 push
		
		while(스택 안 빔)
			정점 하나 push
			그 정점 방문
			그 정점의 인접 정점들을 전부 검사
	*/
	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			push(i);
			check[i] = 1;

			while (!stack_empty()) {
				int v = pop();
				visit(v);
				
				for (node *t = a[i]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {
						push(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
}