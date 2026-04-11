#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];		// Adjacency List

/* Declaration */
int name2int(char c);
char int2name(int i);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

/* Main */
int main(void) {
	int V, E;
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	return 0;
}

/* Definition */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjlist(node *a[], int *V, int *E) {
	char vertex[3];
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	/* Initialization */
	for (int i = 0; i < *V; i++)
		a[i] = NULL;

	for (int i = 0; i < *E; i++) {
		node *t;
		printf("Input Two Nodes consist of Edge -> ");
		scanf("%2s", vertex);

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
		for (node *t = temp; t != NULL; t = t->next) {
			//printf("%3c", int2name(temp->vertex));
			printf("%3c", int2name(t->vertex));
		}
		//while (temp != NULL) {
		//	printf("%3c", int2name(temp->vertex));
		//	temp = temp->next;
		//}
		printf("\n");
	}
}