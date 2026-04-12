#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

typedef struct _dnode {
	int key;
	struct _dnode *prev;
	struct _dnode *next;
}dnode;

int GM[MAX_NODE][MAX_NODE];
int stack[MAX];
int top;
int check[MAX_NODE];

// Queue
dnode *head, *tail;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);

void visit(int i);

void init_stack();
int stack_empty();
int push(int t);
int pop();

void init_queue();
int queue_empty();
int put(int k);
int get();

void BFS_adjmatrix(int a[][MAX_NODE], int V);

/* entry point */
int main(void) {
	int V, E;
	input_adjmatrix(GM, &V, &E);
	print_adjmatrix(GM, V);

	BFS_adjmatrix(GM, V);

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

void init_queue() {
	/* 메모리에 head, tail 생성 : calloc -> 초기상태 0,NULL */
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

int put(int k) {
	/* 새 노드 t(이 노드의 key : k)를 만들어서 tail 바로 앞에 삽입 */
	dnode *t;

	/* malloc이 메모리 할당 실패했을 때 */
	if ((t = (dnode *)malloc(sizeof(dnode))) == NULL) {
		printf("Out of Memory!!!\n");
		return -1;
	}

	t->key = k;

	/* TAIL 바로 앞 노드와 새로운 노드 t 이어주기 */
	(tail->prev)->next = t;
	t->prev = tail->prev;

	/* 이제 t랑 TAIL 이어주기 */
	tail->prev = t;
	t->next = tail;

	return k;
}

int get() {
	/* Queue에서 head 바로 뒤에 있는 노드의 값 꺼내기. 즉, front쪽 데이터 삭제 */
	dnode *t;
	int k;

	t = head->next;

	//if (t == tail) {
	//	printf("Queue Underflow!!!\n");
	//	return -1;
	//}
	if (queue_empty()) {
		printf("Queue Underflow!!!\n");
		return -1;
	}

	k = t->key;		// return할 값임
	
	/* t노드 삭제하기 */
	head->next = t->next;
	(t->next)->prev = head;

	free(t);

	return k;
}

void BFS_adjmatrix(int a[][MAX_NODE], int V) {
	printf("\nBFS using Adjacency Matrix (& doubly connected list)\n");
	/* 시작점 방문 -> 인접 노드 모두 Queue에 put(바로 깊게 들어가는 것이 아닌 일단 다 모아둠) -> Queue에서 꺼내고 반복 */
	init_queue();
	for (int i = 0; i < V; i++)
		check[i] = 0;

	for (int i = 0; i < V; i++) {
		if (check[i] == 0) {
			/* 시작점 방문 */
			put(i);
			check[i] = 1;

			while (!queue_empty()) {
				int v = get();
				visit(v);

				/* 인접 노드들 처리 */
				for (int j = 0; j < V; j++) {
					/* 인접하는가? */
					if (a[v][j] == 1) {
						/* 방문한적이 있는가? */
						if (check[j] == 0) {
							put(j);
							check[j] = 1;
						}
					}
				}
			}
		}
	}
}