#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

typedef struct _node {
	int vertex;
	struct _node *next;
}node;	// 실제 연결리스트의 칸 하나

typedef struct _head {
	int count;			// indegree 수 저장
	struct _head *next;
}head;	// indegree 정보까지 추가한 헤더 구조체

node *GL[MAX_NODE];
head network[MAX_NODE];		// head들을 모아놓은 배열

int check[MAX_NODE];
int stack[MAX];
int top;

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void init_stack();
int stack_empty();
void push(int t);
int pop();

void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void set_count_indegree(head net[], int V);
void toposort(head net[], int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph_topo.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	for (int i = 0; i < V; i++) {
		network[i].next = GL[i];
	}

	printf("\nTopological Order\n");
	toposort(network, V);

	fclose(fp);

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

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%s", vertex);
		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = a[x];
		a[x] = t;
	}
}

void print_adjlist(node *a[], int V) {
	printf("Graph -> Adjacency List\n");
	node *t;
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (t = a[i]; t != NULL; t = t->next)
			printf("%3c", int2name(t->vertex));
		printf("\n");
	}
}

void set_count_indegree(head net[], int V) {
	// 각 정점들의 indegree -> network[i].count에 저장
	int count;
	node *t;

	for (int i = 0; i < V; i++) {
		count = 0;
		for (int j = 0; j < V; j++) {
			for (t = net[j].next; t; t = t->next)
				if (t->vertex == i)
					count++;
		}
		net[i].count = count;
	}
}

void toposort(head net[], int V) {
	node *ptr;

	init_stack();
	set_count_indegree(net, V);

	for (int i = 0; i < V; i++)
		// starting node(indegree 0) stack에 push
		if (!net[i].count)
			push(i);

	for (int i = 0; i < V; i++) {
		if (stack_empty())
			return;
		else {
			int v = pop();	// stack에 있다는거 자체가 indegree 0
			printf("%c ", int2name(v));
			
			for (ptr = net[v].next; ptr; ptr = ptr->next) {	// v에서 나가는 간선 검사
				int k = ptr->vertex;	// 현재 후속 노드
				net[k].count--;		// k의 indegree 감소 <=> v->k 간선 끊어버리는 효과

				if (!net[k].count)
					push(k);
			}
		}
	}
	printf("\n");
}