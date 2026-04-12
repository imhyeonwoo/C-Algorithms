#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

int GM[MAX_NODE][MAX_NODE];

int check[MAX_NODE];	// 노드의 방문 여부 체크

int stack[MAX];
int top;

/* Declaration */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);

void visit(int i);
void DFS_recur_matrix(int a[][MAX_NODE], int V, int i);
void DFS_adjmatrix(int a[][MAX_NODE], int V);
void init_stack();
int stack_empty();
int push(int t);
int pop();

void nr_DFS_adjmatrix(int a[][MAX_NODE], int V);

/* Main */
int main(void) {
	int V, E;
	input_adjmatrix(GM, &V, &E);
	print_adjmatrix(GM, V);

	DFS_adjmatrix(GM, V);
	nr_DFS_adjmatrix(GM, V);

	return 0;
}

/* Definition */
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

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			a[i][j] = 0;
		}
	}

	for (int i = 0; i < *V; i++) 
		a[i][i] = 1;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nGraph -> Adjacency Matrix\n");
	printf(" ");
	for (int i = 0; i < V; i++)
		printf("%3c", int2name(i));
	printf("\n");

	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (int j = 0; j < V; j++)
			printf("%3d", a[i][j]);
		printf("\n");
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i) {
	/*
	노드 i 기준으로 인접 노드 탐색
	- 정점 i를 방문
	- 모든 노드 검사
		- i와 인접 여부 검사 -> 인접하면?
			- 아직 방문 x? -> 방문 처리
			- recursive action : 방문과 동시에 j를 기준으로 다시 탐색
	*/
	check[i] = 1;
	visit(i);

	for (int j = 0; j < V; j++) {
		if (a[i][j] == 1) {
			if (check[j] == 0) {
				check[j] = 1;
				DFS_recur_matrix(a, V, j);
			}
		}
	}
}

void DFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nDFS using Adjacency Matrix (Recursive)\n");

	/* 방문 배열 Initialization */
	for (int i = 0; i < V; i++)
		check[i] = 0;

	/* 모든 노드에 대해서 DFS 실시 */
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_matrix(a, V, i);
	}
}

void nr_DFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nDFS using Adjacency Matrix (Non-Recursive)\n");

	init_stack();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] != 1) {
			push(i);
			check[i] = 1;
		}

		while (!stack_empty()) {
			int v = pop();
			visit(v);
			for (int j = 0; j < V; j++) {
				if (a[v][j] != 0) {
					if (check[j] == 0)
					{
						push(j);
						check[j] = 1;
					} }
			}
		}
	}
}

//void nr_DFS_adjmatrix(int a[][MAX_NODE], int V) {
//	printf("\nDFS using Adjacency Matrix (Non-Recursive)\n");
//
//	init_stack();
//	for (int i = 0; i < V; i++)
//		check[i] = 0;
//
//	for (int i = 0; i < V; i++) {
//		if (check[i] == 0) {
//			push(i);		// i를 기준으로 인접 노드(j) 탐색
//			check[i] = 1;
//
//			for (int j = 0; j < V; j++) {
//				if (stack_empty() == 1)
//					break;
//				i = pop();
//				visit(i);
//				if (a[i][j] == 1) {
//					if (check[j] == 0) {
//						push(j);
//						check[j] = 1;
//					}
//				}
//			}
//		}
//	}
//}