#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

int GM[MAX_NODE][MAX_NODE];

int stack[MAX];
int top;	// index for the top of stack

int check[MAX_NODE];	// check array for DFS

/* Global Adjacency List */
typedef struct _node {
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];

/* Function Prototypes */
void init_stack();
void push(int t);
int pop();
void print_stack();
int is_stack_empty();
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void visit(int i);
void DFS_recur_matrix(int a[][MAX_NODE], int V, int i);
void DFS_adjmatrix(int a[][MAX_NODE], int V);
void nrDFS_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);
void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);
void nrDFS_adjlist(node *a[], int V);

/* Main Function */
int main(void) {
	int V, E;

	/* For Adjacency Matrix */
	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);

	/* Traverse the Given Graph */
	//DFS_adjmatrix(GM, V);
	//nrDFS_adjmatrix(GM, V);

	/* For Adjacency List */
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	//DFS_adjlist(GL, V);
	nrDFS_adjlist(GL, V);

	return 0;
}

/* Function Implementations */
void init_stack() {
	printf("Stack Initialized!!!\n");
	top = -1;
}

void push(int t) {
	// Stack Overflow
	if (top >= MAX - 1) {
		printf("Stack Overflow!!!\n");
		return;
	}
	stack[++top] = t;
	//return t;
}

int pop() {
	// Stack Underflow
	if (top < 0) {
		printf("Stack Underflow!!!\n");
		return -1;
	}
	return stack[top--];
}

void print_stack() {
	for (int i = top; i >= 0; i--) {
		printf("%d ", stack[i]);
	}
	printf("\n");
}

int is_stack_empty() {
	if (top == -1)
		return 1;
	else
		return 0;
}

int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];		// string의 경우 맨 뒤에 null 존재하므로 AB 입력 시 AB\ 입력되는 것임
	printf("Input number of Node & Edge : ");
	scanf("%d %d", V, E);

	/* Initialization of 2-D Array */
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			a[i][j] = 0;
		}
	}
	// All Diagonal Terms = 1
	for (int i = 0; i < *V; i++) {
		a[i][i] = 1;
	}

	/* Edge 개수만큼 for-loop */
	for (int i = 0; i < *E; i++) {
		printf("Input two node consist of edge -> ");
		scanf("%2s", vertex);

		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);

		// Symmetric Characteristics
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	int i, j;

	for (i = 0; i < V; i++)
		printf("%3c", int2name(i));

	printf("\n");

	for (i = 0; i < V; i++) {
		printf("%3c", int2name(i));
		for (j = 0; j < V; j++)
			printf("%3d", a[i][j]);
		printf("\n");
	}
}

void visit(int i) {
	//printf("%d ", i);
	printf("%3c ", int2name(i));
}

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i){
	int j;
	check[i] = 1;
	visit(i);
	for (j = 0; j < V; j++) {
		if (a[i][j] != 0) {
			if (check[j] == 0)
				DFS_recur_matrix(a, V, j);
		}
	}
}

void DFS_adjmatrix(int a[][MAX_NODE], int V) {
	int i;
	for (i = 0; i < V; i++) check[i] = 0;
	for (i = 0; i < V; i++)
		if (check[i] == 0) DFS_recur_matrix(a, V, i);
}

void nrDFS_adjmatrix(int a[][MAX_NODE], int V) {
	init_stack();
	for (int i = 0; i < V; i++) check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			push(i);
			check[i] = 1;
			while (!is_stack_empty()) {
				i = pop();
				visit(i);
				for (int j = 0; j < V; j++) {
					if (a[i][j] != 0) {
						if (check[j] == 0) {
							push(j);
							check[j] = 1;
						}
					}
				}
			}
		}
	}
}

void DFS_recur_list(node *a[], int V, int i) {
	node *t;
	check[i] = 1;
	visit(i);
	for (t = a[i]; t != NULL; t = t->next) {
		if (check[t->vertex] == 0)
			DFS_recur_list(a, V, t->vertex);
	}
}

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	int x, y;
	printf("Input Number of Nodes & Edges : ");
	//scanf("%d %d", &V, &E);
	scanf("%d %d", V, E);	// V, E는 이미 int* type

	// GL Initialization (V개의 칸)
	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);

		x = name2int(vertex[0]);
		y = name2int(vertex[1]);
		if (x < 0 || x >= *V || y < 0 || y >= *V) {
			printf("Invalid Edge Input!!!\n");
			continue;
		}

		t = (node *)malloc(sizeof(node));
		if (t == NULL) {
			printf("Memory Allocation Failed!!!\n");
			exit(1);
		}
		t->vertex = y;
		t->next = a[x];
		a[x] = t;

		/* No Direction in the Graph */
		t = (node *)malloc(sizeof(node));
		if (t == NULL) {
			printf("Memory Allocation Failed!!!\n");
			exit(1);
		}
		t->vertex = x;
		t->next = a[y];
		a[y] = t;
	}
}

void print_adjlist(node *a[], int V) {
	node *temp;
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		temp = a[i];
		while (temp != NULL) {
			printf("%3c", int2name(temp->vertex));
			temp = temp->next;
		}
		printf("\n");
	}
}

void DFS_adjlist(node *a[], int V) {
	int i;
	for (i = 0; i < V; i++) 
		check[i] = 0;
	for (i = 0; i < V; i++)
		if (check[i] == 0) 
			DFS_recur_list(a, V, i);
}

void nrDFS_adjlist(node *a[], int V) {
	int i;
	node *t;

	init_stack();
	for (i = 0; i < V; i++) check[i] = 0;

	for (i = 0; i < V; i++) {
		if (check[i] == 0) {
			push(i);
			check[i] = 1;

			while (!is_stack_empty()) {
				i = pop();
				visit(i);

				for (t = a[i]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {
						push(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
}
