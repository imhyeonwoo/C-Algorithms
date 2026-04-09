#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

/* Adjacency Matrix */
int GM[MAX_NODE][MAX_NODE];

/* Adjacency List */
typedef struct _node {
	int vertex;
	struct _node *next;
}node;

int *GL[MAX_NODE];

/* Doubly Linked List */
typedef struct _dnode {
	int key;
	struct _dnode *prev;
	struct _dnode *next;
}dnode;

/* Stack */
int stack[MAX];
int top;

/* Queue */
dnode *head, *tail;

/* Graph Search */
int check[MAX_NODE];

/* Function Prototypes */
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

void init_queue();
int put(int k);
int get();
int queue_empty();

void BFS_adjmatrix(int a[][MAX_NODE], int V);
void BFS_adjlist(node *a[], int V);

/* Main Function */
int main(void) {
	int V, E;
	
	/* Graph -> Adjacencty Matrix */
	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);

	/* Graph -> Adjacencty List */
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	/* BFS */
	//printf("\nBFS using Adjacency Matrix\n");
	//BFS_adjmatrix(GM, V);
	printf("\nBFS using Adjacency List\n");
	BFS_adjlist(GL, V);

	return 0;
}

/* Function Implementations */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	int x, y;
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	// Adjacency Matrix Initialization
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}

	// Diagonal Terms 처리
	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	// Edge포함 노드 쌍 입력받기
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);

		// Symmetric Characteristics
		x = name2int(vertex[0]);
		y = name2int(vertex[1]);
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nGraph -> Adjacency Matrix\n");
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
	int x;
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	// Initialize head array
	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	// Edge포함 노드 쌍 입력받기
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);

		x = name2int(vertex[0]);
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
	if (top >= MAX - 1) {
		printf("Stack Overflow!!!\n");
		return -1;
	}
	else {
		stack[++top] = t;	// stack의 top+1 자리에 t를 넣는다
		return t;
	}
}

int pop() {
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

void init_queue() {
	// head, tail 생성 -> calloc -> 초기상태 깔끔
	head = (dnode *)calloc(1, sizeof(dnode));
	tail = (dnode *)calloc(1, sizeof(dnode));

	/* Initialized State : HEAD <-> TAIL */
	head->prev = head;
	head->next = tail;

	tail->prev = head;
	tail->next = tail;
}

int put(int k) {
	/* 새로운 노드 t를 만들어서 tail 바로 앞에 붙이기 (이때 t 노드의 key값에 k) */
	dnode *t;
	
	// 예외처리
	if ((t = (dnode *)malloc(sizeof(dnode))) == NULL) {
		printf("Out of Memory!!!\n");
		return -1;
	}

	t->key = k;		// 새로운 노드 t의 값에 k

	/* TAIL 바로 앞 노드와 새로운 노드 t 이어주기 */
	tail->prev->next = t;
	t->prev = tail->prev;

	/* 새로운 노드 t와 TAIL 이어주기 */
	tail->prev = t;
	t->next = tail;

	return k;
}

int get() {
	/* HEAD 바로 뒤 노드를 꺼내기. 즉, front쪽 데이터 삭제 */
	dnode *t;
	int k;

	/* t가 HEAD 바로 뒤 노드(삭제될 노드)를 가리키게 하기*/
	t = head->next;

	// 예외처리 : Queue가 비어있는 상태
	if (t == tail) {
		printf("Queue Underflow!!!\n");
		return -1;
	}

	/* 삭제하기 전에 삭제할 노드의 데이터(key에 해당) 백업 */
	k = t->key;

	/* HEAD랑 삭제노드 뒤 노드 이어주기 */
	head->next = t->next;
	t->next->prev = head;

	// 동적 할당한 노드 메모리 해제
	free(t);

	return k;
}

int queue_empty() {
	return (head->next == tail);
}

void BFS_adjmatrix(int a[][MAX_NODE], int V) {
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

				/* v에 인접한 노드 탐색 */
				for (int j = 0; j < V; j++) {
					// 우선 Adjacency Matirx에서 element가 1인지 확인 <=> 즉, 인접한지부터 체크
					if (a[v][j] != 0) {
						// 그 다음 j 노드 방문 했었는지 체크
						if (check[j] == 0) {
							// 여기까지 왔으면 이제 j 노드 Queue에 넣어주기
							put(j);
							check[j] = 1;
						}
					}
				}
			}
		}
	}
}

void BFS_adjlist(node *a[], int V) {
	init_queue();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		// i 노드부터 확인
		if (check[i] == 0) {
			put(i);
			check[i] = 1;

			while (!queue_empty()) {	// i노드와 인접한 애들 있는지 검사 => 즉, a[i]가 가리키는 연결 리스트 확인
				int v = get();
				visit(v);

				/* 끝까지(NULL 나올 때까지) 노드 옮기면서 검사 */
				for (node *t = a[v]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {	// 이미 방문했는지 검사
						// Queue에 집어넣기
						put(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
}