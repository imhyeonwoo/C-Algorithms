#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100

typedef struct _node {
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];
int check[MAX_NODE];	// 방문 여부 정보 + 방문 순서 정보

int order;
int son_of_root;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void visit(int i);

void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);

int AP_recur(node *a[], int i);
void AP_search(node *a[], int V);

/* entry point */
int main(void) {
	int V, E;
	
	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	DFS_adjlist(GL, V);

	AP_search(GL, V);

	return 0;
}

/* function definitions */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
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
			printf("%3c", int2name(t->vertex));
		}
		printf("\n");
	}
}

void DFS_recur_list(node *a[], int V, int i) {
	check[i] = 1;
	visit(i);

	for (node *t = a[i]; t != NULL; t = t->next) {
		// 이미 방문했는지 체크
		if (check[t->vertex] == 0)
			DFS_recur_list(a, V, t->vertex);
	}
}

void DFS_adjlist(node *a[], int V) {
	printf("\nDFS using Adjacency List (Recursive)\n");

	for (int i = 0; i < V; i++)
		check[i] = 0;
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_list(a, V, i);
	}
}

int AP_recur(node *a[], int i) {
	int min, m;		// min : 내(i)가 갈 수 있는 가장 위 노드의 방문 순서
					// m   : 나(i)의 자식이 갈 수 있는 가장 위 노드의 방문 순서
	check[i] = min = ++order;

	/* 나로부터 인접 노드 순차적으로 방문 */
	for (node *t = a[i]; t != NULL; t = t->next) {
		/* root인 경우 자식의 개수 세기 */
		if (i == 0 && check[t->vertex] == 0)
			son_of_root++;

		/* tree edge */
		if (check[t->vertex] == 0) {
			m = AP_recur(a, t->vertex);		// 이렇게 하면 i의 자식들이 갈 수 있는 가장 위 노드의 방문 순서 알게됨

			/* 내가 갈 수 있는 곳보다 자식이 더 올라갈 수 있다면 -> 나도 거기까지 갈 수 있음 */
			//if (m < min)
			//	min = m;
			min = (m < min) ? m : min;

			/* Articulation Point인 경우 (root 경우 제외) */
			if(m >= check[i] && i != 0)
				printf("* %c %10d %30d\n", int2name(i), check[i], m);
			else
				printf("  %c %10d %30d\n", int2name(i), check[i], m);
		} 
		/* non-tree edge */
		else {
			if (check[t->vertex] < min)
				min = check[t->vertex];
		}
	}

	return min;		// 부모가 자식 subtree가 위로 어디까지 갈 수 있는지 돌려줌
}

void AP_search(node *a[], int V) {
	printf("\nFind Arculation Points\n");
	printf("Node | Order of Visit | Highest Position connected with its children\n");

	for (int i = 0; i < V; i++)
		check[i] = 0;

	order = son_of_root = 0;	

	AP_recur(a, 0);

	if (son_of_root > 1)
		printf("\n* ");
	else
		printf("  ");
	printf("%c son : %d\n", int2name(0), son_of_root);
}