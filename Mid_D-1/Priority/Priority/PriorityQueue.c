#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 20
#define INT_MAX 10000

typedef struct _node {
	int vertex;
	int weight;
	struct _node *next;
}node;

node *GL[MAX_NODE];
int check[MAX_NODE];

/* function prototypes */
int name2int(char c);
char int2name(int i);

void upheap(int h[], int k);
void downheap(int h[], int N, int k);
void insert(int h[], int *N, int v);
int extract(int h[], int *N);
void heap_sort(int h[], int N);
void heap_sort_IHW(int h[], int N);

/* entry point */
int main(void) {
	char str[] = "TOSORTALGORITHM";
	int N = strlen(str);
	int *a = (int *)malloc((N + 1) * sizeof(int));

	for (int i = 0; i < N; i++)
		a[i + 1] = name2int(str[i]);

	printf("\nOriginal Data\n");
	for (int i = 1; i <= N; i++)
		printf("%c ", int2name(a[i]));
	printf("\n");

	printf("\nSorted Result\n");
	heap_sort(a, N);
	for (int i = 1; i <= N; i++)
		printf("%c ", int2name(a[i]));
	printf("\n");

	free(a);


	return 0;
}

/* function definitions */
int name2int(char c) {
	return c - 'A';
}

char int2name(int i) {
	return i + 'A';
}

void upheap(int h[], int k) {
	int v = h[k];
	h[0] = INT_MAX;

	while (h[k / 2] <= v && k / 2 > 0) {
		h[k] = h[k / 2];
		k /= 2;
	}
	h[k] = v;
}

void downheap(int h[], int N, int k) {
	int v = h[k];

	while (2 * k <= N) {
		int i = k << 1;
		if (i + 1 <= N && h[i] < h[i + 1])
			i++;

		if (v >= h[i])
			break;

		h[k] = h[i];	// 나의 인덱스 : k, 자식의 인덱스 : i
		k = i;			// 내가 자식 자리로 가서 더 내려갈 자리 있는지 보기
	}
	h[k] = v;
}

void insert(int h[], int *N, int v) {
	h[++(*N)] = v;
	upheap(h, *N);
}

int extract(int h[], int *N) {
	int v = h[1];
	h[1] = h[(*N)--];
	downheap(h, *N, 1);

	return v;
}

void heap_sort(int h[], int N) {
	int hn = 0;		// # of heap nodes
	
	for (int i = 1; i <= N; i++)
		insert(h, &hn, i);
	for (int i = hn; i >= 1; i--)
		h[i] = extract(h, &hn);
}

void heap_sort_IHW(int h[], int N) {
	int hn = 0;
	//int *heap = (int *)calloc(N + 1, sizeof(int));
	int *heap = (int *)malloc((N + 1) * sizeof(int));

	for(int i = 1; i <= N; i++)
		insert(heap, &hn, i);

	for (int i = hn; i >= 1; i--)
		h[i] = extract(heap, &hn);

	free(heap);
}