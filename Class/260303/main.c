#include <stdio.h>

int main() {

	/* a la russe algorithm */
	/*
	(1) if A is odd, copy B to C (B의 값을 C에 복사하라)
	(2) A = A/2 (integer devision), B = B*2
	(3) repeat 1, 2 until A becomes 1 & summing up all C values
	*/

	int a, b;
	a = 45, b = 37;

	int c = 0;	// 더해질 값(결과)을 누적하는 변수

	while (a > 0) {
		if (a % 2 == 1) {	// a가 odd일 조건 (2로 나눈 나머지가 1)
			c += b;		// "copy B to C" + "summing up all C values"
		}
		//a = a / 2;
		//b *= 2;
		a = a >> 1;
		b = b << 1;
	}

	/*
	bit shift(<<, >>)는 CPU 입장에서 한 번의 shift 명령어로 처리됨
	*/

	printf("result = %d \n", c);
	printf("comparing with a x b = %d \n", 45 * 37);

	return 0;
}