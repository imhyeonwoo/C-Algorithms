#include <stdio.h>

/* Function Prototypes */
int a_la_russe(int a, int b);
int gcd_minus(int a, int b);
int gcd_mod(int a, int b);
int gcd_recursive(int a, int b);

int main(void) {
	int a = 45, b = 37;
	int alr = a_la_russe(a, b);
	printf("Multiplication Using A La Russe Algorithm : %d x %d = %d\n", a, b, alr);

	printf("GCD using Minus : %d\n", gcd_minus(280, 30));
	printf("GCD using Division : %d\n", gcd_mod(280, 30));
	printf("GCD using Recursion : %d\n", gcd_recursive(280, 30));

	return 0;
}

/* Function Implementations */
int a_la_russe(int a, int b) {
	int c = 0;
	int result = 0;

	while (a > 0) {
		if (a % 2 == 1)
			c = b;
		else
			c = 0;
		a /= 2;
		b *= 2;
		result += c;
	}

	return result;
}

int gcd_minus(int a, int b) {
	while (b != 0) {
		if (a < b) {
			int temp = a;
			a = b;
			b = temp;
		}
		a -= b;
	}
	return a;
}

int gcd_mod(int a, int b) {
	while (b != 0) {
		int temp = a % b;
		a = b;
		b = temp;
	}
	return a;
}

int gcd_recursive(int a, int b) {
	// Terminate Condition
	if (b == 0)
		return a;
	// Call Myself with reduced input
	//else {
	//	if (a < b) {
	//		int temp = a;
	//		a = b;
	//		b = temp;
	//	}
	//	return gcd_recursive(b, a % b);
	//}
	return gcd_recursive(b, a % b);
}