#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20
#define INFINITE 1000		// AdjMatrix에서 no connection이면 가중치 INF

int GM[MAX_NODE][MAX_NODE];

int check[MAX_NODE];
int distance[MAX_NODE];		// 최단 비용 저장 : 시작점 s에서 각 정점까지 현재까지 알려진 최단 비용
int parent[MAX_NODE];

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);

void print_distance(int a[], int x, int V);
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

/* function implementations */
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
		a[y][x] = w;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
	printf("Graph -> Adjacency Matrix\n");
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

void print_distance(int a[], int x, int V) {	// starting node s
	printf("%c ", int2name(x));

	for (int i = 0; i < V; i++)
		printf("%5d", a[i]);
	printf("\n");

	//if (x == name2int('H')) {
	//	printf("\n");

	//	for (int i = 0; i < V; i++) {
	//		if (parent[i] < 0)
	//			printf("-\n");
	//		else
	//			printf("%c\n", int2name(parent[i]));
	//	}
	//}
}

void dijkstra(int a[][MAX_NODE], int s, int V) {
	int x = 0, y, d;
	int checked = 0;		// checked : 방문횟수 counting -> V와 같아지면 종료

	// initialization
	for (x = 0; x < V; x++) {
		distance[x] = a[s][x];	// s에서 각 정점으로 "직접" 가는 비용 저장
		if (x != s)
			parent[x] = s;		// 자명함
	}
	check[s] = 1;
	checked++;

	printf("Initial Distance\n");
	print_distance(distance, s, V);
	printf("\n");

	while (checked < V) {	// 모든 정점이 방문 확정될 때까지 반복
		/*
		2. 'x를 거쳐서' 다른 정점 y로 가는 비용이 더 짧아지는지 검사
		*/
		x = 0;
		while (check[x])
			x++;			// 비교 기준 하나 잡기(?)

		// 1. 아직 방문 확정 안된 정점 중 distance가 가장 작은 정점 x 선택
		for (int i = x; i < V; i++) {
			if (check[i] == 0 && distance[i] < distance[x])
				x = i;
		}
		check[x] = 1;
		checked++;

		// 'x(방금 방문 확정됨)를 거쳐서' 다른 정점 y로 가는 비용이 더 짧아지는지 검사
		for (y = 0; y < V; y++) {
			// 안해도되는 경우
			if (x == y || a[x][y] >= INFINITE || check[y])
				continue;

			// 남은 y 경우 : x와 연결 && 아직 방문 확정 x 상태
			d = distance[x] + a[x][y];		// 새 비용 후보
			if (d < distance[y]) {	// distance[y] : s -> y  ,  d : s -> x -> y
				distance[y] = d;
				parent[y] = x;
			}
		}
		print_distance(distance, x, V);
	}
	printf("\nParent\n");
	for (int i = 0; i < V; i++) {
		if (i == s)
			printf("%c : -\n", int2name(i));
		else
			printf("%c : %c\n", int2name(i), int2name(parent[i]));
	}
}