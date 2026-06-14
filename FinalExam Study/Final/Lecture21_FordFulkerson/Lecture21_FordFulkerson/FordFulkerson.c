#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define SOURCE 'S'
#define SINK 'T'

int GM[MAX_NODE][MAX_NODE];

int queue[MAX_NODE];
int front, rear;

int Capacity[][MAX_NODE];	// for Capacity : Given
int Flow[][MAX_NODE];		// for Flow : 현재 Flow Network 저장
int Residual[][MAX_NODE];	// for Residual -> 이것으로 Augmenting Path 찾을 것
int check[MAX_NODE];		// for checking the visit
int parent[MAX_NODE];		// for BFS-based Tree
int path[MAX_NODE];			// for Augmenting Path

FILE *fp;

/* function prototypes */
int name2int(char c);
char int2name(int i);

void init_queue();
int queue_empty();
void put(int k);
int get();

void clear_matrix(int a[][MAX_NODE], int V);

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);

void set_path();
int get_augment_path(int a[][MAX_NODE], int V, int S, int T);
void construct_residual(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V);
void network_flow(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V, int S, int T);

int calc_maximum_flow(int f[][MAX_NODE], int V, int S);

/* main function */
int main(void) {


	return 0;
}

/* function definitions */
int name2int(char c) {
	if (c == SOURCE) return 0;
	if (c == SINK) return 1;
	return c - 'A' + 2;
}

char int2name(int i) {
	if (i == 0) return SOURCE;
	if (i == 1) return SINK;
	return i + 'A' + 2;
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
	int i;
	i = queue[front];
	front = ++front % MAX_NODE;
}

void clear_matrix(int a[][MAX_NODE], int V) {
	for (int i = 0; i < V; i++)
		for (int j = 0; j < V; j++)
			a[i][j] = 0;
}

void input_adjmatrix(int a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	int w;

	fscanf(fp, "%d %d", V, E);

	clear_matrix(a, V);

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s %d", vertex, &w);
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		a[x][y] = w;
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
	int i;
	int count = 0;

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

int get_augment_path(int a[][MAX_NODE], int V, int S, int T) {
	int i, j;
	init_queue();

	// initialization
	for (i = 0; i < V; i++) {
		check[i] = 0;
		parent[i] = -1;
	}

	i = name2int(S);

	if (check[i] == 0) {
		put(i);
		check[i] = 1;

		while (!queue_empty()) {
			i = get();
			
			// terminate condition
			if (i == name2int(T))
				break;

			for (j = 0; j < V; j++) {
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

	set_path();

	if (i == name2int(T))
		return 1;
	else
		return 0;
}

void construct_residual(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V) {
	for (int i = 0; i < V; i++)
		for (int j = 0; j < V; j++)
			r[i][j] = c[i][j] - f[i][j];
}

void network_flow(int c[][MAX_NODE], int f[][MAX_NODE], int r[][MAX_NODE], int V, int S, int T) {
	// initialization
	clear_matrix(f, V);
	clear_matrix(r, V);

	construct_residual(c, f, r, V);

	while (get_augment_path(r, V, S, T)) {
		int min = INT_MAX;
		for (int i = 1; path[i] >= 0; i++) {
			min = r[path[i - 1]][path[i]];
			if (min > r[path[i - 1]][path[i]])
				min = r[path[i - 1]][path[i]];
		}

		for (int i = 1; i < path[i] >= 0; i++) {
			f[path[i - 1]][path[i]] += min;
			f[path[i]][path[i - 1]] = -f[path[i - 1]][path[i]];
		}
		construct_residual(c, f, r, V);
	}
}

int calc_maximum_flow(int f[][MAX_NODE], int V, int S) {

}