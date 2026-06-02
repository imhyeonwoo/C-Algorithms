#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

typedef struct _head {
	int count;
	struct _head *next;
}head;

int GM[MAX_NODE][MAX_NODE];
node *GL[MAX_NODE];
head network[MAX_NODE];		// Store the Indegree for each node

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
void toposort(head net[], int V);			// 선행 작업들 -> 선행 조건 어기지 않도록 일렬로 나열

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	// 기존 인접 리스트 GL을 TopoSort용 배열 network에 연결
	for (int k = 0; k < V; k++) {
		network[k].next = GL[k];	// 기존에 만든 그래프 연결 정보(GL)을 network에서도 사용 가능
	}

	printf("\Topological Order\n");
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

void visit(int i) {
	printf("%c ", int2name(i));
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

void set_count_indegree(head net[], int V) {	// 각 정점들의 indegree 계산 -> network[i].count에 저장
	int count;
	node *t;
	for (int i = 0; i < V; i++) {	// i 정점 indegree 계산
		count = 0;
		for (int j = 0; j < V; j++) {
			for (t = net[j].next; t; t = t->next)
				if (t->vertex == i)		// 그 리스트 안에 i 정점이 존재 <=> j->i 간선이 존재
					count++;			// <=> indegree 증가 (indegree : 나에게 들어오는 간선 수)
		}
		net[i].count = count;
	}
}

void toposort(head net[], int V) {
	node *ptr;

	init_stack();
	set_count_indegree(net, V);

	for (int i = 0; i < V; i++) {
		if (!net[i].count)	// indegree == 0인 starting node -> stack에 push
			push(i);
	}

	for (int i = 0; i < V; i++) {
		if (stack_empty()) {
			printf("\nGraph has a cycle. Topological sorting is impossible.\n");
			return;
		}
		else {
			int v = pop();	// 현재 처리 가능한 노드가 stack의 top에 있음 (즉, indegree 0인 애)
			printf("%c ", int2name(v));

			for (ptr = net[v].next; ptr; ptr = ptr->next) {	// v에서 나가는 모든 간선(v의 모든 후속 작업) 검사
				int k = ptr->vertex;	// 현재 후속 노드
				net[k].count--;		// k 입장 : 자기한테 들어오는 간선(indegree) 하나 감소 효과
				
				if (!net[k].count)
					push(k);
			}
		}
	}
}