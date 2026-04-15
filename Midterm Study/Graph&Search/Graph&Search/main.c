#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

typedef struct _dnode {
	int key;
	struct _dnode *prev;
	struct _dnode *next;
}dnode;

int GM[MAX_NODE][MAX_NODE];
node *GL[MAX_NODE];
dnode *head, *tail;		// Queue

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

void init_queue();
int queue_empty();
void put(int k);
int get();

void visit(int i);
void DFS_recur_matrix(int a[][MAX_NODE], int V, int i);
void DFS_adjmatrix(int a[][MAX_NODE], int V);
void nr_DFS_adjmatrix(int a[][MAX_NODE], int V);

void DFS_recur_list(int *a[], int V, int i);
void DFS_adjlist(int *a[], int V);
void nr_DFS_adjlist(int *a[], int V);

void BFS_adjmatrix(int a[][MAX_NODE], int V);
void BFS_adjlist(int *a[], int V);

int AP_recur(node *a[], int i);
void AP_search(node *a[], int V);

/* entry point */
int main(void) {
	int V, E;

	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);
	//DFS_adjmatrix(GM, V);
	//nr_DFS_adjmatrix(GM, V);
	//BFS_adjmatrix(GM, V);

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);
	DFS_adjlist(GL, V);
	nr_DFS_adjlist(GL, V);
	BFS_adjlist(GL, V);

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
		return -1;
	}
	else
		return stack[top--];
}

void init_queue() {
	head = (dnode *)calloc(1, sizeof(dnode));
	tail = (dnode *)calloc(1, sizeof(dnode));

	head->prev = head;
	head->next = tail;
	tail->prev = head;
	tail->next = tail;
}

int queue_empty() {
	return (head->next == tail);
}

/* TAIL 바로 앞에 삽입 */
void put(int k) {
	//if ((t = (dnode *)malloc(sizeof(dnode))) == NULL) {
	//	printf("Out of Memory!!!\n");
	//	return;
	//}
	dnode *t = (dnode *)malloc(sizeof(dnode));
	if (t == NULL) {
		printf("Out of Memory!!!\n");
		return;
	}

	t->key = k;

	tail->prev->next = t;
	t->prev = tail->prev;
	t->next = tail;
	tail->prev = t;
}

/* HEAD 바로 뒤에 있는 애 빼기 */
int get() {
	dnode *t = head->next;

	if (queue_empty()) {
		printf("Queue Underflow!!!\n");
		return -1;
	}

	int k = t->key;

	// 삭제해주기 <=> HEAD랑 t 뒤에 애 연결
	head->next = t->next;
	t->next->prev = head;

	free(t);

	return k;
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void DFS_recur_matrix(int a[][MAX_NODE], int V, int i) {
	/* 노드 i 기준으로 DFS하는 함수 */
	check[i] = 1;
	visit(i);

	for (int j = 0; j < V; j++) {
		if (a[i][j] != 0) {
			if (check[j] == 0) {
				check[j] = 1;
				DFS_recur_matrix(a, V, j);
			}
		}
	}
}

void DFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nDFS using Adjacency Matrix (Recursive)\n");

	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_matrix(a, V, i);
	}
}

void nr_DFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\n DFS using Adjacency Matrix (Non-Recursive)\n");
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
				
				/* v와 인접한 애들 stack에 다 쳐넣기 */
				for (int j = 0; j < V; j++) {
					if (a[v][j] != 0) {
						if (check[j] == 0) {
							push(j);
							check[j] = 1;
						}
					}
				}
				/* stack에 다 때려박은 후에 (넣은순 반대로) 빼기 */
			}
		}
	}
}

void DFS_recur_list(int *a[], int V, int i) {
	check[i] = 1;
	visit(i);

	for (node *t = a[i]; t != NULL; t = t->next) {
		if (check[t->vertex] == 0) {
			//check[t->vertex] = 1;
			DFS_recur_list(a, V, t->vertex);
		}
	}
}

void DFS_adjlist(int *a[], int V) {
	printf("\nDFS using Adjacency List (Recursive)\n");
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_list(a, V, i);
	}
}

void nr_DFS_adjlist(int *a[], int V) {
	printf("\nDFS using Adjacency List (Non-Recursive)\n");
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
				for (node *t = a[v]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {
						push(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
}

void BFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nBFS using Adjacency Matrix\n");
	init_queue();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			put(i);
			check[i] = 1;

			while (!queue_empty()) {
				int v = get();
				visit(v);

				for (int j = 0; j < V; j++) {
					if (a[v][j] != 0) {
						if (check[j] == 0) {
							put(j);
							check[j] = 1;
						}
					}
				}
				/* 우선 v에 인접한거 queue에 다 때려박음 */
			}
		}
	}
}

void BFS_adjlist(int *a[], int V) {
	init_queue();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] = 0) {
			put(i);
			check[i] = 1;

			while (!queue_empty()) {
				int v = get();
				visit(v);
				for (node *t = a[i]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {
						put(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
}

int AP_recur(node *a[], int i) {
	int min, m;
	// min : "내가" 갈 수 있는 가장 위 노드의 방문 순서(check 값)
	// m   : 나의 "자식"이 갈 수 있는 가장 위 노드의 방문 순서(check 값)
	//check[i] = min = ++order;
	order++;		// order을 1 증가 : 새로 방문했으니 방문 순서 1증가
	min = order;	// 현재 i가 갈 수 있는 가장 위 노드의 방문 순서 초기값
					// 내가 갈 수 있는 가장 위 노드 = 나 자신
	check[i] = min;	// 그 방문 순서를 check[i]에 넣음

	/* 정점 i와 인접한 모든 정점을 순서대로 보자 */
	for (node *t = a[i]; t != NULL; t = t->next) {
		/* root 정점(i == 0)은 따로 처리! */
		if (i == 0 && check[t->vertex] == 0)
			son_of_root++;

		/* Tree Edge */
		if (check[t->vertex] == 0) {
			m = AP_recur(a, t->vertex);

			if (m < min)
				min = m;

			if(m >= check[i] && i != 0)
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
	printf("\nFind Articulation Points\n");
	printf("Node | Order of Visit | Highest Position connected with its children\n");

	/* Initialization */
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