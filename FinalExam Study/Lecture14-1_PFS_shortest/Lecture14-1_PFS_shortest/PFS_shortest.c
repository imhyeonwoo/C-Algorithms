#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000
#define UNSEEN (-INT_MAX)

typedef struct _node {
	int vertex;
	int weight;
	struct _node *next;
}node;

FILE *fp;
node *G[MAX_NODE];
int check[MAX_NODE];	// 정점 상태 + 우선순위 값
int parent[MAX_NODE];	// parent[자식정점 index] = 부모정점 index;

int heap[MAX_NODE];
int nheap;

/* function prototypes */
int name2int(char c);
char int2name(int i);
void input_adjlist(node *g[], int *V, int *E);
void print_adjlist(node *g[], int V);
void visit(int i);

void upheap(int h[], int k);
void downheap(int h[], int k);

void pq_init();
int pq_empty();
int pq_extract(int h[]);
void adjust_heap(int h[], int n);
int pq_update(int h[], int v, int p);
void print_heap(int h[]);

void PFS_adjlist(node *g[], int V);						// 전체를 싼 비용으로 연결하는 트리 생성
void shortest_adjlist(node *g[], int start, int V);		// 시작점(start)에서 각 정점까지의 최단거리 구하기
void print_tree(int parent[], int n);

/* main function */
int main(void) {
	int V, E;
	fp = fopen("graph.txt", "rt");

	input_adjlist(G, &V, &E);
	printf("Original Graph\n");
	print_adjlist(G, V);

	printf("\nVisit order of MST\n");
	PFS_adjlist(G, V);
	print_tree(parent, V);

	printf("Shortest Path from \"F\"\n");
	shortest_adjlist(G, name2int('F'), V);
	
	print_tree(parent, V);

	fclose(fp);

	return 0;
}

/* function implementations */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void input_adjlist(node *g[], int *V, int *E) {
	char vertex[3];
	int w;
	node *t;

	fscanf(fp, "%d %d", V, E);

	for (int i = 0; i < *V; i++)
		g[i] = NULL;

	for (int i = 0; i < *E; i++) {
		fscanf(fp, "%2s %d", vertex, &w);

		int x = name2int(vertex[0]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[1]);
		t->weight = w;
		t->next = g[x];
		g[x] = t;

		x = name2int(vertex[1]);
		t = (node *)malloc(sizeof(node));
		t->vertex = name2int(vertex[0]);
		t->weight = w;
		t->next = g[x];
		g[x] = t;
	}
}

void print_adjlist(node *g[], int V) {
	for (int i = 0; i < V; i++) {
		printf("%c : ", int2name(i));
		for (node *t = g[i]; t != NULL; t = t->next)
			printf("-> %c:%d ", int2name(t->vertex), t->weight);
		printf("\n");
	}
}

void visit(int i) {
	printf("Visit %c\n", int2name(i));
}

void upheap(int h[], int k) {
	int v = h[k];	// 새로 삽입된 원소

	/*
	- 부모가 v보다 작거나 같음 -> Ground Rule 깨짐
		-> 부모를 아래로 내리고
		-> v가 들어가 자리를 위쪽으로 계속 탐색
	*/
	while (k / 2 > 0 && check[h[k / 2]] < check[v]) {
		h[k] = h[k / 2];	// 부모(k/2)를 현재 칸(k)으로
		k /= 2;				// v가 올라갈 다음 후보 위치 = 기존 부모의 위치인 k/2
	}
	h[k] = v;				// 찾은 최종 위치에 v 저장
}

void downheap(int h[], int k) {
	int v = h[k];	// 아래로 내려보낼 원소

	while (2 * k <= nheap) {
		int i = k << 1;
		/*
		오른쪽 자식(i+1)도 존재
		오른쪽 자식 > 왼쪽 자식(i)
		-> 더 큰 자식 선택해야하므로 i를 오른쪽 자식으로
		*/
		if (i + 1 <= nheap && check[h[i]] < check[h[i + 1]])
			i++;

		// terminate condition : v가 더 큰 자식보다 크거나 같으면 -> 현재 위치에 두어도 OK -> 종료
		if (check[v] >= check[h[i]])
			break;

		h[k] = h[i];	// 더 큰 자식을 부모 자리로 끌어올리기
		k = i;			// v가 내려갈 다음 후보 위치로 이동
	}
	h[k] = v;
}

void pq_init() {
	nheap = 0;
}

int pq_empty() {
	return (nheap == 0);
}

