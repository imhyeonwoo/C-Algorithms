#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

typedef struct _node {
	int vertex;
	int weight;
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

int earliest[MAX_NODE];
int latest[MAX_NODE];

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

void set_count_indegree(head net[], int V);		// 선행작업(indegree) 수 계산
void set_count_outdegree(head net[], int V);	// 후행작업(outdegree) 수 계산

void forward_state(head net[], int V);		// Earliest(노드) 계산 : TopoSort + weight
void backward_state(head net[], int V);		// Latest(노드) 계산 : Reverse TopoSort + weight

void print_critical_activity(head net[], int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph_AOE.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	for (int k = 0; k < V; k++)
		network[k].next = GL[k];

	forward_state(network, V);
	backward_state(network, V);
	print_critical_activity(network, V);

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
	int w;
	node *t;

	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s %d", vertex, &w);

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->weight = w;
		t->next = a[x];
		a[x] = t;
	}
}

void print_adjlist(node *a[], int V) {
	for (int i = 0; i < V; i++) {
		printf("%c : ", int2name(i));
		for (node *t = a[i]; t != NULL; t = t->next)
			printf("--> %c:%d ", int2name(t->vertex), t->weight);
		printf("\n");
	}
	printf("\n");
}

void set_count_indegree(head net[], int V) {
	int count;
	node *t;

	for (int i = 0; i < V; i++) {
		count = 0;
		for (int j = 0; j < V; j++) {
			for (t = net[j].next; t; t = t->next)
				if (t->vertex == i)
					count++;
			net[i].count = count;
		}
	}
}

void set_count_outdegree(head net[], int V) {
	// net[i] : i번 정점의 AdjList 헤드
	int count = 0;
	node *t;

	for (int i = 0; i < V; i++) {
		count = 0;
		for (t = net[i].next; t; t = t->next)
			count++;	// i번 정점의 인접리스트 처음부터 끝까지 따라가면서
						// 연결된 노드가 하나 나올 때마다 count++
		net[i].count = count;
	}
}

// Eariliest 계산 : 시작점에 출발 -> 가장 빨리 도달 가능 시간
void forward_state(head net[], int V) {
	node *ptr;

	init_stack();
	set_count_indegree(net, V);

	// initialization
	for (int i = 0; i < V; i++)
		earliest[i] = 0;

	for (int i = 0; i < V; i++) {
		if (!net[i].count)
			push(i);
	}
	for (int i = 0; i < V; i++) {
		if (!stack_empty()) {
			int j = pop();
			for (ptr = net[j].next; ptr; ptr = ptr->next) {
				int k = ptr->vertex;
				net[k].count--;
				if (!net[k].count)
					push(k);
				// MAX Operation : 가장 빨리 도착하려면, 선행 작업 중 가장 늦게 끝나는 놈을 기다려야 함
				if (earliest[k] < earliest[j] + ptr->weight)
					earliest[k] = earliest[j] + ptr->weight;
			}
		}
	}
}

void backward_state(head net[], int V) {
	node *ptr;

	init_stack();
	set_count_outdegree(net, V);

	for (int i = 0; i < V; i++) {
		latest[i] = earliest[V - 1];
	}

	for (int i = 0; i < V; i++)
		if (!net[i].count)
			push(i);

	for (int i = 0; i < V; i++) {
		if (!stack_empty()) {
			int j = pop();
			for (int l = 0; l < V; l++) {
				for (ptr = net[l].next; ptr; ptr = ptr->next) {
					if (ptr->vertex == j) {
						int k = l;
						net[k].count--;

						if (!net[k].count)
							push(k);

						// MIN Operation
						if (latest[k] > latest[j] - ptr->weight)
							latest[k] = latest[j] - ptr->weight;
					}
				}
			}
		}
	}
}

void print_critical_activity(head net[], int V) {
	printf("Edge   Early  Late  Late - Early  Threshold(?)\n");
	for (int i = 0; i < V; i++) {
		for (node *t = net[i].next; t; t = t->next) {
			int e = earliest[i];
			int l = latest[t->vertex] - t->weight;
			printf("\n<%c,%c>   %-4d   %-4d      %-4d         %s", int2name(i), int2name(t->vertex), e, l, l - e, (l - e == 0) ? "YES" : "NO");
		}
	}
	printf("\n");
}