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

void set_count_outdegree(head net[], int V);
void revtoposort(head net[], int V);

/* main function */
int main(void) {
	int V, E;
	
	fp = fopen("graph.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	for (int k = 0; k < V; k++) {
		network[k].next = GL[k];
	}

	printf("\nReverse Topological Order\n");
	revtoposort(network, V);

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

void set_count_outdegree(head net[], int V) {
	int count;
	node *t;

	for (int i = 0; i < V; i++) {				// i에서 나가는 간선 개수는
		count = 0;
		for (t = net[i].next; t; t = t->next)	// 리스트의 노드 개수
			count++;
		net[i].count = count;
	}
}

void revtoposort(head net[], int V) {
	node *ptr;

	init_stack();
	set_count_outdegree(net, V);

	for (int i = 0; i < V; i++)
		if (!net[i].count)
			push(i);

	for (int i = 0; i < V; i++) {
		if (stack_empty())
			return;
		else {
			int v = pop();
			printf("%c ", int2name(v));	// visit
			
			for (int k = 0; k < V; k++) {	// 현재 노드 j로 들어오는 간선을 직접 찾아야 하기 때문에 필요한 "전체 탐색"
				for (ptr = net[k].next; ptr; ptr = ptr->next) {
					if (ptr->vertex == v) {
						net[k].count--;
						if (!net[k].count)
							push(k);
					}
				}
			}
		}
	}
}