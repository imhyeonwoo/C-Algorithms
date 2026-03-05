#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void) {
	/* 문제 1 */
	/*
	위 입력받는 학생들의 성적을 높은 순으로 정렬하는 프로그램
	*/
	int score[100];
	int num;
	int temp;

	printf("Enter number of Students : ");
	scanf("%d", &num);

	if (num > 100 || num < 1) {
		printf("number of students only available between 1 to 100 \n");
		return 0;
	}
	// 학생 수 만큼 성적 입력하기
	for (int i = 0; i < num; i++) {
		printf("Enter student no.%d's score : ", i + 1);
		scanf("%d", &score[i]);
	}

	// 성적 높은 순 정렬 (내림차순)
	/*
	내림차순 비교 조건 : "앞 값 < 뒤 값"일 때만 SWAP
	<생각 순서>
	- i번째 자리에 가장 큰 값 둔다
	- i 뒤쪽(즉, j = i+1~끝)에서 더 큰 값을 발견하면 i와 바굼
	1. i를 0부터 num-2
	2. j는 i+1부터 num-1까지
	3. score[i]랑 score[j] 비교
	*/
	for (int i = 0; i < num - 1; i++) {
		for (int j = i + 1; j < num; j++) {
			if (score[i] < score[j]) {
				temp = score[i];	// swap은 임시변수 필요
				score[i] = score[j];
				score[j] = temp;
			}
		}
	}

	printf("Scores in Descending order \n");
	for (int i = 0; i < num; i++) {
		printf("%d \n", score[i]);
	}
	printf("\n");


	/* 문제 2 */
	/*
	입력받은 학생들의 성적을 막대 그래프로 나타내는 프로그램
	*/
	for (int i = 0; i < num; i++) {
		printf("%dth grade : ", i + 1);

		for (int j = 0; j < score[i]; j++) {
			printf("#");
		}
		printf("\n");
	}

	return 0;
}