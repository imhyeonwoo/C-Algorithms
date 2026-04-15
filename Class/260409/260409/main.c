#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX 20
#define MAX_NODE 100
#define INT_MAX 10000

/* Adjacency Matrix Global Declaration */
int GM[MAX_NODE][MAX_NODE];

/* Adjacency List Global Declaration */
typedef struct _node {
	int vertex;
	int *next;
}node;

node *GL[MAX_NODE];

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

/* Heap Sort */
int N;		// Heap 길이

/* Function Prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void init_queue();
int put(int k);
int get();

void upheap(int *a, int k);
void downheap(int *a, int N, int k);
void insert(int *a, int *N, int v);
int extract(int *a, int *N);
void heap_sort(int *a, int N);		// 여기서 N은 데이터 길이임

/* Main Function */
int main(void) {
	int data[5] = { 0, 30, 10, 40, 20 };
	heap_sort(data, 4);

	for (int i = 1; i <= 4; i++)
		printf("%d ", data[i]);
	printf("\n");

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
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	// Initialize Adjacency Matrix
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			a[i][j] = 0;
		}
	}
	// All Diagonal Term = 1
	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	// Edge수만큼 for-loop
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%s", vertex);
		/*
		vertex[0], vertex[1] 를 int로 바꾸고 adjmatrix의 각 칸에 1 넣어주기
		vertex[2]는 \0(NULL)에 해당
		*/
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		/*
		a[x][y], a[y][x] 모두 1 : Symmetric Characteristic
		*/
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	for (int i = 0; i < V; i++)
		printf("%3c", int2name(i));

	printf("\n");

	// Print Adjmatrix (V x V)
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
	//scanf("%d %d", &V, &E);
	scanf("%d %d", V, E);	// V, E는 이미 int* type

	// GL Initialization (V개의 칸)
	for (int i = 0; i < *V; i++)
		a[i] = 0;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%s", vertex);

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = a[x];
		a[x] = t;

		/* No Direction in the Graph */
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

void upheap(int *a, int k) {
	int v;
	v = a[k];
	a[0] = INT_MAX;
	while (a[k / 2] <= v && k / 2 > 0) {
		a[k] = a[k / 2];
		k /= 2;
	}
	a[k] = v;
}

void downheap(int *a, int N, int k) {
	int i, v;
	v = a[k];
	while (k <= N / 2) {
		i = k << 1;
		if (i < N && a[i] < a[i + 1])
			i++;
		if (v >= a[i])
			break;
		a[k] = a[i];
		k = i;
	}
	a[k] = v;
}

void insert(int *a, int *N, int v) {
	a[++(*N)] = v;
	upheap(a, *N);
}

int extract(int *a, int *N) {
	int v = a[1];
	a[1] = a[(*N)--];
	downheap(a, *N, 1);

	return v;
}

void heap_sort(int *a, int N) {
	int hn = 0;		// # of heap nodes

	for (int i = 1; i <= N; i++)
		insert(a, &hn, a[i]);

	for (int i = hn; i >= 1; i--)
		a[i] = extract(a, &hn);
}