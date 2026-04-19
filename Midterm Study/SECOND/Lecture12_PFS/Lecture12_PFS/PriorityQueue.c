#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define INT_MAX 10000

/* function prototypes */
int name2int(int i);
char int2name(char c);

void upheap(int *a, int k);
void downheap(int *a, int N, int k);
void insert(int *a, int *N, int v);
int extract(int *a, int *N);
void heap_sort(int *a, int N);

/* main function */
int main(void) {
	char str[] = "TOSORTALGORITHM";
	int N = strlen(str);
	int *a = (int *)malloc((N + 1) * sizeof(int));

	for (int i = 1; i <= N; i++)
		a[i] = name2int(str[i - 1]);

	printf("Original Data\n");
	for (int i = 1; i <= N; i++)
		printf("%c ", int2name(a[i]));

	printf("\nSorted Data\n");
	heap_sort(a, N);
	for (int i = 1; i <= N; i++)
		printf("%c ", int2name(a[i]));

	return 0;
}

/* function definitions */
int name2int(int i) {
	return i + 'A';
}

char int2name(char c) {
	return c - 'A';
}

void upheap(int *a, int k) {
	int v = a[k];
	a[0] = INT_MAX;

	while (a[k / 2] < v && k / 2 > 0) {
		a[k] = a[k / 2];
		k /= 2;
	}
	a[k] = v;
}

void downheap(int *a, int N, int k) {
	int v = a[k];

	while (2 * k <= N) {
		int i = k << 1;
		if (i + 1 <= N && a[i] < a[i + 1])
			i++;

		/* terminate condition */
		if (v >= a[i])
			break;

		a[k] = a[i];
		k = i;
	}
	a[k] = v;
}

void insert(int *a, int *N, int v) {
	/* heap 배열 a의 가장 마지막 자리에 v 추가 후 정렬 */
	a[++(*N)] = v;
	upheap(a, *N);
}

int extract(int *a, int *N) {
	/* heap 배열 a에서 가장 큰 값(root) 추출 */
	int v = a[1];
	a[1] = a[(*N)--];
	downheap(a, *N, 1);

	return v;
}

//void heap_sort(int *a, int N) {
//	int hn = 0;	// heap size
//
//	/* heap construction */
//	for (int i = 1; i <= N; i++)		// i <= hn 아님!! -> 자주 틀림...
//		insert(a, &hn, a[i]);
//
//	/* heap sort : 오름차순 */
//	for (int i = hn; i >= 1; i--)
//		a[i] = extract(a, &hn);
//}

/* GPT ver */
void heap_sort(int *a, int N) {
	for (int k = N / 2; k >= 1; k--)
		downheap(a, N, k);

	for (int i = N; i >= 2; i--) {
		int tmp = a[1];
		a[1] = a[i];
		a[i] = tmp;
		downheap(a, i - 1, 1);
	}
}