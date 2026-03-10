#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
/* 배열을 인자로 받아서 그 배열의 각 원소의 값을 1씩 증가시키기 */

/* function prototypes */
int add_number(int *parr);

int main(void) {
	int arr[3];

	/* 사용자로부터 3개의 원소를 입력으로 받아 배열에 저장 */
	for (int i = 0; i < 3; i++) {
		printf("Enter element for arr[%d] : ", i);
		scanf("%d", &arr[i]);
	}

	return 0;
}

int add_number(int *parr) {	// 인자로 배열의 포인터

}