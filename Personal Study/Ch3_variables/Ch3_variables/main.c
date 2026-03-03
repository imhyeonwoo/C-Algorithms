#include <stdio.h>

int main(void) {

	int a;
	a = 127;
	printf("value of a : %d \n", a);
	printf("a in %d decimal is %o \n", 8, a);	// %o : 8진수 출력
	printf("a in %d decimal is %d \n", 10, a);		// %d : 10진수 출력
	printf("a in %d decimal is %x \n", 16, a);		// %x : 16진수 출력

	float b = 3.141592f;	// float형이라는 것을 확실히 표현하기 위해 f를 붙여줌
	double c = 3.141592;

	printf("b : %f \n", b);
	printf("c : %f \n", c);

	printf("%f \n", 1);		// printf에서 %f를 이용해 수를 출력할 때는 소수점 붙여주기!
	printf("%f \n", 1.0);

	printf("b : %.2f \n", b);	// 소수점 2번째 자리까지만 출력
	printf("a : %5d \n", a);	// 앞에 5 공백

	return 0;
}