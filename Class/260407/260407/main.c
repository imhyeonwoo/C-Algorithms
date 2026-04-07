#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

/* Adjacency Matrix */
int GM[MAX_NODE][MAX_NODE];

/* Adjacency List*/
typedef struct _node {
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];

/* Stack */
int stack[MAX];
int top;

/* Graph Search */
int check[MAX_NODE];

/* (260407) Biconnectivity */
int son_of_root;
int order;

/* ===== Function Prototypes ====== */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void init_stack();
void visit(int i);
int is_stack_empty();
int push(int t);
int pop();
void print_stack();

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i);
void DFS_adjmatrix(int a[][MAX_NODE], int V);
void nrDFS_adjmatrix(int a[][MAX_NODE], int V);

void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);
void nrDFS_adjlist(node *a[], int V);

int AP_recur(node *a[], int i);
void AP_search(node *a[], int V);

/* ========== Main Function =========== */
int main(void) {
	int V, E;
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	printf("Recursive DFS using Adjacency List\n"); DFS_adjlist(GL, V);
	printf("\nNon-Recursive DFS using Adjacency List\n"); nrDFS_adjlist(GL, V);

	printf("\nArticulation Point in Spanning Tree\n");
	AP_search(GL, V);

	return 0;
}

/* ===== Function Implementations ====== */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	// adjacency matrix 초기화
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}
	// Diagonal Terms 1
	for (int i = 0; i < *V; i++)
		a[i][i] = 1;
	// Edge수만큼 입력받아 처리
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%s", vertex);

		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);

		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	for (int i = 0; i < V; i++)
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

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	// head 담는 배열 a 초기화
	for (int i = 0; i < *V; i++)
		a[i] = NULL;
	// Egde 수만큼 입력받아 처리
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
	printf("\nGraph -> Adjacency List\n");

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
	printf("\n");
}

void init_stack() {
	top = -1;
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

int is_stack_empty() {
	return (top < 0);
}

int push(int t) {
	// Stack Overflow
	if (top >= MAX - 1) {
		printf("Stack Overflow!!!\n");
		return -1;
	}
	else {
		stack[++top] = t;
		return t;
	}
}

int pop() {
	// Stack Underflow
	if (top < 0) {
		printf("Stack Underflow!!!\n");
		return -1;
	}
	else
		return stack[top--];
}

void print_stack() {
	for (int i = top; i >= 0; i--)
		printf("%d ", stack[i]);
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
	// check 배열 초기화
	for (int i = 0; i < V; i++)
		check[i] = 0;
	// 모든 node 확인하면서 아직 방문 안한(check == 0) 노드 있으면 DFS_recur_list하기
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_list(a, V, i);
	}
}

void nrDFS_adjlist(node *a[], int V) {
	node *t;

	// Initialization
	init_stack();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {	// 전체 노드 V개에 대해 검사
		if (check[i] == 0) {		// 방문 여부를
			push(i);
			check[i] = 1;			// 일단 stack에 집어넣고 방문했다고 표시하기

			/* 재귀 DFS를 스택으로 직접 구현한 부분 */
			while (!is_stack_empty()) {
				i = pop();
				visit(i);

				/* 인접 노드 탐색 (핵심) : a[i]부터 시작해서 노드 한 칸씩 검사 */
				for (t = a[i]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {	// 인접한 노드의 방문 여부 체크
						push(t->vertex);
						check[t->vertex] = 1;
					}
				}	// 이 for문 탈출한거면 a[i]에 달린 리스트들은 다 탐색한 것임
					// <=> 정점 i의 인접 리스트를 처음부터 끝(NULL)까지 모두 확인한 것
			}
		}
	}
}

int AP_recur(node *a[], int i) {
	node *t;
	int min, m;
	check[i] = min = ++order;	// 여기서는 방문순서를 check에 넣음 -> 헷갈리면 바꾸기(복습 때)
	for (t = a[i]; t != NULL; t = t->next) {
		// Root가 AP인지 확인
		if (i == 0 && check[t->vertex] == 0)
			son_of_root++;
		// Tree Edge
		if (check[t->vertex] == 0) {
			m = AP_recur(a, t->vertex);
			if (m < min)
				min = m;
			// 단절점 확인 및 출력
			if (m >= check[i] && i != 0) {
				printf("* %c %2d : %d\n", int2name(i), check[i], m);
			}
			else
				printf("  %c %2d : %d\n", int2name(i), check[i], m);
		}
		else {
			if (check[t->vertex] < min)
				min = check[t->vertex];
		}
	}
	return min;
}

void AP_search(node *a[], int V) {
	int i, n = 0;
	node *t;
	
	// 초기화
	for (i = 0; i < V; i++)
		check[i] = 0;

	order = son_of_root = 0;
	AP_recur(a, 0);		// Check the ROOT node

	if (son_of_root > 1)
		printf("* ");	// Articulation Point!
	else
		printf("  ");

	printf("%c son : %d\n", int2name(0), son_of_root);
}