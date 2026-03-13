// 2차원 배열의 각 원소를 1씩 증가시키는 함수
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* Function Prototypes */
void add1_element(int arr[][2], int row);
void add1_pointer(int (*)[2], int);
void print_2d_arr(int (*)[2], int);

int main(void) {
	int arr[3][2];

	// Input elements for the array
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 2; j++) {
			printf("Input element for arr[%d][%d] : ", i, j);
			scanf("%d", &arr[i][j]);
		}
	}
	printf("\n");
	print_2d_arr(arr, 3);
	printf("\n");

	add1_element(arr, 3);
	print_2d_arr(arr, 3);
	printf("\n");

	add1_pointer(arr, 3);
	print_2d_arr(arr, 3);

	return 0;
}

/* Function Implementations */
void add1_element(int arr[][2], int row) {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < 2; j++) {
			arr[i][j]++;
		}
	}
}

void add1_pointer(int (*arr)[2], int row) {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < 2; j++) {
			*(*(arr + i) + j) += 1;
			// *(*(arr + i) + j)++;	 ->	 틀림 : 연산자 우선 순위 : ++ > *		->		Compiler : *( (*(arr + i) + j)++ )
			// (*(*(arr + i) + j))++ 는 가능
		}
	}
}

void print_2d_arr(int (*arr)[2], int row) {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < 2; j++) {
			printf("%d  ", arr[i][j]);
		}
		printf("\n");
	}
}