#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20
#define INFINITE 1000

int GM[MAX_NODE][MAX_NODE];

int check[MAX_NODE];
int distance[MAX_NODE];
int parent[MAX_NODE];

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);

void print_distance(int a[], int s, int V);
void dijkstra(int a[][MAX_NODE], int s, int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjmatrix(GM, &V, &E);
	print_adjmatrix(GM, V);
	printf("\n");
	dijkstra(GM, name2int('F'), V);
	//dijkstra(GM, name2int('A'), V);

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
	int w;
	//printf("Input # of Nodes & Edges : ");
	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}

	//for (int i = 0; i < *V; i++)
	//	a[i][i] = 1;
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			// diagonal terms
			if (i == j)
				a[i][j] = 0;
			else
				a[i][j] = INFINITE;
		}
	}

	for (int i = 0; i < *E; i++) {
		//printf("Input Two Nodes consist of Edge and its weight -> ");
		fscanf(fp, "%2s %d", vertex, &w);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		a[x][y] = w;
		a[y][x] = w;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	printf("Graph -> Adjacency Matrix\n\n");
	printf(" ");
	for (int i = 0; i < V; i++)
		printf("%5c", int2name(i));
	printf("\n");
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (int j = 0; j < V; j++) {
			printf("%5d", a[i][j]);
		}
		printf("\n");
	}
}

void print_distance(int a[], int x, int V) {
	printf("%c ", int2name(x));

	for (int i = 0; i < V; i++) {
		printf("%5d", a[i]);
	}
	printf("\n");

	if (x == name2int('H')) {
		printf("\n");

		for (int i = 0; i < V; i++) {
			if (parent[i] < 0)
				printf("-\n");
			else
				printf("%c\n", int2name(parent[i]));
		}
	}
}

void dijkstra(int a[][MAX_NODE], int s, int V) {
	int x = 0;
	int y, d;
	int i, checked = 0;

	for (x = 0; x < V; x++) {
		distance[x] = a[s][x];
		if (x != s)
			parent[x] = s;
	}
	// s 방문
	check[s] = 1;
	checked++;

	print_distance(distance, s, V);

	while (checked < V) {
		x = 0;
		while (check[x])
			x++;

		for (i = x; i < V; i++) {
			if (check[i] == 0 && distance[i] < distance[x])
				x = i;
		}
		check[x] = 1;
		checked++;

		for (y = 0; y < V; y++) {
			if (x == y || a[x][y] >= INFINITE || check[y])
				continue;
			d = distance[x] + a[x][y];
			if (d < distance[y]) {
				distance[y] = d;
				parent[y] = x;
			}
		}
		print_distance(distance, x, V);
	}
}