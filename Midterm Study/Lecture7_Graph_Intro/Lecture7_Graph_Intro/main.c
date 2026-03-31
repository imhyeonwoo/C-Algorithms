#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_NODE 100
int GM[MAX_NODE][MAX_NODE];
FILE *fp;

/* Global Adjacency List */
typedef struct _node {
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];

/* Function Prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);

int main(void) {
	int V, E;

	/* Adjacency Matrix */
	input_adjmatrix(GM, &V, &E);
	// Print Adjacency Matrix
	print_adjmatrix(GM, V);

	return 0;
}

/* Function Impelementations */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];		// string의 경우 맨 뒤에 null 존재하므로 AB 입력 시 AB\ 입력되는 것임
	printf("Input number of Node & Edge : ");
	scanf("%d %d", V, E);

	/* Initialization of 2-D Array */
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *E; j++) {
			a[i][j] = 0;
		}
	}
	// All Diagonal Terms = 1
	for (int i = 0; i < *V; i++) {
		a[i][i] = 1;
	}

	/* Edge 개수만큼 for-loop */
	for (int i = 0; i < *E; i++) {
		printf("Input two node consist of edge -> ");
		scanf("%s", vertex);

		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);

		// Symmetric Characteristics
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	int i, j;

	for (i = 0; i < V; i++)
		printf("%3c", int2name(i));

	printf("\n");

	for (i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (j = 0; j < V; j++)
			printf("%3d", a[i][j]);
		printf("\n");
	}
}

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;

}