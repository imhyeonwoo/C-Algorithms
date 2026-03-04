#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main() {
	float average;
	float math, english, science, programming;

	printf("Enter Math, English, Science, and Programming Scores : ");
	scanf("%f %f %f %f", &math, &english, &science, &programming);

	average = (math + english + science + programming) / 4;
	printf("Your average score : %.2f \n", average);

	// 90점 이상, 40점 이상으로 3 구간으로
	if (average >= 90) {
		printf("Excellent! \n");
	}
	else if (average >= 40) {
		printf("Work little bit more! \n");
	}
	else {
		printf("Idiot! \n");
	}

	if (average >= 0 && average < 5) {
		printf("Most idiot \n\n");
	}

	if (average >= 95 || average <= 5) {
		printf("Best or Worst? \n");
		if (average >= 95)
			printf("Actually Best \n");
		else if (average <= 5)
			printf("Actually Worst \n");
	}

	return 0;
}