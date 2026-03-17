#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main() {
	//int a;
	//double b;

	//b = 2.4;
	//a = (int)b;
	///*
	//- 강제로 형변환(캐스팅)을 함
	//- (바꾸려는 형) 변수명
	//- b가 int로 되는 것이 아니라 계산식에서 일시적으로 int형으로 바꾼 것
	//*/
	//printf("%d \n", a);
	//printf("%f \n", b);		// 여전히 double

	//int c, d;
	//float e, f;

	//printf("Enter two numbers : ");
	//scanf("%d %d", &c, &d);

	//e = c / d;
	//f = (float)c / d;

	//printf("ratio of two numbers : %f  %f \n\n", e, f);

	/*======= 문제 1 =======*/
	/*
	임의의 실수에서 소수점 이하 두자리수만 추출하여 정수형 변수에 대입하라. 
	예를들어 사용자로부터 입력받은 실수 f 가 12.3456이라면 34만 추출한다. 
	이때 반올림은 고려하지 않아도 상관없다. 
	f 가 달러 단위의 화폐 액수라고할 때 센트 단위만 추출해내는 경우라고 생각하면 된다.
	*/

	float input;
	printf("Enter any float : ");
	scanf("%f", &input);

	int output;
	// output = 100 * (input - (int)input);	
	// 100 곱하고 소수점 버리기 -> 100으로 나눈 나머지
	output = (int)(100 * input) % 100;
	printf("output : %d \n", output);

	return 0;
}