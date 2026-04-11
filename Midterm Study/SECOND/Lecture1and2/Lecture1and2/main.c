#include <stdio.h>

/* Function Prototypes*/
int a_la_russe(int a, int b);

/* Main Function */
int main(void) {
	int a = 45, b = 37;
	printf("a x b = %d\n", a * b);
	printf("a la russe(a, b) = %d\n", a_la_russe(a, b));

	return 0;
}

/* Function Implementations */
int a_la_russe(int a, int b) {
	int c = 0;
	int result = 0;

	while (a > 0) {
		if (a % 2 == 1) {
			c = b;
			//result += c;
		}
		else {
			c = 0;
		}
		a /= 2;
		b *= 2;
		result += c;
	}

	return result;
}