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

//int calc_maximum_flow(int r[][MAX_NODE], int V);
int calc_maximum_flow(int f[][MAX_NODE], int V, int S);
/*
Flow Matrix로 계산:
S -> A + S -> B = 12 + 11 = 23
이게 가장 직관적이고 정석.

Residual Matrix로 계산:
T -> C + T -> D = 19 + 4 = 23
또는 A -> S + B -> S = 12 + 11 = 23
이건 역방향 residual을 이용한 해석이라 헷갈리기 쉬움.
*/

/* main function */
int main(void) {
	int V, E;

	fp = fopen("capacity.txt", "rt");

	input_adjmatrix(Capacity, &V, &E);	// Capacity는 Given
	fclose(fp);

	network_flow(Capacity, Flow, Residual, V, SOURCE, SINK);

	printf("Capacity Adjacency Matrix\n");
	print_adjmatrix(Capacity, V);

	printf("Flow Adjacecny Matrix\n");
	print_adjmatrix(Flow, V);

	printf("Residual Adjacency Matrix\n");
	print_adjmatrix(Residual, V);

	printf("Maximum Flow = %d\n", calc_maximum_flow(Flow, V, SOURCE));

	return 0;
}

/* function definitions */
int name2int(char c) {
	if (c == SOURCE)
		return 0;
	if (c == SINK)
		return 1;
	return c - 'A' + 2;		// 'A'가 2부터 시작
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
	rear = ++rear % MAX_NODE;	// Circular Queue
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

void set_path() {	// 실제 augmenting path를 path[] 배열에 저장 -> SOURCE부터 저장되게 하기 위해
	/*
	1. parent[] 따라가면 temp[]에 거꾸로 저장
	2. temp[]를 뒤집어서 path[]에 저장
	*/
	
	int *temp;
	int i, count = 0;

	temp = (int *)calloc(MAX_NODE, sizeof(int));
	i = name2int(SINK);
	
	while (i >= 0) {
		temp[count] = i;
		i = parent[i];	// parent를 따라 거꾸로 저장
		count++;		
	}

	for (i = 0; i < count; i++)
		path[i] = temp[count - i - 1];

	path[i] = -1;	// augmenting path의 끝을 -1로 표시 (sentinel)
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

			for (int j = 0; j < V; j++) {	// 현재 꺼낸 정점 v에서 갈 수 있는 이웃 살펴보기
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

	if (i == name2int(T))	// while문이 끝났을 때 마지막으로 queue에서 꺼낸 정점 i가 SINK?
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
	/* Fork-Fulkerson 전체 반복 구조 
	- Residual Network에서 Augmenting Path 찾기
	- 그 path의 최소 residual capacity 찾기
	- 그만큼 Flow 증가
	- Residual 다시 계산
	*/
	
	// initialization
	clear_matrix(f, V);		// Flow는 모두 0으로 초기화해서 시작 : 처음에는 아무 flow도 안 보낸 상태에서 시작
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

//int calc_maximum_flow(int r[][MAX_NODE], int V) {
//	/* Residual Network에서 Maximum Flow
//	- S(SOURCE)에서 나가는 실제 flow 총합
//					or
//	- T(SINK)로 들어오는 실제 flow 총합
//	*/
//	int max_flow = 0;
//
//	// SOURCE에서 나가는걸로 계산
//	//for (int i = 0; i < V; i++)
//	//	max_flow += r[i][0];
//
//	// SINK로 들어오늘걸로 계산
//	for (int i = 0; i < V; i++)
//		max_flow += r[1][i];
//
//	return max_flow;
//}

int calc_maximum_flow(int f[][MAX_NODE], int V, int S) {
	int max_flow = 0;
	int source = name2int(S);

	for (int i = 0; i < V; i++) {
		if (f[source][i] > 0)
			max_flow += f[source][i];
	}

	return max_flow;
}