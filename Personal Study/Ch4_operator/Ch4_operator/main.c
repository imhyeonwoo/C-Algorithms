#include <stdio.h>

int main() {

	/* 산술 연산(Arithmetic Operations) */
	int a, b;
	a = 10;
	b = 3;

	printf("a + b = %d \n", a + b);
	printf("a - b = %d \n", a - b);
	printf("a * b = %d \n", a * b);
	printf("a / b = %d \n", a / b);		// 몫
	printf("a %% b = %d \n\n", a % b);	// 나머지

	int c = 10;
	double d = 3;
	printf("c / d : %f \n", c / d);
	printf("d / c : %f \n\n", d / c);


	/* 대입 연산자 */
	a = 3;
	a = a + 3;
	printf("a : %d \n\n", a);


	/* 더하기 1을 하는 방법들 */
	a = 1, b = 1, c = 1;
	int e = 1;
	a = a + 1;
	printf("a : %d \n", a);
	b += 1;
	printf("b : %d \n", b);
	++c;
	printf("c : %d \n", c);
	e++;
	printf("e : %d \n\n", e);

	/* 전위형(prefix) vs 후위형(postfix) */

	// ++a : prefix -> 먼저 1을 더해준 후 결과를 돌려줌
	// a++ : postfix -> 결과를 돌려준 이후 1을 더해줌
	int f = 1;
	printf("++a : %d \n", f++);

	f = 1;		// 다시 초기화
	printf("f++ : %d \n", f++);
	printf("f : %d \n\n", f);		// postfix 거친 후의 f 값은 어떻게 될까?
	// 속도는 증감연산자인 a++가 제일 빠름 (요즘 컴파일러는 a += 1 같은 것들을 자체적으로 a++로 바꿔서 컴파일한다고 함)


	/* 비트 연산자 */
	// 0x : 나는 16진수다! 라는 의미
	a = 0xAF;	// 1010 1111
	b = 0xB5;	// 1011 0101

	printf("%x \n", a & b);		// 1010 0101 : a5
	printf("%x \n", a | b);		// 1011 1111 : bf
	printf("%x \n", a ^ b);		// 0001 1010 : 1a
	printf("%x \n\n", ~a);		// 0101 0000 : ffff ff50

	printf("%x \n", a << 2);	// 1010 1111 00 -> 10 1011 1100 : 2bc
	printf("%x \n\n", b >> 3);	// 111 1011 0101 -> 

	return 0;
}