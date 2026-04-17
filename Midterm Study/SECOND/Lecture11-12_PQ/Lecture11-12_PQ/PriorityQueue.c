#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000

typedef struct _node {
	int vertex;
	int weight;
	struct _node *next;
}node;

node *GL[MAX_NODE];

int check[MAX_NODE];	// 방문 여부 + 우선순위

/* function prototypes */
int name2int(char c);
char int2name(int i);

void upheap(int *a, int k);		// a : heap array, k : 새 삽입된 원소의 인덱스
void downheap(int *a, int N, int k);	// N : heap size, k : downheap 시작 위치
void insert(int *a, int *N, int v);		// N은 값이 바뀌므로 포인터, v : 새로 삽입할 "값" : heap 배열 맨 뒤에 삽입
int extract(int *a, int *N);			// heap에서 최댓값(root) 꺼내기
void heap_sort(int *a, int N);			// a: 정렬시키고 싶은 배열, N : 정렬해야할 데이터 수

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

void upheap(int *a, int k) {
	int v = a[k];	// 새로 삽입할 원소
	a[0] = INT_MAX;	// sentinel

	/* 새로 삽입된 원소는 가장 끝에 */
	/* v가 들어갈 자리를 위쪽으로 계속 탐색 */
	/* 부모를 끌어내리기 */
	while (a[k / 2] <= v && k / 2 > 0) {
		a[k] = a[k / 2];
		k /= 2;
	}
	a[k] = v;
}

void downheap(int *a, int N, int k) {
	int v = a[k];	// 아래로 내려보낼 원소

	/* k가 internal node인 동안만 : 왼쪽 자식(2k)이라도 존재해야함 => 2k <= N */
	/* 더 큰 자식을 나의 자리로 양보 */
	while (k <= N / 2) {
		// 왼쪽 자식부터
		int i = k << 1;
		// 오른쪽 자식이 더 큰지 확인 : i < N은 오른쪽 자식이 있을 조건
		if (i < N && a[i] < a[i + 1])
			i++;

		/* Terminate Condition */
		if (v >= a[i])	// v가 더 큰 자식보다 큼 (Heap Property 만족)
			break;

		a[k] = a[i];	// 나의 자리를 더 큰 자식에게 양보...
		k = i;	// 더 큰 자식을 부모 자리로 올렸으므로, v가 들어갈 다음 후보 위치를 자식 자리 i로 내림
	}	
	/* while문 탈출 -> v가 들어갈 위치(k) 찾음 */

	a[k] = v;
}

void insert(int *a, int *N, int v) {
	/* 새 원소(v)를 배열 가장 뒤에 삽입 */
	a[++(*N)] = v;

	upheap(a, *N);
}

int extract(int *a, int *N) {
	/* root */
	int v = a[1];

	/* 가장 작은 애 root로 올려보내고 다시 내리기 */
	a[1] = a[(*N)--];	// root 빠져서 heap size 1 줄이기까지
	downheap(a, *N, 1);

	return v;
}

void heap_sort(int *a, int N) {
	int hn = 0;		// 현재 heap 크기
	int *heap = (int *)malloc((N + 1) * sizeof(int));

	/* heap construction */
	for (int i = 1; i <= N; i++)
		insert(heap, &hn, a[i]);
	/* insert할 때마다 upheap해주는데 왜 정렬 x?
	   - 전역 정렬 x
	   - 국소 정렬 o : 국소적인 대소관계만 맞춰짐
	   - heap property : 임의의 두 (부모, 자식) 관계만 보는 것임 (부모 > 자식)
	*/
	
	/* heap sort */
	for (int i = hn; i >= 1; i--)
		a[i] = extract(heap, &hn);

	free(heap);
}