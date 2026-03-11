#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
/* 배열을 인자로 받아서 그 배열의 각 원소의 값을 1씩 증가시키기 */

/* function prototypes */
void add_number(int *parr);
int max_number(int *parr);

int main(void) {
	int arr[3];

	/* 사용자로부터 3개의 원소를 입력으로 받아 배열에 저장 */
	for (int i = 0; i < 3; i++) {
		printf("Enter element for arr[%d] : ", i);
		scanf("%d", &arr[i]);
	}

	printf("before adding numbers \n");
	for (int i = 0; i < 3; i++) {
		printf("%d ", arr[i]);
	}
	printf("\n");
	printf("max number before addding numbers : %d \n", max_number(arr));
	printf("\n");


	add_number(arr);

	printf("after adding numbers \n");
	for (int i = 0; i < 3; i++) {
		printf("%d ", arr[i]);
	}
	printf("\n");
	printf("max number after addding numbers : %d \n", max_number(arr));

	return 0;
}

void add_number(int *parr) {	// 인자로 배열의 포인터
	for (int i = 0; i < 3; i++) {
		parr[i]++;
	}
}

int max_number(int *parr) {
	int max = parr[0];
	for (int i = 0; i < 3; i++) {
		if (parr[i] >= max)
			max = parr[i];
		parr[i]++;		// *(parr + i) = *(parr + i) + 1
		// parr + i   ->   i번째 원소의 주소
		// *(parr + i)   ->   그 주소의 값
	}

	return max;
}