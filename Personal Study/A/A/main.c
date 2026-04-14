#include <stdio.h>

/* function prototypes */
int a_la_russe(int a, int b);
int gcd_minus(int a, int b);
int gcd_mod(int a, int b);
int gcd_recur(int a, int b);

/* entry point */
int main(void) {
	int a = 45, b = 37;
	printf("%d\n", a_la_russe(a, b));
	printf("%d\n", gcd_minus(280, 30));
	printf("%d\n", gcd_mod(280, 30));
	printf("%d\n", gcd_recur(280, 30));

	return 0;
}

/* function definitions */
int a_la_russe(int a, int b) {
	int c;
	int result = 0;

	while (a > 0) {
		if (a % 2 == 1) {
			c = b;
		}
		else {
			c = 0;
		}
		//a /= 2;
		//b *= 2;
		a = a >> 1;
		b = b << 1;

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
	/* GCD(A,B) = GCD(mod(A,B),B) , mod(A,B) = A % B*/
	/* (a,b) <- (b, a%b) */
	while (b != 0) {
		int temp = a % b;
		a = b;
		b = temp;
	}
	return a;
}

int gcd_recur(int a, int b) {
	/* Terminate Condition */
	if (b == 0)
		return a;
	else
		return gcd_recur(b, a % b);
}