#include <stdio.h>
/*
- 포인터로 받는 인자
- 함수의 원형
- 배열을 인자로 받기
*/

int change_val(int i) {	// 안됨
	i = 3;
	return i;
}

int change_val_p(int *pi) {
	printf(" --- in the function --- \n");
	printf("value of pi : %p \n", pi);
	printf("value that pi is pointing at : %d \n", *pi);

	*pi = 3;

	printf("--- end of the function --- \n");

	return 0;
}

// 두 변수의 값을 교환하는 함수 : swap
int swap(int a, int b) {
	int temp = a;

	a = b;
	b = temp;

	return 0;
}

// prototype of swap function
int swap_p(int *a, int *b);

int main(void) {
	int i = 0;

	printf("< variable parameter > \n");
	printf("before calling the functon i : %d \n", i);
	change_val(i);
	printf("after calling the fucntion x : %d \n\n", i);

	// using pointer as the parameter
	printf("< pointer parameter > \n");
	printf("address of the variable i : %p \n", &i);
	printf("before calling the fucntion i : %d \n", i);
	change_val_p(&i);
	printf("after calling the fucntion x : %d \n\n", i);

	/* ====== swap example ====== */
	printf("SWAP Example \n");
	int a, b;
	a = 3, b = 5;

	printf("< variable parameter > \n");
	printf("Before Swap => a : %d, b : %d \n", a, b);
	swap(a, b);
	printf("After Swap => a : %d, b ; %d \n", a, b);

	// using pointer as the parameter
	printf("< pointer parameter > \n");
	printf("Before Swap => a : %d, b : %d \n", a, b);
	// swap_p(a, b); -> 함수의 인자를 잘 확인하자 (주소 들어가야 됨)
	swap_p(&a, &b);
	printf("After Swap => a : %d, b : %d \n", a, b);

	return 0;
}

// 함수 원형(prototype) 연습
int swap_p(int *a, int *b) {
	// a, b : int형을 가리키는 포인터 변수
	int temp = *a;	// temp에 a가 가리키는 값 저장

	*a = *b;
	*b = temp;

	return 0;
}