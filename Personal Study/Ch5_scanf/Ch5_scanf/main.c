#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main() {
	double celsius;

	printf("Convert Celsius to Fahrenheit Program \n");
	printf("Enter the temperature in Celsius : ");
	scanf("%lf", &celsius);		// 섭씨 온도 입력 받기

	double fahrenheit;
	//fahrenheit = 9 * celsius / 5 + 32;
	fahrenheit = (9.0 / 5.0) * celsius + 32;

	printf("%f -> %f \n", celsius, fahrenheit);

	return 0;
}