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

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	int w;

	fscanf(fp, "%d %d", V, E);

	// initialization
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			// diagonal terms : 자기 자신까지의 비용은 0
			if (i == j)
				a[i][j] = 0;
			else
				a[i][j] = INFINITE;
		}
	}

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s %d", vertex, &w);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		a[x][y] = w;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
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

void floyd(int a[][MAX_NODE], int V) {	// 모든 정점 쌍에 대해 최단 거리 shortest path를 구하는 알고리즘
	// warshall과 Dijkstra 섞인 느낌
	/*
	warshall : 갈 수 있냐/없냐 구함
	floyd : 얼마나 짧게 갈 수 있냐 구함
			x에서 k로 바로 가는 거리보다
			x -> y -> k로 돌아가는 거리가 더 짧으면
			x에서 k까지의 최단 거리를 갱신한다.
	*/
	int x, y, k;
	for (y = 0; y < V; y++) {
		for (x = 0; x < V; x++) {
			for (k = 0; k < V; k++) {
				if (a[x][y] + a[y][k] < a[x][k])
					a[x][k] = a[x][y] + a[y][k];
			}
		}
	}
}