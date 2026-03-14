#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* Function Prototypes */
void evaluation(int (*)[3], int);
int factorial(int);
double add(double a, double b);
double sub(double a, double b);
double mul(double a, double b);
double div(double a, double b);
void clear(double *result);

int main(void) {
	// 문제1
	//int grade[5][3];
	//for (int i = 0; i < 5; i++) {
	//	printf("Input Student %d's Scores (Math, Kor, Eng) : \n", i + 1);
	//	for (int j = 0; j < 3; j++) {
	//		scanf("%d", &grade[i][j]);
	//	}
	//}
	//evaluation(grade, 80);

	// 문제3
	int n;
	printf("\nInput n : ");
	scanf("%d", &n);
	printf("%d! = %d\n", n, factorial(n));

	// 문제4 : 계산기
	double result = 0;
	double input;
	int choice;

	while (1) {
		printf("1:(+), 2:(-), 3:(*), 4:(/), 5:clear, 0:exit\n");
		scanf("%d", &choice);

		if (choice == 0) {
			printf("Exit Calculator\n");
			break;	// return 0; 하면 main 함수 자체가 종료되어버림
		}

		if (choice >= 1 && choice <= 4) {
			printf("Input Number : ");
			scanf("%lf", &input);

			if (choice == 1)
				result = add(result, input);
			else if (choice == 2)
				result = sub(result, input);
			else if (choice == 3)
				result = mul(result, input);
			else if (choice == 4)
				result = div(result, input);
		} else if (choice == 5)
			clear(&result);

		printf("Current Result = %.2lf\n", result);
	}

	// 문제5 : N진법 -> M진법

	return 0;
}

/* Function Implementations */
void evaluation(int (*grade)[3], int pass) {
	// 5명의 학생들의 3과목 평균
	// 학생 고유 id 잃지 않기 위해 학생 고유 id도 저장하는 배열 추가
	int student_id[5];
	float average[5] = { 0.0,0.0,0.0,0.0,0.0 };

	// 학생별 평균 계산
	for (int i = 0; i < 5; i++) {
		student_id[i] = i + 1;
		for (int j = 0; j < 3; j++) {
			average[i] += grade[i][j];
		}
		// average[i] /= 3;
		average[i] /= 3.0f;
	}

	// 평균 내림차순
	for (int i = 0; i < 5; i++) {
		for (int j = i + 1; j < 5; j++) {
			if (average[j] > average[i]) {
				float temp = average[i];
				average[i] = average[j];
				average[j] = temp;

				int temp_id = student_id[i];
				student_id[i] = student_id[j];
				student_id[j] = temp_id;
			}
		}
	}

	printf("Average in Descending Order (P/N)\n");
	for (int i = 0; i < 5; i++) {
		if (average[i] >= pass)
			printf("Student %d : %.2f -> PASS\n", student_id[i], average[i]);
		else
			printf("Student %d : %.2f -> Non-PASS\n", student_id[i], average[i]);
	}
}

int factorial(int n) {
	if (n == 0)
		return 1;
	else
		return n * factorial(n - 1);
}

double add(double a, double b) {
	return (a + b);
}

double sub(double a, double b) {
	return (a - b);
}

double mul(double a, double b) {
	return (a * b);
}

double div(double a, double b) {
	if (b == 0) {
		printf("Not Allowed to Divide by 0\n");
		return 0;
	} else
		return (a / b);
}

// 현재까지 누적된 결과값을 0으로 초기화하는 함수
void clear(double *result) {
	*result = 0;
	printf("Calculator Initialized\n");
}