int pq_extract(int h[]) {	// priority queue(heap)에서 priority 가장 높은 정점 추출
	int v = h[1];
	h[1] = h[nheap--];
	downheap(h, 1);

	return v;
}

void adjust_heap(int h[], int n) {	// heap 전체를 heap 조건에 맞게 재정렬
	for (int k = n / 2; k >= 1; k--)	// 모든 internal 노드들(자식 있는 노드들)에 대해서 정렬
		downheap(h, k);
}

int pq_update(int h[], int v, int p) {
	// heap 배열 안의 v 노드의 우선순위를 가능하면 p로 반영하라
	// case1 : 아직 PQ에 들어가본적 없는 애
	if (check[v] == UNSEEN) {
		h[++nheap] = v;
		check[v] = p;
		upheap(h, nheap);
		return 1;
	}
	// case2 : 이미 PQ에 있는 경우
	else {
		// case2-1 : 확정 방문 x 경우
		if (check[v] < p) {
			check[v] = p;
			adjust_heap(h, nheap);
			return 1;
		}
		// case2-2 : 이미 좋아
		else
			return 0;
	}
}

void print_heap(int h[]) {
	printf("\n");
	for (int i = 1; i <= nheap; i++)
		printf("%c:%d ", int2name(h[i]), check[h[i]]);
}

void PFS_adjlist(node *g[], int V) {	// 중간고사 범위
	node *t;
	int cost = 0;

	pq_init();
	for (int i = 0; i < V; i++) {
		check[i] = UNSEEN;
		parent[i] = 0;
	}

	for (int i = 0; i < V; i++) {
		if (check[i] == UNSEEN) {
			parent[i] = -1;
			pq_update(heap, i, UNSEEN);

			while (!pq_empty()) {
				print_heap(heap);	// 현재 heap 상태 출력
				int v = pq_extract(heap);	// heap의 root 추출

				check[v] = -check[v];	// 방문 확정
				visit(v);

				/* 현재 정점 v에 인접한 정점들 조사 -> 앞으로 방문할 후보들(PQ) 갱신 */
				for (t = g[v]; t != NULL; t = t->next) {
					if (check[t->vertex] < 0) {		// 방문 확정 x 애들
						if (pq_update(heap, t->vertex, -t->weight))
							parent[t->vertex] = v;
						/*
						pq_update가 성공 : parent를 갱신
						의미 :
							- 그 정점을 처음 발견
							- 더 좋은 경로를 찾음
						*/
					}
				}
			}
		}
	}

	for (int i = 0; i < V; i++) {
		if (parent[i] != -1)
			cost += check[i];
	}

	printf("\nMinimum cost : %d\n", cost);
}

/* PFS 방식으로 구현한 최단경로 알고리즘 */
void shortest_adjlist(node *g[], int start, int V) {
	node *t;
	pq_init();

	// initialization
	for (int i = 0; i < V; i++) {
		check[i] = UNSEEN;
		parent[i] = 0;
	}

	int v= start;
	if (check[v] == UNSEEN) {
		parent[v] = -1;
		pq_update(heap, v, 0);	// start에서 start까지의 누적 비용은 0이기 때문
		while (!pq_empty()) {
			print_heap(heap);
			v = pq_extract(heap);
			check[v] = -check[v];	// convert fringe vertex(후보 정점) -> tree vertex(방문 확정 정점)
			visit(v);

			for (t = g[v]; t != NULL; t = t->next) {
				if (check[t->vertex] < 0)
					if (pq_update(heap, t->vertex, -(t->weight + check[v])))
						parent[t->vertex] = v;
				/*
				start -> v -> 이웃정점 비용 계산
				check[v] : start에서 현재 정점 v까지의 확정된 비용
				새로운 후보 비용 : (start -> v까지의 비용) + (v -> v 이웃까지의 비용)  =>  누적 비용
				*/
			}
		}
	}

	printf("\nShortest cost from %c\n", int2name(start));
	for (int i = 0; i < V; i++) {
		printf("%c : %d\n", int2name(i), check[i]);
	}
}

void print_tree(int parent[], int n) {
	printf("\n");
	printf("\n son   ");

	for (int i = 0; i < n; i++)
		printf("%c ", int2name(i));

	printf("\n--------------------------------\n");
	printf("parent ");
	for (int i = 0; i < n; i++) {
		if (parent[i] < 0)
			printf("- ");
		else
			printf("%c ", int2name(parent[i]));
	}
	printf("\n");
}