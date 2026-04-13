#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000

typedef struct _node {
	int vertex;
	int weight;	// 추가
	struct _node *next;
}node;

int GM[MAX_NODE][MAX_NODE];	// Adjacency Matrix
node *GL[MAX_NODE];			// Adjacency List

int check[MAX_NODE];		// 방문 여부

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void upheap(int *a, int k);
void downheap(int *a, int N, int k);
void insert(int *a, int *N, int v);
int extract(int *a, int *N);
void heap_sort(int *a, int N);

/* entry point */
int main(void) {
	char str[] = "TOSORTALGORITHM";
	int a[MAX_NODE];
	int N = strlen(str);

	for (int i = 0; i < N; i++) {
		a[i + 1] = str[i];			// heap은 index 1부터
	}

	printf("Original Data : ");
	for (int i = 1; i <= N; i++)
		printf("%c ", a[i]);
	printf("\n");

	heap_sort(a, N);

	printf("Sorted Result : ");
	for (int i = 1; i <= N; i++)
		printf("%c ", a[i]);
	printf("\n");

	return 0;
}

/* function defintions */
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

	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			a[i][j] = 0;
		}
	}

	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%s", vertex);

		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int a[][MAX_NODE], int V) {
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

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	for (int i = 0; i < *V; i++)
		a[i] = 0;

	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%s", vertex);

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->next = a[x];
		a[x] = t;

		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->next = a[x];
		a[x] = t;
	}
}

void print_adjlist(node *a[], int V) {
	node *temp;
	for (int i = 0; i < V; i++) {
		printf("%c", int2name(i));
		temp = a[i];
		while (temp != NULL) {
			printf("%3c", int2name(temp->vertex));
			temp = temp->next;
		}
		printf("\n");
	}
}

void upheap(int *a, int k) {
	int v = a[k];	// 새로운 원소
	a[0] = INT_MAX;

	/* 부모가 v보다 작거나 같은 경우? */
	while (a[k / 2] <= v && k / 2 > 0) {
		a[k] = a[k / 2];
		k /= 2;
	}
	a[k] = v;
}

void downheap(int *a, int N, int k) {
	int v = a[k];
	while (k <= N / 2) {
		int i = k << 1;
		if (i < N && a[i] < a[i + 1])
			i++;
		if (v >= a[i])
			break;

		a[k] = a[i];
		k = i;
	}

	a[k] = v;
}

void insert(int *a, int *N, int v) {
	/*
	upheap을 사용하여 새 원소를 맨 뒤에 넣고,
	부모와 비교 -> 위로 올리면서 heap property 유지
	*/
	a[++(*N)] = v;
	upheap(a, *N);
}

int extract(int *a, int *N) {
	int v = a[1];
	a[1] = a[(*N)--];
	downheap(a, *N, 1);

	return v;
}

void heap_sort(int *a, int N) {
	int hn = 0;	// # of heap nodes

	/* heap construction */
	for (int i = 1; i <= N; i++)
		insert(a, &hn, a[i]);

	/* heap sort */
	for (int i = hn; i >= 1; i--)
		a[i] = extract(a, &hn);
}
