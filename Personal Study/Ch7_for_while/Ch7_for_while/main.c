#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/*
for 문
while, do-while 문
반복문 + if문
*/

int main() {
	//int i;
	//for (i = 0; i < 20; i++) {
	//	printf("num : %d \n", i);
	//}

	int sum = 0;
	for (int j = 0; j < 20; ++j) {
		sum += j;
	}
	printf("sum 1 to 19 = %d \n\n", sum);

	int subject_num, score;	// 과목 수, 각 과목 점수 담을 변수
	double sum_score = 0;	// 과목들 점수 총합 담을 변수 -> type : %f

	printf("Enter number of subjects : ");
	scanf("%d", &subject_num);

	// 과목 수 정해졌으니 각 과목 수만큼 점수 입력 받기 -> 반복문
	for (int i = 1; i <= subject_num; i++) {
		printf("subject no.%d score : ", i);
		scanf("%d", &score);
		sum_score += score;
	}

	printf("Summation of all %d scores = %.1f \n", subject_num, sum_score);
	printf("Average of your score = %.2f \n\n", sum_score / subject_num);


	// 구구단 만들기
	printf("< Multiplication Table > \n\n");
	for (int a = 1; a <= 9; a++) {
		printf("%d Table\n", a);
		for (int b = 1; b <= 9; b++) {
			printf("%d x %d = %d \n", a, b, a * b);
		}
		printf("\n");
	}
	printf("\n");


	// while문
	int x = 1, temp = 0;

	while (x <= 100) {
		temp += x;
		x++;
	}
	
	printf("Summation 1 to 100 using while loop = %d \n\n", temp);


	// do-while문
	int z = 0, t = 0;

	do {
		t += z;
		z++;
	} while (z <= 100);

	printf("Summation 1 to 100 using do-while loop = %d \n", t);

	return 0;
}