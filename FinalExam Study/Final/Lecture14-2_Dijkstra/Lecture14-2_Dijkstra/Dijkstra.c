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
void print_shortest_path(int d[], int s, int V);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjmatrix(GM, &V, &E);
	print_adjmatrix(GM, V);
	printf("\n");

	dijkstra(GM, name2int('F'), V);
	print_shortest_path(distance, name2int('F'), V);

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

	fscanf(fp, "%d %d", V, E);

	// initialization
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			a[i][j] = 0;
	}

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++)
			// diagonal terms : 자기 자신까지의 비용은 0
			if (i == j)
				a[i][j] = 0;
			else
				a[i][j] = INFINITE;
	}

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s %d", vertex, &w);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		a[x][y] = a[y][x] = w;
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

void print_distance(int a[], int x, int V) {
	printf("%c ", int2name(x));

	for (int i = 0; i < V; i++)
		printf("%5d", a[i]);
	printf("\n");
}

void dijkstra(int a[][MAX_NODE], int s, int V) {
	int x = 0, y, d;
	int checked = 0;	// checked : 방문횟수 counting -> V와 같아지면 종료

	// initialization
	for (x = 0; x < V; x++) {
		distance[x] = a[s][x];	// 초기 distance : AdjMatrix에 있는 s에서 각 노드까지 거리
		if (x != s)
			parent[x] = s;
	}
	check[s] = 1;	// starting node는 바로 방문 확정
	checked++;

	printf("\nInitial Distance\n");
	print_distance(distance, s, V);
	printf("\n");

	while (checked < V) {	// 모든 정점이 방문 확정(checked == V)될 때까지 반복
		x = 0;
		while (check[x])
			x++;

		// 1. 아직 방문 확정 안된 정점 중 distance 제일 작은 점점 선택
		for (int i = x; i < V; i++) {
			if (check[i] == 0 && distance[i] < distance[x])
				x = i;
		}	// 여기서 나온 x가 distance 제일 작은 놈
		check[x] = 1;
		checked++;

		// 2. x를 거쳐서 y로 가는 비용이 더 짧아지는지 검사 : (s->x->y) < (s->y) ??
		for (y = 0; y < V; y++) {
			// 안해도되는 경우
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
	
	// print Parent
	printf("\nParent\n");
	for (int i = 0; i < V; i++) {
		// starting node
		if (i == s)
			printf("%c : -\n", int2name(i));
		else
			printf("%c : %c\n", int2name(i), int2name(parent[i]));
	}
}

void print_shortest_path(int d[], int s, int V) {
	printf("\nShortest Path from %c\n", int2name(s));
	for (int i = 0; i < V; i++)
		printf("%c -> %c : %d\n", int2name(s), int2name(i), d[i]);
}