#include <stdio.h>

int a_la_russe(int a, int b) {
	int c = 0;
	while (a > 0) {
		if (a % 2 == 1)
			c += b;
		a  = a >> 1;
		b = b << 1;
	}

	return c;
}

int GCD_minus(int a, int b) {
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

int GCD_mod(int a, int b) {
	while (b != 0) {
		int t = a % b;
		a = b;
		b = t;
	}
	return a;
}

int GCD_recur(int a, int b) {
	/* terminate condition */
	if (b == 0)
		return a;
	else
		return GCD_recur(b, a % b);
}

int main(void) {
	printf("a la russe(45, 37) = %d\n", a_la_russe(45, 37));
	printf("gcd_minus(280, 30) = %d\n", GCD_minus(280, 30));
	printf("gcd_mod(280, 30) = %d\n", GCD_mod(280, 30));
	printf("gcd_recur(280,30) = %d\n", GCD_recur(280, 30));

	return 0;
}