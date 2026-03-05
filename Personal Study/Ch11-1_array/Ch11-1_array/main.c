#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void main() {
	int arr[10] = { 1,2,3,4,5,6,7,8,9,10 };

	//printf("11th element of the array = %d\n", arr[10]);
	// 배열의 원소에 접근 시, 해당 원소의 위치가 배열의 크기보다 작은지 확인하기!

	for (int i = 0; i < 10; i++) {
		printf("element no.%d : %d \n", i + 1, arr[i]);
	}
	printf("\n");


	// =========== 예제1 ===========
	/*
	1. 학생 5명의 성적 입력 받아 배열 만들기
	2. 전체 학생의 평균 출력
	3. 각 학생 별로 합격/불합격 여부 출력 (합격 기준 70점)
	*/
	int score[5];
	int sum = 0;
	float average;

	// 성적 입력 받아 배열의 각 원소로 저장
	for (int i = 0; i < 5; i++) {
		printf("Enter Student %d's Score : ", i + 1);
		scanf("%d", &score[i]);
	}

	// 평균 구하기
	for (int i = 0; i < 5; i++) {
		sum += score[i];
	}
	average = (float)sum / 5;
	printf("Average Score : %.2f \n", average);

	// 합격/불합격 여부 출력
	for (int i = 0; i < 5; i++) {
		printf("Student %d : ", i + 1);
		
		if (score[i] >= 70)
			printf("Pass \n");
		else
			printf("Non-Pass \n");
	}


	// =========== 예제2 : 소수(Prime Number) 찾기 ===========
	/*
	- 배열 사용
	- 소수 : 1과 자기 자신을 제외한 약수가 하나도 없는 수
	- 이전에 찾은 소수들 -> 배열에 저장
	- 어떠한 수가 소수인지 판별 : 그 수 이하의 소수들로 나누어 보기 -> 나누어 떨어지는 것들 없으면 소수
	- 짝수 소수는 2가 유일하므로 홀수 소수만 찾아보자
	*/
	
}