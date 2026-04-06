#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX 20
// Adjacency Matrix Global Declaration
#define MAX_NODE 100
int GM[MAX_NODE][MAX_NODE];

// DFS Global Array
int check[MAX_NODE];

// Stack
int stack[MAX];
int top;	// index for the top of the stack

// Adjacency List Global Declaration
typedef struct _node {
	int vertex;
	struct _node *next;
}node;
node *GL[MAX_NODE];

/* Function Prototypes */
char int2name(int i);
int name2int(char c);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void visit(int i);
void init_stack();
int push(int t);
int pop();
int is_stack_empty();

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i);
void DFS_adjmatrix(int a[][MAX_NODE], int V);

void print_stack();
void nrDFS_adjmatrix(int a[][MAX_NODE], int V);

void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);
void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);

/* Main Function */
int main(void) {
	int V, E;

	///* Graph -> Adjacency Matrix */
	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);
	//printf("\n");

	///* Depth First Search - Adjacency Matrix */
	//printf("DFS Recursive Adjacency Matrix Version\n");
	//DFS_adjmatrix(GM, V);
	//printf("\nDFS Non-Recursive Adjacency Matrix Version\n");
	//nrDFS_adjmatrix(GM, V);

	/* Graph -> Adjacency List */
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	/* Depth First Search - Adjacency List */
	printf("DFS Recursive Adjacency List Version\n");
	DFS_adjlist(GL, V);

	return 0;
}

/* Function Implementations */
char int2name(int i) {
	return i + 'A';
}

int name2int(char c) {
	return c - 'A';
}

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes and Edges : ");
	scanf("%d %d", V, E);

	// Initialize Adjacency Matrix
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}
	// Diagonal Terms = 1
	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	// for-loop for number of Edges
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		// Symmetric Characteristic
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	for(int i = 0; i < V; i++)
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

void visit(int i) {
	//printf("%d", i);
	printf("Visited %c\n", int2name(i));
}

void init_stack() {
	top = -1;
}

int is_stack_empty() {
	return (top < 0);
}

int push(int t) {
	if (top >= MAX - 1) {
		printf("Stack Overflow!!!\n");
		return -1;
	}
	stack[++top] = t;
	return t;
}

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i) {
	check[i] = 1;
	visit(i);

	for (int j = 0; j < V; j++) {
		// 노드 i와 연결 여부 확인
		if (a[i][j] != 0) {
			// 그 다음 이미 방문한 노드인가? 확인 -> 방문 안했으면 j에서부터 DFS 재귀
			if (check[j] == 0)
				DFS_recur_matrix(a, V, j);
		}
	}
}

void DFS_adjmatrix(int a[][MAX_NODE], int V) {
	// 방문 여부 확인 배열(check) 초기화
	for (int i = 0; i < V; i++)
		check[i] = 0;
	// 모든 노드에 대해 DFS
	for (int i = 0; i < V; i++) {
		// 그런데 방문 안한 애들(check[i] == 0)만 DFS 시작해주면됨
		if (check[i] == 0)
			DFS_recur_matrix(a, V, i);
	}
}

int pop() {
	if (top < 0) {
		printf("Stack Underflow!!!\n");
		return -1;
	}
	return stack[top--];
}

void print_stack() {
	printf("Stack : ");
	for (int i = top; i >= 0; i--)
		printf("%d ", stack[i]);
}

void nrDFS_adjmatrix(int a[][MAX_NODE], int V) {
	// Initialize Stack
	init_stack();
	// Initialize check array
	for (int i = 0; i < MAX_NODE; i++)
		check[i] = 0;
	/* 모든 정점 확인 -> 아직 방문x -> DFS 시작 */
	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			push(i);	// DFS(i) 예약 느낌 -> "i부터 탐색하겠다!"
			check[i] = 1;
			/* Stack이 빌 때까지 DFS 반복 */
			while (!is_stack_empty()) {
				i = pop();
				visit(i);
				// i와 이웃한 노드 j가 이웃? -> 이웃하면 DFS 반복
				for (int j = 0; j < V; j++) {
					if (a[i][j] != 0) {
						// 노드 j 방문한적 있음? -> 없으면 하기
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

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	for (int i = 0; i < *V; i++)
		a[i] = 0;

	for (int i = 0; i < *E; i++) {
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

void DFS_recur_list(node *a[], int V, int i) {
	node *t;

	check[i] = 1;
	visit(i);

	for (t = a[i]; t != NULL; t = t->next) {
		if (check[t->vertex] == 0)
			DFS_recur_list(a, V, t->vertex);
	}
}

void DFS_adjlist(node *a[], int V) {
	for (int i = 0; i < V; i++)
		check[i] = 0;
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_list(a, V, i);
	}
}
