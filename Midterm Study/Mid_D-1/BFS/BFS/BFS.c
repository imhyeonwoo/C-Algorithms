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

int check[MAX_NODE];
dnode *head, *tail;

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);
void visit(int i);

void init_queue();
int queue_empty();
void put(int k);
int get();

void BFS_adjmatrix(int a[][MAX_NODE], int V);
void BFS_adjlist(node *a[], int V);

/* entry point */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);
	//BFS_adjmatrix(GM, V);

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

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	printf("Input # of Nodes & Edges : ");
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}
	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		fscanf(fp, "%2s", vertex);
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
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		fscanf(fp, "%2s", vertex);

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

void visit(int i) {
	printf("Visit %c\n", int2name(i));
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

void put(int k) {
	dnode *t;
	//if ((t = (dnode*)malloc(sizeof(dnode))) == NULL) {
	//	printf("Out of Memory!!!\n");
	//	return;
	//}
	t = (dnode *)malloc(sizeof(dnode));
	if (t == NULL) {
		printf("Out of Memory!\n");
		return;
	}

	t->key = k;

	tail->prev->next = t;
	t->prev = tail->prev;

	t->next = tail;
	tail->prev = t;
}

int get() {
	dnode *t;
	int k;

	t = head->next;
	if (t == tail) {
		printf("Queue Underflow!\n");
		return -1;
	}

	k = t->key;
	
	head->next = t->next;
	t->next->prev = head;

	free(t);	// Don't Forget!!!

	return k;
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

				for (int j = 0; j < V; j++) {
					if (a[v][j] != 0) {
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

void BFS_adjlist(node *a[], int V) {
	node *t;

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

				for (t = a[v]; t != NULL; t = t->next) {
					if (check[t->vertex] == 0) {
						put(t->vertex);
						check[t->vertex] = 1;
					}
				}
			}
		}
	}
}