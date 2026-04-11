#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_NODE 100
int GM[MAX_NODE][MAX_NODE];		// Adjacency Matrix

/* ===== Declarations ===== */
int name2char(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);

/* ===== Main ===== */
int main(void) {
	int V, E;
	input_adjmatrix(GM, &V, &E);
	print_adjmatrix(GM, V);

	return 0;
}

/* ===== Definitions ===== */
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

	/* Initialization */
	for (int i = 0; i < MAX_NODE; i++) {
		for (int j = 0; j < MAX_NODE; j++)
			a[i][j] = 0;
	}

	/* Diagonal Terms */
	for (int i = 0; i < MAX_NODE; i++)
		a[i][i] = 1;

	/* Input Node Pair consist of Edge */
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);
		
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);

		/* Symmetric */
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	printf("Graph -> Adjacency Matrix\n");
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