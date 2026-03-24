#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_NODE 100

/* Global Adjacency Matrix */
int GM[MAX_NODE][MAX_NODE];
FILE *fp;

/* Global Adjacency List */
typedef struct _node{
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];

/* Function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

int main(void) {
	int V, E;

	// Adjacency Matrix
	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);

	// Adjacency List
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	return 0;
}

/* Function definitions */
int name2int(char c) {
	return c-'A';
}

char int2name(int i) {
	return i+'A';
}

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E){
	char vertex[3];
	int i,j,k;
	printf("\nInput Number of Node and Edge : ");
	scanf("%d %d", V, E);

	// Initialization of 2D Array
	for(i = 0; i < *V; i++) {
		for(j = 0; j < *V; j++) 
			a[i][j] = 0;
	}
	for(i = 0; i < *V; i++)
		a[i][i] = 1;	// diagonal element is 1

	printf("\nInput Two Node consist of Edge -> ");
	for(k = 0; k < *E; k++) {
		scanf("%s", vertex);
		i = name2int(vertex[0]);
		j = name2int(vertex[1]);
		// symmetric characteristics
		a[i][j] = 1;
		a[j][i] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	int i, j;

	for(i = 0; i < V; i++)
		printf("%c ", int2name(i));
	
	printf("\n");

	for(i = 0; i < V; i++) {
		printf("%3d", int2name(i));
		for(j = 0; j < V; j++)
			printf("%3d", a[i][j]);
		printf("\n");
	}
}

void input_adjlist(node *a[], int *V, int *E){
	char vertex[3];
	int i,j;
	node *t;

	printf("\nInput Number of Node and Edge : ");
	scanf("%d %d", V, E);
	// Initialization of Adjacency List
	for(i = 0; i < *V; i++)
		a[i] = NULL;

	for(j = 0; j < *E; j++) {
		printf("\nInput Two Node consist of Edge -> ");
		scanf("%s", vertex);
		i = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = a[i];
		a[i] = t;
		// for symmetry coding
		i = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->next = a[i];
		a[i] = t;
	}
}

void print_adjlist(node *a[], int V) {
	int i, j;

	printf("\n");
	for (i = 0; i < V; i++) {
		printf("%3d", int2name(i));
		// 해당 방에서 끝까지(즉, NULL 만날 때까지) 돌기
		while (a[i] != NULL) {
			printf("%3d", int2name(a[i]->vertex));
			a[i] = a[i]->next;
		}
		printf("\n");
	}
}