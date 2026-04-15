#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 15

/* function prototypes */
int name2int(char c);
char int2name(int i);

void upheap(int *a, int k);
void downheap(int *a, int N, int k);
void insert(int *a, int *N, int v);
int extract(int *a, int *N);
void heap_sort(int *a, int N);

/* entry point */
int main(void) {
	char vertex[MAX + 1];      // 15글자 + '\0'
	int a[MAX + 1];            // heap sort 맞추려고 1번 인덱스부터 사용

	printf("Input Data : ");
	scanf("%15s", vertex);

	int len = strlen(vertex);

	// 1번 인덱스부터 저장
	for (int i = 1; i <= len; i++) {
		a[i] = name2int(vertex[i - 1]);
	}

	printf("Before Sort : ");
	for (int i = 1; i <= len; i++) {
		printf("%c", int2name(a[i]));
	}
	printf("\n");

	heap_sort(a, len);

	printf("After Sort  : ");
	for (int i = 1; i <= len; i++) {
		printf("%c", int2name(a[i]));
	}
	printf("\n");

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
	/* heap 배열 a의 인덱스 k 원소 올려보내기 */
	int v = a[k];
	a[0] = INT_MAX;
	
	/* v의 부모(인덱스 k/2)랑 비교해서 부모를 가능하면 끌어내리기 */
	while (a[k / 2] <= v && k / 2 > 0) {
		a[k] = a[k / 2];	// 부모를 나의 자리로 끌어내림
		k /= 2;				// 나의 "자리"를 부모 "자리"로	(swap하는거 x)
	}
	/* while문에서 내가 갈 최종자리(k) 결정됨 */

	a[k] = v;	
}

void downheap(int *a, int N, int k) {
	int v = a[k];

	while (k <= N / 2) {
		/* 현재 부모 자리에 어떤 자식을 올릴까? : 오른쪽, 왼쪽 중 더 큰 놈 */
		int i = k << 1;		// 우선 왼쪽 놈

		if (i < N && a[i] < a[i + 1])	// 오른쪽 놈이 왼쪽보다 크면???
			i++;						// 오른쪽 자식으로

		if (v >= a[i])	// v가 더 큰 자식(i 인덱스에 있는 놈)보다 크거나 같음
			break;

		a[k] = a[i];	// 나보다 큰 자식을 나의 자리로 양보
		k = i;
	}

	a[k] = v;
}

void insert(int *a, int *N, int v) {
	/* 새 원소(v)를 heap 배열의 맨 뒤에 삽입 */
	a[++(*N)] = v;

	// 방금 넣은 위치에서부터 upheap
	upheap(a, *N);		// upheap은 시작위치에서부터 "조상 경로(N/2, N/4, ... , root)"만 수정!!!
}

int extract(int *a, int *N) {
	int v = a[1];

	a[1] = a[(*N)--];

	downheap(a, *N, 1);

	return v;
}

void heap_sort(int *a, int N) {
	int heap[MAX_NODE];
	int hn = 0;

	for (int i = 1; i <= N; i++)
		insert(heap, &hn, a[i]);

	for (int i = hn; i >= 1; i--)
		a[i] = extract(heap, &hn);
}