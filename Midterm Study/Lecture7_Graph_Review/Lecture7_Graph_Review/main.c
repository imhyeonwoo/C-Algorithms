#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100

/* Adjacency Matrix Global Declaration */
int GM[MAX_NODE][MAX_NODE];

/* Adjacency List Global Declaration */
typedef struct _node {
	int vertex;
	int *next;
}node;

node *GL[MAX_NODE];

/* Function Prototyped */
int name2int(char c);
char int2name(int i);
void input_adjmatrix(int *a[][MAX_NODE], int *V, int *E);
void print_adjmatrix(int *a[][MAX_NODE], int V);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

/* Main Function */
int main(void) {
	int V, E;
	//input_adjmatrix(GM, &V, &E);
	//print_adjmatrix(GM, V);

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	return 0;
}

/* Function Implementations */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjmatrix(int *a[][MAX_NODE], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	// Initialize Adjacency Matrix
	for (int i = 0; i < *V; i++) {
		for (int j = 0; j < *V; j++) {
			a[i][j] = 0;
		}
	}
	// All Diagonal Term = 1
	for (int i = 0; i < *V; i++)
		a[i][i] = 1;

	// Edge수만큼 for-loop
	for (int i = 0; i < *E; i++) {
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%s", vertex);
		/*
		vertex[0], vertex[1] 를 int로 바꾸고 adjmatrix의 각 칸에 1 넣어주기
		vertex[2]는 \0(NULL)에 해당
		*/
		int x = name2int(vertex[0]);
		int y = name2int(vertex[1]);
		/*
		a[x][y], a[y][x] 모두 1 : Symmetric Characteristic
		*/
		a[x][y] = 1;
		a[y][x] = 1;
	}
}

void print_adjmatrix(int *a[][MAX_NODE], int V) {
	for (int i = 0; i < V; i++)
		printf("%3c", int2name(i));

	printf("\n");

	// Print Adjmatrix (V x V)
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
	//scanf("%d %d", &V, &E);
	scanf("%d %d", V, E);	// V, E는 이미 int* type

	// GL Initialization (V개의 칸)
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

		/* No Direction in the Graph */
		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->next = a[x];
		a[x] = t;
	}
}

void print_adjlist(int *a[], int V) {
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