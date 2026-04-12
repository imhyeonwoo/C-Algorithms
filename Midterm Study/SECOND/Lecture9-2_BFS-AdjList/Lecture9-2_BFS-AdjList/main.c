#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

typedef struct _dnode {
	int key;
	struct _dnode *prev;
	struct _dnode *next;
}dnode;

node *GL[MAX_NODE];
dnode *head, *tail;

int check[MAX_NODE];

/* function prototypes */
int name2int(char c);
char int2name(int i);
void visit(int i);

void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void init_queue();
int queue_empty();
int put(int k);
int get();

void BFS_adjlist(node *a[], int V);

/* entry point */
int main(void) {
	int V, E;
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	BFS_adjlist(GL, V);

	return 0;
}

/* function definitions */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes & Edges : ");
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
	node *temp;
	printf("\nGraph -> Adjacency List\n");
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (node *t = a[i]; t != NULL; t = t->next) {
			printf("%3c", int2name(t->vertex));
		}
		printf("\n");
	}
}

void init_queue() {
	/* head, tail 생성 */
	head = (dnode *)calloc(1, sizeof(dnode));
	tail = (dnode *)calloc(1, sizeof(dnode));

	/* empty queue : head <-> tail */
	head->prev = head;
	head->next = tail;
	tail->prev = head;
	tail->next = tail;
}

int queue_empty() {
	return (head->next == tail);
}

int put(int k) {
	/* 새 노드 t(이 노드의 key : k)를 만들어서 TAIL 바로 앞에 삽입 */
	dnode *t;

	if ((t = (dnode *)malloc(sizeof(dnode))) == NULL) {
		printf("Out of Memory!!!\n");
		return -1;
	}

	t->key = k;

	/* TAIL 바로 앞의 노드와 새로운 노드 t 이어주기 */
	(tail->prev)->next = t;
	t->prev = tail->prev;

	/* t와 TAIL 이어주기 */
	t->next = tail;
	tail->prev = t;

	return k;
}

int get() {
	/* queue에서 HEAD 바로 뒤에 있는 노드의 key를 꺼내고 없애버리기 */
	dnode *t = head->next;	// HEAD 바로 뒤의 노드

	/* 예외 처리 : queue가 빈 경우 */
	if (queue_empty()) {
		printf("Queue Underflow!!!\n");
		return -1;
	}

	int k = t->key;

	/* t노드 죽이기 : HEAD와 t노드 바로 뒤의 노드 이어주기 */
	head->next = t->next;
	(t->next)->prev = head;

	free(t);

	return k;
}

void BFS_adjlist(node *a[], int V) {
	printf("\nBFS using Adjacency List (& doubly connected list)\n");
	/* 시작점 방문 -> 인접 노드 모두 Queue에 put(바로 깊게 들어가는 것이 아닌 일단 다 모아둠) -> Queue에서 꺼내고 반복 */
	init_queue();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			put(i);
			check[i] = 1;
			
			/* i노드에 딸린 애들 확인 */
			while (!queue_empty()) {
				int v = get(i);
				visit(v);
				for (node *t = a[v]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {
						put(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
}