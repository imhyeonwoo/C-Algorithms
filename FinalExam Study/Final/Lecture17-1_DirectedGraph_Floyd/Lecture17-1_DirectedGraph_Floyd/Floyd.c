#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20
#define INFINITE 1000

int GM[MAX_NODE][MAX_NODE];
FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int g[][MAX_NODE], int V);

void floyd(int a[][MAX_NODE], int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph_floyd.txt", "rt");

	input_adjmatrix(GM, &V, &E);
	printf("\nOriginal Graph\n");
	print_adjmatrix(GM, V);

	floyd(GM, V);
	printf("\nAfter Floyd Algorithm\n");
	print_adjmatrix(GM, V);

	return 0;
}

/* function definitions */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	int w;

	fscanf(fp, "%d %d", V, E);

	// initialization
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			g[i][j] = 0;
	}
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			if (i == j)
				g[i][j] = 0;
			else
				g[i][j] = INFINITE;
		}
	}

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s %d", vertex, &w);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		g[x][y] = w;
	}
}

void print_adjmatrix(int g[][MAX_NODE], int V) {
	printf(" ");
	for (int i = 0; i < V; i++)
		printf("%5c", int2name(i));
	printf("\n");
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (int j = 0; j < V; j++) {
			printf("%5d", g[i][j]);
		}
		printf("\n");
	}
}

void floyd(int a[][MAX_NODE], int V) {
	int x, y, k;
	
	for (y = 0; y < V; y++) {
		for(x = 0; x < V; x++)
			for (k = 0; k < V; k++) {
				if (a[x][y] + a[y][k] < a[x][k])
					a[x][k] = a[x][y] + a[y][k];
			}
	}
}