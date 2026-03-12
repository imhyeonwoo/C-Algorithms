#include <stdio.h>

/* prototypes */
// 포인터 변수의 값을 바꾸는 함수
int pswap(int **ppa, int **ppb);

int main(void) {
	int a, b;
	int *pa, *pb;	// 각각 a, b를 가리키는 포인터 변수

	pa = &a;
	pb = &b;



	return 0;
}

/* functions */
int pswap(int **ppa, int **ppb) {
	int *temp = *ppa;

	printf("ppa -> %p \n", ppa);
	printf("ppb -> %p \n", ppb);

	*ppa = *ppb;
	*ppb = *temp;
}