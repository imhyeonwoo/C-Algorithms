#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define SOURCE 'S'
#define SINK 'T'

int GM[MAX_NODE][MAX_NODE];

int queue[MAX_NODE];
int front, rear;

int Capacity[MAX_NODE][MAX_NODE];	// for capacity : Given
int Flow[MAX_NODE][MAX_NODE];		// for flow : 현재 Flow Network 저장	
int Residual[MAX_NODE][MAX_NODE];	// for residual network : Augmenting Path 찾기 위해
int check[MAX_NODE];	// for checking the visit
int parent[MAX_NODE];	// for BFS-based tree : Spanning Tree 저장
int path[MAX_NODE];		// for Augmenting Path : Residual Network에서 S->T 경로

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);

void init_queue();
int queue_empty();
void put(int k);
int get();

void clear_matrix(int a[][MAX_NODE], int V);

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int g[][MAX_NODE], int V);

void set_path();
int get_augment_path(int a[][MAX_NODE], int V, int S, int T);
void construct_residual(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V);
void network_flow(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V, int S, int T);

int calc_maximum_flow(int f[][MAX_NODE], int V, int S);
void print_graph_matching(int f[][MAX_NODE], int V);

/* main function */
int main(void) {
	int V, E;

	fp = fopen("bipartite.txt", "rt");

	input_adjmatrix(Capacity, &V, &E);	// Capacity는 Given
	fclose(fp);

	network_flow(Capacity, Flow, Residual, V, SOURCE, SINK);

	printf("Capacity Adjacency Matrix\n");
	print_adjmatrix(Capacity, V);

	printf("Flow Adjacecny Matrix\n");
	print_adjmatrix(Flow, V);

	printf("Residual Adjacency Matrix\n");
	print_adjmatrix(Residual, V);

	printf("Maximum Flow = Maximum Matching num = %d\n", calc_maximum_flow(Flow, V, SOURCE));
	
	printf("\nResult of Graph Matching\n");
	print_graph_matching(Flow, V);

	return 0;
}

/* function definitions */
int name2int(char c) {
	if (c == SOURCE)
		return 0;
	if (c == SINK)
		return 1;
	return c - 'A' + 2;
}

char int2name(int i) {
	if (i == 0)
		return SOURCE;
	if (i == 1)
		return SINK;
	return i + 'A' - 2;
}

void init_queue() {
	front = rear = 0;
}

int queue_empty() {
	return (front == rear);
}

void put(int k) {
	queue[rear] = k;
	rear = ++rear % MAX_NODE;
}

int get() {
	int i = queue[front];
	front = ++front % MAX_NODE;
	return i;
}

void clear_matrix(int a[][MAX_NODE], int V) {
	for (int i = 0; i < V; i++) {
		for (int j = 0; j < V; j++)
			a[i][j] = 0;
	}
}

void input_adjmatrix(int g[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	int w;

	fscanf(fp, "%d %d", V, E);

	// initialization
	clear_matrix(g, *V);
	for (int i = 0; i < *V; i++)
		g[i][i] = 0;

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
		printf("%4c", int2name(i));
	printf("\n");

	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		for (int j = 0; j < V; j++)
			printf("%4d", g[i][j]);
		printf("\n");
	}
	printf("\n");
}

void set_path() {
	int *temp;
	int i, count = 0;

	temp = (int *)calloc(MAX_NODE, sizeof(int));
	i = name2int(SINK);

	while (i >= 0) {
		temp[count] = i;
		i = parent[i];
		count++;
	}

	for (i = 0; i < count; i++)
		path[i] = temp[count - i - 1];

	path[i] = -1;
	free(temp);
}


int get_augment_path(int a[][MAX_NODE], int V, int S, int T) {	// a : residual network
	/* Residual Network에서 Source에서 Sink까지 갈 수 있는 경로 찾기 */
	int i;

	init_queue();

	// initialization : BFS 준비
	for (i = 0; i < V; i++) {
		check[i] = 0;	// 미방문
		parent[i] = -1;	// 부모 없음
	}

	i = name2int(S);

	if (check[i] == 0) {	// SOURCE를 queue에 넣고 방문 표시
		put(i);
		check[i] = 1;

		while (!queue_empty()) {	// queue가 빌 때까지 BFS
			i = get();	// 현재 꺼낸 정점

			// terminate condition
			if (i == name2int(T))	// BFS 도중 SINK에 도달
				break;

			for (int j = 0; j < V; j++) {
				if (a[i][j] != 0) {
					if (check[j] == 0) {
						put(j);
						check[j] = 1;
						parent[j] = i;
					}
				}
			}
		}
	}

	set_path();		// 출력의 순서 조정

	if (i == name2int(T))
		return 1;
	else
		return 0;
}

void construct_residual(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V) {
	// r = c - f  : residual = capacity - flow
	for (int i = 0; i < V; i++) {
		for (int j = 0; j < V; j++)
			r[i][j] = c[i][j] - f[i][j];
	}
}

void network_flow(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V, int S, int T) {

	// initialization
	clear_matrix(f, V);
	clear_matrix(r, V);

	construct_residual(c, f, r, V);		// 초기 residual network 생성
	// 처음 residual network은 capacity network와 같음
	// 처음 flow = 0  ->  r = c - 0 = c

	while (get_augment_path(r, V, S, T)) {	// S->T로 갈 수 있는 경로가 있는동안
		int min = INT_MAX;
		for (int i = 1; path[i] >= 0; i++)
			// augmenting path 위츼 residual capacity들을 하나씩 보면서 최솟값 찾기
			if (min > r[path[i - 1]][path[i]])
				min = r[path[i - 1]][path[i]];
		// path[] 배열에서 이웃한 두 원소가 실제 residual network에서 연결된 정점들

		for (int i = 1; path[i] >= 0; i++) {
			f[path[i - 1]][path[i]] += min;		// augmenting path 따라 flow를 min만큼 증가
			// Flow Matrix : skew-symmetric
			f[path[i]][path[i - 1]] = -f[path[i - 1]][path[i]];
		}
		construct_residual(c, f, r, V);
	}
}

int calc_maximum_flow(int f[][MAX_NODE], int V, int S) {
	int max_flow = 0;
	int source = name2int(S);

	for (int i = 0; i < V; i++) {
		if (f[source][i] > 0)
			max_flow += f[source][i];
	}

	return max_flow;
}

void print_graph_matching(int f[][MAX_NODE], int V) {
	for (int i = 2; i < V; i++) {
		for (int j = 2; j < V; j++) {
			if (f[i][j] == 1) {
				printf("%c - %c\n", int2name(i), int2name(j));
			}
		}
	}
}