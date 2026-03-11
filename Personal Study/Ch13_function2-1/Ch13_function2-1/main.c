#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
/* 배열을 인자로 받아서 그 배열의 각 원소의 값을 1씩 증가시키기 */

/* function prototypes */
void add_number(int *parr);
int max_number(int *parr);
void descend(int *parr);
void descend_ver2(int *parr);
void print_2d_array(int parr[][4]);
void add_one(int (*parr)[4]);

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

	/* 문제1 : 10개의 원소를 입력 받고 그 원소를 큰 순으로 출력 */
	int q1[10];
	
	for (int i = 0; i < 10; i++) {
		printf("Enter elements for q1[%d] : ", i);
		scanf("%d", &q1[i]);
	}
	//descend(q1);
	//printf("\n");
	descend_ver2(q1);
	printf("\n");

	/* 문제2 : 2차원 배열의 각 원소에 1을 더하는 함수 (인자 어떤 형태?) */
	int q2[3][4] = {
		{1,2,3,4},
		{5,6,7,8},
		{9,10,11,12}
	};
	
	printf("before adding numbers \n");
	print_2d_array(q2);
	printf("\n");

	add_one(q2);
	printf("after adding numbers \n");
	print_2d_array(q2);

	return 0;
}


/* functions */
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

void descend(int *parr) {
	/*
	알고리즘 개요
	1. i=0부터 시작 -> 자기가 max라 생각
	2. 뒤에 애들(j=i+1)이랑 비교 시작
		2-1. 자기보다 크면 자기랑 위치 swap
		2-2. 자기보다 큰 애 중 처음 발견된 애를 max로 갱신
	*/
	for (int i = 0; i < 10; i++) {
		int max = parr[i];
		int temp = 0;

		for (int j = i + 1; j < 10; j++) {
			if (parr[j] >= max) {
				temp = max;
				parr[i] = parr[j];
				parr[j] = temp;

				max = parr[i];
			}
		}
	}

	printf("Descending order (ver1) : ");
	for (int i = 0; i < 10; i++) {
		printf("%d ", parr[i]);
	}
}

void descend_ver2(int *parr) {
	/*
	알고리즘 개요
	1. 최대값 위치(index) 찾기
	2. 마지막에 한 번만 swap
	*/
	for (int i = 0; i < 10; i++) {
		int max_index = i;		// 일단 자기 자신이 최대값이라 가정

		// i번째 인덱스 ~ 끝까지 중에서 가장 큰 값의 위치(인덱스) 찾기
		for (int j = i + 1; j < 10; j++) {
			if (parr[j] > parr[max_index]) {
				max_index = j;	// 더 큰 값의 위치로 갱신
			}
		}
		// 이제 진짜 max_index 찾음
		// swap할지 말지 결정 -> max_index가 여전히 i면 안해도됨
		if (max_index != i) {
			// swap(parr[i], parr[max_index])
			int temp = parr[i];
			parr[i] = parr[max_index];
			parr[max_index] = temp;
		}
	}

	printf("Descending order (ver2) : ");
	for (int i = 0; i < 10; i++) {
		printf("%d ", parr[i]);
	}
}

void print_2d_array(int parr[][4]) {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 4; j++) {
			printf("%d ", parr[i][j]);
		}
		printf("\n");
	}
}

void add_one(int (*parr)[4]) {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 4; j++) {
			parr[i][j]++;
		}
	}
}