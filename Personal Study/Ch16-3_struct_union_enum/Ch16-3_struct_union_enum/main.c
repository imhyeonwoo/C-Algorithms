#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* 구조체 안의 구조체 */
typedef struct {
	int age;
	int salary;
} Employee;
typedef struct {
	Employee data;
	char name[10];
} Company;

/* 구조체를 리턴하는 함수 */
struct AA function(int j);
struct AA {
	int i;
};

int main(void) {
	Company Kim;

	Kim.data.age = 31;
	Kim.data.salary = 3000000;

	printf("Kim's Age : %d\n", Kim.data.age);
	printf("Kim's Salary : %d\n", Kim.data.salary);


	struct AA a;

	a = function(10);
	printf("a.i = %d\n", a.i);

	return 0;
}

struct AA function(int j) {
	struct AA a;
	a.i = j;

	return a;
}