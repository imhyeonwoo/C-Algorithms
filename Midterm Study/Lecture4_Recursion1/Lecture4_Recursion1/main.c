#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* Function Prototypes */
int factorial_non_recur(int n);
int factorial_recur(int n);
int fibonacci(int n);
void move(int from, int to);
void hanoi(int n, int from, int by, int to);

/* Main Fucntion */
int main(void) {
	int n = 5;
	printf("%d! calculated by non-recursive factorial : %d\n", n, factorial_non_recur(n));
	printf("%d! calculated by recursive factorial : %d\n", n, factorial_recur(n));

	int seq;
	printf("Input the length of you Fibonacci Sequence : ");
	scanf("%d", &seq);
	// Print Fibonacci Sequence
	for (int i = 0; i <= seq; i++) {
		printf("%d ", fibonacci(i));
	}
	printf("\n\n");

	printf("Hanoi Tower Problem\n");
	int height;
	printf("If you want to quit, input -1\n");
	while (1) {
		printf("Input the height of Hanoi Tower : ");
		scanf("%d", &height);

		if (height == -1)
			break;

		hanoi(height, 1, 2, 3);
	}

	return 0;
}

/* Function Implementations */
int factorial_non_recur(int n) {
	int result = 1;
	for (int i = 1; i <= n; i++)
		result *= i;

	return result;
}

int factorial_recur(int n) {
	/* Terminate Condtion : 0! = 1 */
	if (n == 0)
		return 1;
	/* Call myself with reduced-sized input */
	return n * factorial_recur(n - 1);
}

int fibonacci(int n) {
	/*
	Terminate Condition : n==0일 때 return 0, n==1일 때 return 1
	Call myself with reduced-size input : return fibonacci(n-1) + fibonacci(n-2)
	*/
	/* Terminate Conditions */
	if (n == 0)
		return 0;
	else if (n == 1)
		return 1;
	/* Call myself with reduced-size input */
	else
		return fibonacci(n - 1) + fibonacci(n - 2);
}

void move(int from, int to) {
	printf("Move from %d to %d\n", from, to);
}

void hanoi(int n, int from, int by, int to) {
	/* Terminate Condtion */
	if (n == 1)
		move(from, to);
	else {
		/*
		1. 먼저 위의 (n-1)개 from에서 by로 이동 (from -> to -> by) : to를 임시 보조로 사용하는 느낌
		2. n번 원판 from에서 to로 이동 (from -> by -> to) : 가장 큰 원판 1개 이동
		3. by에 있는 (n-1)개 to로 이동 (by -> from -> to)
		*/
		hanoi(n - 1, from, to, by);
		move(from, to);
		hanoi(n - 1, by, from, to);
	}
}