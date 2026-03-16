#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

typedef struct {
	int i_digit[100];	// 정수 부분
	int d_digit[100];	// 소수 부분
	int i_total_digit;	// 전체 사용되고 있는 정수 부분 자리수
	int d_total_digit;	// 전체 사용되고 있는 소수 부분 자리수
	char sign;	// 부호, 0이면 양수, 1이면 음수	(0은 양수로 간주)
} Bignum;

Bignum add(Bignum a, Bignum b);
Bignum sub(Bignum a, Bignum b);
Bignum mul(Bignum a, Bignum b);
Bignum div(Bignum a, Bignum b);

int main(void) {
	char str[250];
	scanf("%s", str);

	Bignum num;

	num.i_total_digit = 0;
	num.d_total_digit = 0;

	if (str[0] == '-')
		num.sign = 1;
	else
		num.sign = 0;

	return 0;
}