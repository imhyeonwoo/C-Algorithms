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
void visit(int i);

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int g[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void set_count_indegree(head net[], int V);
void toposort(head net[], int V);

void set_count_outdegree(head net[], int V);
void revtoposort(head net[], int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	/* pointer로 graph를 network로 */
	for (int k = 0; k < V; k++) {
		network[k].next = GL[k];
	}

	toposort(network, V);

	revtoposort(network, V);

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
	//printf("Visit %c\n", int2name(i));
	printf("%c ", int2name(i));
}

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	//printf("Input # of Nodes and Edges : ");
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			g[i][j] = 0;
	}

	for (int i = 0; i < *V; i++)
		g[i][i] = 1;

	for (int i = 0; i < *E; i++) {
		//printf("Input Two Nodes consisting of Edge -> ");
		fscanf(fp, "%2s", vertex);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);

		g[x][y] = 1;
	}
}

void print_adjmatrix(int g[][MAX_NODE], int V) {
	printf(" ");
	for (int i = 0; i < V; i++)
		printf("%3c", int2name(i));
	printf("\n");

	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (int j = 0; j < V; j++)
			printf("%3d", g[i][j]);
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
	int count;
	node *t;
	for (int i = 0; i < V; i++) {
		count = 0;
		for (int j = 0; j < V; j++) {
			for (t = net[j].next; t; t = t->next)
				if (t->vertex == i)					// 강의자료 오타 부분 수정 부분
					count++;
			net[i].count = count;
		}
	}
}

void toposort(head net[], int V) {
	printf("\nTopological Sort Result : ");
	node *ptr;
	init_stack();

	set_count_indegree(net, V);

	for (int i = 0; i < V; i++)
		if (!net[i].count)
			push(i);
	for (int i = 0; i < V; i++) {
		if (stack_empty())
			return -1;
		else {
			int v = pop();
			printf("%c ", int2name(v));		// visit
			for (ptr = net[v].next; ptr; ptr = ptr->next) {
				int k = ptr->vertex;
				net[k].count--;
				if (!net[k].count)
					push(k);
			}
		}
	}
}

void set_count_outdegree(head net[], int V) {
	int count = 0;
	node *t;
	for (int i = 0; i < V; i++) {
		count = 0;
		for (t = net[i].next; t; t = t->next)
			count++;
		net[i].count = count;
	}
}

void revtoposort(head net[], int V) {
	printf("\nReverse Topological Sort Result : ");
	node *ptr;
	init_stack();

	set_count_outdegree(net, V);

	for (int i = 0; i < V; i++)
		if (!net[i].count)
			push(i);
	for (int i = 0; i < V; i++) {
		if (stack_empty())
			return -1;
		else {
			int j = pop();
			printf("%c ", int2name(j));		// visit
			for (int k = 0; k < V; k++) {
				for (ptr = net[k].next; ptr; ptr = ptr->next) {
					if (ptr->vertex == j) {
						net[k].count--;
						if (!net[k].count)
							push(k);
					}
				}
			}
		}
	}		
}