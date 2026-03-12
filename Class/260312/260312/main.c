#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* prototypes */
int factorial(int);
int fibonacci(int);
void move(int, int);
void hanoi(int, int, int, int);

void main() {
	int n, result = 1;

	scanf("%d", &n);

	for (int i = 1; i <= n; i++) {
		result *= i;
	}
	printf("%d! = %d \n", n, result);
	// factorial using recursion
	printf("%d! = %d \n", n, factorial(n));

	// fibonacci using recursion
	for (int i = 0; i <= n; i++) {
		printf("%d ", fibonacci(i));
	}

	/* Hanoi Tower Example */
	printf("\n\nIf you want to quit, input '-1'");
	int height;

	while (1) {
		printf("\nInput the height of hanoi tower : ");
		scanf("%d", &height);

		if (height == -1)
			break;

		hanoi(height, 1, 2, 3);
	}
}

/* functions */
int factorial(int n) {
	if (n == 0)		// terminate condition
		return 1;
	else
		return n * factorial(n - 1);
}

int fibonacci(int n) {
	if (n == 0)
		return 0;
	else if (n == 1)
		return 1;
	else
		return fibonacci(n - 1) + fibonacci(n - 2);
}

void move(int from, int to) {
	printf("\nMove from %d to %d", from, to);
}

void hanoi(int n, int from, int by, int to) {
	if (n == 1)
		move(from, to);
	else {
		hanoi(n - 1, from, to, by);
		move(from, to);
		hanoi(n - 1, by, from, to);
	}
}