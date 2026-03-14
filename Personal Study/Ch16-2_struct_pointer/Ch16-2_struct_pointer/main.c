#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* Structures */
typedef struct {
	int c;
	int *pointer;
} Test;

typedef struct {
	int c;
} Example;

typedef struct {
	int i;
	char c;
} Apple;

typedef struct {
	int age;
	//char gender;
	char gender[10];
} Human;

/* Function Prototypes */
int add_one(int *);
void set_human(Human *h, int age, char gender[10]);

int main(void) {
	Test t;
	Test *pt = &t;	// pt가 t(의 주소)를 가리킴
	int i = 0;

	/* t의 멤버 pointer는 변수 i를 가리키는 포인터 */
	t.pointer = &i;
	/* t의 멤버 pointer가 가리키는 변수의 값을 3으로 만든다. 즉, i값에 3을 대입 */
	*t.pointer = 3;

	printf("i : %d\n", i);	// 당연히 3 출력됨

	/* ->와 *연산자 우선순위 비교 : ->가 *보다 높음 */
	*pt->pointer = 4;	//*(pt->pointer)로 해석, pt->pointer의 뜻은 (*pt).pointer이고 이는 곧 t.pointer임 (왜냐면 *pt가 t이기 때문. 왜냐면 pt는 t를 가리키는 포인터)

	printf("i : %d\n", i);

	/* ====================================================== */
	Example e;
	Example *pe;

	pe = &e;

	pe->c = 0;	// pe가 가리키는 구조체 변수 e의 멤버 c의 값을 0으로 한다. 즉, e.c임
	printf("tc. : %d\n", e.c);

	add_one(&e.c);	// 메모리에 있는 값을 직접 수정해야하므로 add_one의 인자는 포인터
	printf("tc. : %d\n", e.c);

	add_one(&(pe->c));
	printf("tc. : %d\n", e.c);
	// ->가 &보다 우선순위 높아서
	add_one(&pe->c);
	printf("tc. : %d\n", e.c);

	/* ====================================================== */
	Apple ap1, ap2;

	ap1.i = 1;
	ap1.c = 'c';

	ap2 = ap1;	// 대입 연산자이므로 구조체도 가능

	if (ap2.i == ap1.i)
		printf("ap2.i = %d\n", ap2.i);
	else
		printf("Fuck You\n");

	if (ap2.c == ap1.c)
		printf("ap2.c = %c\n", ap2.c);
	else
		printf("Fuck You\n");

	/* ====================================================== */
	Human ihw;

	set_human(&ihw, 26, "Male");

	printf("Age : %d, Gender : %s\n", ihw.age, ihw.gender);

	return 0;
}

/* Function Implementations */
int add_one(int *a) {
	return (*a)++;
}

void set_human(Human *h, int age, char gender[10]) {
	h->age = age;
	//h->gender = gender;
	strcpy(h->gender, gender);
}