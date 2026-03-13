#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* Function Prototypes */
void evaluation(int (*)[3], int);
int factorial(int);


int main(void) {
	// 문제1
	int grade[5][3];
	for (int i = 0; i < 5; i++) {
		printf("Input Student %d's Scores (Math, Kor, Eng) : \n", i + 1);
		for (int j = 0; j < 3; j++) {
			scanf("%d", &grade[i][j]);
		}
	}
	evaluation(grade, 80);

	// 문제3
	int n;
	printf("\nInput n : ");
	scanf("%d", &n);
	printf("%d! = %d\n", n, factorial(n));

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