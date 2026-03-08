#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int print_hello() {
	printf("Hello! \n");
	return 0;	// return이 실행되면 함수는 무조건 "종료"됨 -> 함수를 호출하였던 부분을 돌아감
	printf("Print or Not \n");	// 얘는 실행 절대 안됨
}

int ret() {
	return 1000;
}

/* 문제1-1 : 마술상자1 */
int magicbox1(int x) {
	return (x + 4);
}
/* 문제1-2 : 마술상자2 */
int magicbox2(int x) {
	return (x * x * x + 2 * x);		// <math.h>의 pow(x, 3) 사용해도됨 (pow stands for power)
}
/* 문제1-3 : 마술상자3 */
int magicbox3(int x) {
	return (x * x - 3 * x + 4);
}

/* 문제3 : 1부터 n까지의 합을 구하는 함수 */
int sum(int n) {
	int result = 0;
	for (int i = 1; i <= n; i++) {
		result += i;
	}
	return result;		// n * (n + 1) / 2 도 가능하지만 for문 사용하라고 함 -> Big-O 기준으로는 줄어듦(참고)
}

/* 문제4: 소수의 개수 찾는 함수 */
// 소수 판별 함수
int is_prime(int n) {

}
int find_prime(int n) {

}

int main(void) {
	printf("Call a function : ");
	print_hello();
	printf("Call the function again : ");
	print_hello();

	// 함수는 죽어서 "리턴값"을 남긴다!
	int a = ret();		// ret() 함수를 호출하여 그 값을 변수 a에 대입하는 문장
	printf("ret() function's return value : %d \n", a);
	printf("\n");

	// 문제 1
	int x1 = 36;
	printf("Answer for the magic box1 = %d \n", magicbox1(x1));
	printf("Answer for the magic box2 = %d \n", magicbox2(3));
	printf("Answer for the magic box3 = %d \n", magicbox3(5));

	// 문제 3
	int n;
	printf("Enter n : ");
	scanf("%d", &n);
	printf("Summation from 1 to n = %d \n", sum(n));

	return 0;
}