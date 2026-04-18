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

void init_stack();
int stack_empty();
void push(int t);
int pop();
void visit(int i);

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i);
void DFS_adjmatrix(int a[][MAX_NODE], int V);
void nr_DFS_adjmatrix(int a[][MAX_NODE], int V);

void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);
void nr_DFS_adjlist(node *a[], int V);

int AP_recur(node *a[], int i);
void AP_search(node *a[], int V);

/* entry point */
int main(void) {
	int V, E;

	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);
	//DFS_adjmatrix(GM, V);
	//nr_DFS_adjmatrix(GM, V);

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);
	DFS_adjlist(GL, V);
	nr_DFS_adjlist(GL, V);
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

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	printf("Input # of Nodes & Edges : ");
	scanf("%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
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
		for (int j = 0; j < V; j++) {
			printf("%3d", a[i][j]);
		}
		printf("\n");
	}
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

void init_stack() {
	top = -1;
}

int stack_empty() {
	return (top < 0);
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
	printf("Visit %c\n", int2name(i));
}

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i) {
	check[i] = 1;
	visit(i);

	for (int j = 0; j < V; j++) {
		if (a[i][j] != 0) {
			if (check[j] == 0)
				DFS_recur_matrix(a, V, j);
		}
	}
}

void DFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nDFS using Adjacency Matrix (Recursive)\n");
	int cnt = 0;

	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			++cnt;
			DFS_recur_matrix(a, V, i);
		}
	}
	printf("Number of Components : %d\n", cnt);
}

void nr_DFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nDFS using Adjacency Matrix (Non-Recursive)\n");
	int cnt = 0;

	init_stack();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			++cnt;
			push(i);
			check[i] = 1;
		}

		while (!stack_empty()) {
			int v = pop();
			visit(v);
			for (int j = 0; j < V; j++) {
				if (a[v][j] != 0) {
					if (check[j] == 0) {
						push(j);
						check[j] = 1;
					}
				}
			}
		}
	}
	printf("Number of Components : %d\n", cnt);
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

void nr_DFS_adjlist(node *a[], int V) {
	printf("\nDFS using Adjacency List (Non-Recursive)\n");
	int cnt = 0;

	init_stack();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			++cnt;
			push(i);
			check[i] = 1;
			
			while (!stack_empty()) {
				int v = pop();
				visit(v);
				for (node *t = a[v]; t != NULL; t = t->next) {
					//push(t->vertex);
					//check[t->vertex] = 1;
					if (check[t->vertex] == 0) {
						push(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
	printf("Number of Components : %d\n", cnt);
}

int AP_recur(node *a[], int i) {
	int min, m;
	node *t;
	check[i] = min = ++order;

	for (t = a[i]; t != NULL; t = t->next) {
		// son of root 세기
		if (i == 0 && check[t->vertex] == 0)
			son_of_root++;

		/* Tree Edge */
		if (check[t->vertex] == 0) {
			m = AP_recur(a, t->vertex);

			if (m < min)
				min = m;

			// 단절점 여부 평가
			if (m >= check[i] && i != 0)
				printf("* %c %10d %30d\n", int2name(i), check[i], m);
			else
				printf("  %c %10d %30d\n", int2name(i), check[i], m);
		}
		/* Non-tree Edge */
		else {
			if (check[t->vertex] < min)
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

	/* root node 검사 결과 */
	if (son_of_root > 1)
		printf("\n* ");
	else
		printf("\n  ");
	printf("%c son : %d\n", int2name(0), son_of_root);
}