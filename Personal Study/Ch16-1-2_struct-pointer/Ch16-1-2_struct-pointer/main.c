#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

struct test {	// 구조체 : 원소의 크기가 제각각인 배열 느낌으로 생각하기
	int a;
	int b;
};

/* 문제2 : 구조체를 인수로 가지는 함수 */
/* 문제 생성 by ChatGPT
1. 학생 3명의 정보를 입력받는다. : 이름, 나이, 점수
2. 학생 정보를 출력하는 함수 print_student()를 만든다.
3. 학생의 점수가 80점 이상이면 PASS, 아니면 FAIL을 출력하는 함수 check_pass()를 만든다.
4. 두 함수 모두 구조체를 인자로 받도록 구현한다.
*/
struct Student {
	char name[30];
	int age;
	int score;
};

/* Function Prototypes */
void print_student(struct Student);
void check_pass(struct Student);

int main(void) {
	struct test st;
	struct test *ptr;	// ptr 자체는 구조체가 아님! -> 다른 포인터들처럼 8 byte의 공간 차지(64bit 체계)

	ptr = &st;

	// 구조체 포인터를 사용하여 구조체 멤버에 접근
	(*ptr).a = 1;
	(*ptr).b = 2;

	printf("\"a\" Member of st : %d\n", st.a);
	printf("\"b\" Member of st : %d\n", st.b);
	
	ptr->a = 2;
	ptr->b = 3;

	printf("\"a\" Member of st : %d\n", st.a);
	printf("\"b\" Member of st : %d\n", st.b);

	/* 문제2 */
	struct Student students[3];

	for (int i = 0; i < 3; i++) {
		// scanf("%s%d%d", &students[i].name, &students[i].age, &students[i].score);

		// scanf("%s%d%d", students[i].name, &students[i].age, &students[i].score);
		/* students[i].name 자체가 배열 이름이라서 문자열 입력 시 시작 주소 역할을 하기 때문 */ // 더 공부하기

		scanf("%29s%d%d", students[i].name, &students[i].age, &students[i].score);
		/* name[30]이니까 최대 29글자까지만 받고 마지막 '\0'를 넣을 수 있게 */
	}

	for (int i = 0; i < 3; i++) {
		print_student(students[i]);
	}

	return 0;
}

/* Function Implementations */
void check_pass(struct Student s) {
	if (s.score >= 80) {
		printf("Result : PASS\n\n");
	} else {
		printf("Result : FAIL\n\n");
	}
}

void print_student(struct Student s) {
	printf("Name : %s\n", s.name);
	printf("Age : %d\n", s.age);
	printf("Score : %d\n", s.score);
	check_pass(s);
}