#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void) {
	int a;
	int* p = &a;	// 포인터 p에 a의 주소를 대입
	// 한 번 정의된 변수의 주소값은 바뀌지 않는다
	a = 2;

	printf("pointer p's value : %p \n", &a);
	printf("type int variable a's address : %p \n", p);
	//printf("%x \n", &a);


	// * 연산자
	int b;
	int* q;

	q = &b;
	b = 3;

	printf("value of b : %d \n", b);
	printf("value of *q : %d \n", *q);

	return 0;
}