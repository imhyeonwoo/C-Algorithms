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
	int v = a[k];	// 새로 삽입된 원소 저장 (손에 들고 있기)
	a[0] = INT_MAX;	// sentinel : root 위로 못 올라가게 감시

	/*
	- 부모가 v보다 작거나 같음 -> Ground Rule 깨짐
		-> 부모를 아래로 내리고
		-> v가 들어가 자리를 위쪽으로 계속 탐색
	*/
	while (a[k / 2] <= v && k / 2 > 0) {
		a[k] = a[k / 2];	// 부모(k/2)를 현재 칸(k)으로
		k /= 2;				// v가 올라갈 다음 후보 위치 = 부모 위치(k/2)
	}
	a[k] = v;		// 찾은 최종 위치에 v 저장
}

void downheap(int *a, int N, int k) {
	int v = a[k];	// 아래로 내려보낼 원소

	/*
	현재 k가 internal node인 동안 반복
	- k <= N/2 이면 적어도 왼쪽 자식은 존재
	*/
	while (k <= N / 2) {
		int i = k << 1;		// 왼쪽 자식 index = 2*k

		/*
		오른쪽 자식(i+1)도 존재
		오른쪽 자식 > 왼쪽 자식(i)
		-> 더 큰 자식 선택해야하므로 i를 오른쪽 자식으로
		*/
		if (i < N && a[i] < a[i + 1])
			i++;

		/*
		v가 더 큰 자식보다 크거나 같으면
		-> 현재 위치에 두어도 OK -> 종료
		*/
		if (v >= a[i])
			break;

		a[k] = a[i];	// 더 큰 자식을 부모 자리로 끌러올리기
		k = i;			// v가 내려갈 다음 후보 위치로 이동
	}

	a[k] = v;	// 찾은 최종 위치에 v 저장
}

void insert(int *a, int *N, int v) {
	/* 새 원소를 heap의 맨 뒤에 삽입 */
	a[++(*N)] = v;

	/*
	삽입 직후 -> heap property 꺠질 수 있으므로
	upheap 사용 -> 부모와 비교하며 (위로 올려) 복구
	*/
	upheap(a, *N);
}

int extract(int *a, int *N) {
	int v = a[1];	// root = max heap에서 가장 큰 값, 반환용

	/*
	root 제거 -> 마지막 원소를 root로
	*/
	a[1] = a[(*N)--];

	/*
	새 root에서 heap property 꺠질 수 있으므로
	downheap 사용 -> 아래로 내려가며 복구
	*/
	downheap(a, *N, 1);
}

void heap_sort(int *a, int N) {
	int hn = 0;	// 현재 heap에 있는 원소 개수

	/*
	<heap construction>
	입력 데이터 a[1]~a[N]을 하나씩 insert
	-> 매 삽입마다 upheap 수행
	-> max heap 생성(construct)
	*/
	for (int i = 1; i <= N; i++)
		insert(a, &hn, a[i]);

	/*
	<heap sort>
	max heap에서 root를 하나씩 extract
	-> 큰 값부터 순서대로 나옴
	-> 배열의 뒤쪽부터 채움 -> 최종적으로 오름차순 정렬
	*/
	for (int i = hn; i >= 1;i--)
		a[i] = extract(a, &hn);
}
