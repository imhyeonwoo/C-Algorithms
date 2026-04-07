#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20

/* Adjacency Matrix */
int GM[MAX_NODE][MAX_NODE];

/* Adjacency List*/
typedef struct _node {
	int vertex;
	struct _node *next;
}node;

node *GL[MAX_NODE];

/* Stack */
int stack[MAX];
int top;

/* Graph Search */
int check[MAX_NODE];

/* (260407) Biconnectivity */
int son_of_root;
int order;

/* ===== Function Prototypes ====== */
int name2int(char c);
char int2name(int i);
void input_adjlist(node *a[], int *V, int *E);
void print_adjlist(node *a[], int V);

void visit(int i);
void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);

int AP_recur(node *a[], int i);
void AP_search(node *a[], int V);

/* ========== Main Function =========== */
int main(void) {
	int V, E;

	input_adjlist(GL, &V, &E);
	print_adjlist(GL, V);

	DFS_adjlist(GL, V);

	AP_search(GL, V);

	return 0;
}

/* ===== Function Implementations ====== */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjlist(int *a[], int *V, int *E) {
	char vertex[3];
	node *t;
	printf("Input Number of Nodes & Edges : ");
	scanf("%d %d", V, E);

	// head를 담는 adjacency list 행렬 초기화
	for (int i = 0; i < *V; i++)
		a[i] = NULL;
	// Edge 수만큼 입력받아 처리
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

void print_adjlist(int *a[], int V) {
	printf("\nGraph -> Adjacency List\n");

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
	printf("\n");
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}


void DFS_recur_list(node *a[], int V, int i) {
	node *t;

	check[i] = 1;
	visit(i);

	for (t = a[i]; t != NULL; t = t->next) {
		if (check[t->vertex] == 0)
			DFS_recur_list(a, V, t->vertex);
	}
}

void DFS_adjlist(node *a[], int V) {
	// Initialization
	for (int i = 0; i < V; i++)
		check[i] = 0;
	for (int i = 0; i < V; i++) {
		if (check[i] == 0)
			DFS_recur_list(a, V, i);
	}
}

int AP_recur(node *a[], int i) {
	node *t;
	int min, m;
	// min : "내가" 갈 수 있는 가장 위 노드의 방문 순서
	// m : "자식이" 갈 수 있는 가장 위 노드의 방문 순서

	check[i] = min = ++order;		/* - i를 방문
									   - (일단) 내가 갈 수 있는 최고는 나 자신 */
	
	/* 나로부터 인접 노드 순차적으로 방문 */
	for (t = a[i]; t != NULL; t = t->next) {
		/* root node의 자식 개수 세기 */
		if (i == 0 && check[t->vertex] == 0)
			son_of_root++;

		/* Tree Edge */
		if (check[t->vertex] == 0) {
			m = AP_recur(a, t->vertex);

			if (m < min)
				min = m;

			if (m >= check[i] && i != 0)
				printf("* %c %10d %30d\n", int2name(i), check[i], m);
			else
				printf("  %c %10d %30d\n", int2name(i), check[i], m);
		}
		else {
			if (check[t->vertex] < min)
				min = check[t->vertex];
		}
	}

	return min;
}


void AP_search(node *a[], int V) {
	printf("\nFind Arculation Points\n");
	printf("Node | Order of Visit | Highest Position connected with its children\n");

	node *t;

	/* Initialization */
	for (int i = 0; i < V; i++)
		check[i] = 0;
	order = son_of_root = 0;

	AP_recur(a, 0);

	/* root node 검사 결과 */
	if (son_of_root > 1)
		printf("\n* ");
	else
		printf("\n  ");
	printf("%c son : %d\n", int2name(0), son_of_root);
}