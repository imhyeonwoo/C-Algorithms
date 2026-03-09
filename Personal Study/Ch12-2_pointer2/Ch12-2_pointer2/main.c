#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
/*
- 상수 포인터 (const int*, int* const)
- 포인터의 덧셈, 뺄셈
- 배열과 포인터와의 관계
- [ ] 연산자
*/

int main(void) {
	int a;
	char b;
	double c;

	int* pa = &a;
	char* pb = &b;
	double* pc = &c;

	printf("value of pa : %p \n", pa);
	printf("value of(pa + 1) : %p \n\n", pa + 1);
	printf("value of pb : %p \n", pb);
	printf("value of(pb + 1) : %p \n\n", pb + 1);
	printf("value of pc : %p \n", pc);
	printf("value of(pc + 1) : %p \n\n", pc + 1);


	int x;
	int* px = &x;
	int* py;

	*px = 3;
	py = px;

	printf("what pa is pointing at : %d \n", *px);
	printf("what pb is pointing at : %d \n\n", *py);


	/* 배열과 포인터 */
	int arr[10] = { 1,2,3,4,5,6,7,8,9,10 };
	int* parr;
	parr = &arr[0];

	for (int i = 0; i < 10; i++) {
		printf("Memory Address of arr[%d] : %p \n", i, &arr[i]);
		printf("Value of (parr + %d) : %p \n", i, parr + i);

		if (&arr[i] == (parr + i))
			printf(" --> Correct \n");
		else
			printf(" --> Wrong \n");
	}
	printf("\n");

	printf("%d \n", arr);
	printf("%d \n\n", &arr[0]);


	/* sizeof()로 알아보는 배열 vs 포인터 */
	printf("Sizeof(arr) : %d \n", sizeof(arr));		// int는 4byte -> 4*10 = 40byte만큼 메모리 공간 차지
	printf("Sizeof(parr) : %d \n\n", sizeof(parr));	// 대부분 컴퓨터 64bit 시스템 -> 포인터 크기 = 8byte 고정


	int array[3] = { 10, 20, 30 };

	// 아래 3개의 "값"은 동일 -> type은 다름
	printf("array : %p \n", array);			// 배열 이름 : 첫번째 원소의 주소
	printf("&array[0] : %p \n", &array[0]);	// 첫번째 주소 array[0]의 주소
	printf("&array : %p \n", &array);		// 배열 "전체"의 주소

	// type이 다르기에 차이가 나는 연산
	printf("array + 1 : %p \n", array + 1);
	printf("&array + 1 : %p \n", &array + 1);

	return 0;
}