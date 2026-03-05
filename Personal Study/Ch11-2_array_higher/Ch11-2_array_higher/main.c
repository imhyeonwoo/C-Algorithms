#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void) {
	int arr[3][3] = { 1,2,3,4,5,6,7,8,9 };
	int array[3][3] = { {1,2,3}, {4,5,6}, {7,8,9} };	// 이렇게 선언해도 OK

	printf("array row 2 col 3 : %d \n", arr[1][2]);
	printf("array ros 1 col 2 : %d \n", arr[0][1]);

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			printf("%d ", arr[i][j]);
		}
		printf("\n");
	}

	/* 예제 : 학생 점수 입력 받기 */
	/*
	학생 3명
	각 학생 당 2과목(English, Mathematics) 점수 입력
	*/
	int score[3][2];	// 점수 2차원 배열
	// En : score[i][0], Ma : score[i][1]

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 2; j++) {
			if (j == 0) {
				printf("Enter Student %d's English Score : ", i + 1);
				scanf("%d", &score[i][j]);
			} else if (j == 1) {
				printf("Enter Student %d's Mathematics Score : ", i + 1);
				scanf("%d", &score[i][j]);
			}
		}
	}

	for (int i = 0; i < 3; i++) {
		printf("Student %d's English Score : %d, Mathematics Score : %d \n", i + 1, score[i][0], score[i][1]);
	}

	return 0;
}