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

int order, son_of_root;

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void init_stack();
int stack_empty();
void push(int t);
int pop();

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void visit(int i);
void DFS_recur_matrix(int a[][MAX_NODE], int V, int i);
void DFS_adjmatrix(int a[][MAX_NODE], int V);
void nrDFS_adjmatrix(int a[][MAX_NODE], int V);
void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);
void nrDFS_adjlist(node *a[], int V);

int AP_recur(node *a[], int i);
void AP_search(node *a[], int V);

/* entry point */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);
	//DFS_adjmatrix(GM, V);
	//nrDFS_adjmatrix(GM, V);

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);
	DFS_adjlist(GL, V);
	//nrDFS_adjlist(GL, V);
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

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	//printf("Input # of Nodes and Edges : ");
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}
	
	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s", vertex);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);

		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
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

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	fscanf(fp, "%d %d", V, E);
	
	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s", vertex);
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
	node *t;
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (t = a[i]; t != NULL; t = t->next)
			printf("%3c", int2name(t->vertex));
		printf("\n");
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i) {
	check[i] = 1;
	visit(i);

	for (int j = 0; j < V; j++) {
		if (a[i][j] != 0)
			if (check[j] == 0)
				DFS_recur_matrix(a, V, j);
	}
}

void DFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nDFS using AdjMatrix (Recursive)\n");
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_matrix(a, V, i);
	}
}

void nrDFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nDFS using AdjMatrix (Non-Recursive)\n");
	init_stack();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			push(i);
			check[i] = 1;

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
	printf("\nDFS using AdjList (Recursive)\n");
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			DFS_recur_list(a, V, i);
		}
	}
}

void nrDFS_adjlist(node *a[], int V) {
	printf("\nDFS using AdjList (Non-Recursive)\n");
	node *t;
	init_stack();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			push(i);
			check[i] = 1;
			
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
}

int AP_recur(node *a[], int i) {
	int min, m;
	check[i] = min = ++order;

	for (node *t = a[i]; t != NULL; t = t->next) {
		/* root의 son 개수 세기 */
		if (i == 0 && check[t->vertex] == 0)
			son_of_root++;

		/* Tree Edge */
		if (check[t->vertex] == 0) {
			m = AP_recur(a, t->vertex);
			if (m < min)
				min = m;
			// 단절점 평가 여부
			if (m >= check[i] && i != 0)	// 자식 subtree가 나를 못 넘는다 <=> 나한테 의존한다 <=> 나는 단절점이다
				printf("* %c %10d %30d\n", int2name(i), check[i], m);
			else
				printf("  %c %10d %30d\n", int2name(i), check[i], m);
		}
		/* Non-Tree Edge */
		else {
			if (check[t->vertex] < min)
				min = check[t->vertex];		// 우회길 알려주는 느낌
		}
	}

	return min;
}

void AP_search(node *a[], int V) {
	printf("\nFind Articulation Points\n");
	printf("Node | Order of Visit | Highest Position connected with its children\n");
	for (int i = 0; i < V; i++)
		check[i] = 0;
	order = son_of_root = 0;

	AP_recur(a, 0);

	/* root node 검사 */
	if (son_of_root > 1)
		printf("\n* ");
	else
		printf("\n  ");
	printf("%c number of son : %d\n", int2name(0), son_of_root);
}