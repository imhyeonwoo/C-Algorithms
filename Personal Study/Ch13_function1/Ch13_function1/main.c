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
// 소수 판별 함수 (매개변수 num이 소수인지 판별)
int is_prime(int num) {
	if (num < 2)
		return 0;
	for (int i = 2; i < num; i++) {
		if (num % i == 0)
			return 0;
	}
	return 1;
}
// 1부터 n까지의 소수의 개수를 구하는 함수
int count_prime(int n) {
	int count = 0;
	for (int i = 1; i <= n; i++) {
		if (is_prime(i) == 1)
			count++;
	}
	return count;
}

/* 문제5 : 특정한 수 N 을 입력받아서 N 을 소인수분해한 결과가 출력 */
/*
- 2부터 시작해서 나눌 수 있으면 계속 나누기 : n % i == 0 -> n = n / i
- 나눌 수 없으면 다음 숫자로
- n이 1이 될 때까지 반복
*/
void factorize(int n) {
	for (int i = 2; i <= n; i++) {
		while (n % i == 0) {
			printf("%d", i);
			n = n / i;

			if (n != 1)
				printf(" x ");
		}
	}
}

/* 문제6 : int function(int *arg) 와 같은 함수가 무엇을 뜻하는지 생각해보기 */
// int형 변수 arg의 주소를 입력으로
int function(int* arg) {
	// 예시 : 변수 값 일기
	return *arg + 10;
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

	// 문제 3 : 1 부터 n 까지의 합을 구하는 함수를
	int n;
	printf("Enter n : ");
	scanf("%d", &n);
	printf("Summation from 1 to %d : %d \n", n, sum(n));

	// 문제 4 : N 값을 입력 받아서 1 부터 N 까지의 소수의 개수를 출력
	printf("Number of prime numbers between 1 to %d : %d \n", n, count_prime(n));

	// 문제 5 : N 값을 입력 받아서 소인수분해 결과 출력
	printf("Factorize Result of %d : ", n);
	factorize(n);
	printf("\n\n");

	// 문제 6
	int x = 5;
	int* px;
	px = &x;

	printf("value of x : %d \n", x);						// 일반 변수 x의 값
	printf("value of *px : %d \n", *px);					// 포인터 px가 가리키는 값 -> x
	printf("value of px : %p \n", px);						// 포인터 px에 저장된 주소 -> &x
	printf("value of (x + 10) : %d \n", x + 10);			// x 값에 10을 더한 결과
	printf("value of function(&x) : %d \n", function(&x));  // x의 주소 전달 (직접 주소 전달)
	printf("value of function(px) : %d \n", function(px));  // px에 저장된 주소 전달 (간접 전달)

	return 0;
}