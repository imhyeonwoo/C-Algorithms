#include <stdio.h>

#define MAX_NAME_LEN 20

/* 구조체 정의 */
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int age;
} Student;

/* 전역 변수 */
int g_count = 0;
const int G_LIMIT = 100;

/* 함수 프로토타입 */
void print_student(const Student *s);
void increase_global_count(void);
void change_value(int x);
void change_value_by_pointer(int *x);

int main(void) {
    /* 지역 변수 */
    int local_num = 10;

    /* const 지역 변수 */
    const int local_const = 50;

    /* 포인터 */
    int *ptr = &local_num;

    /* 구조체 변수 */
    Student s1 = { 1, "Kim", 20 };

    printf("초기 local_num = %d\n", local_num);
    printf("ptr이 가리키는 값 = %d\n", *ptr);

    /* 포인터를 통한 값 변경 */
    *ptr = 30;
    printf("포인터로 변경 후 local_num = %d\n", local_num);

    /* 값 전달 */
    change_value(local_num);
    printf("change_value 호출 후 local_num = %d\n", local_num);

    /* 주소 전달 */
    change_value_by_pointer(&local_num);
    printf("change_value_by_pointer 호출 후 local_num = %d\n", local_num);

    /* 전역 변수 변경 */
    increase_global_count();
    increase_global_count();
    printf("g_count = %d\n", g_count);

    /* 구조체 출력 */
    print_student(&s1);

    /* const는 읽기 전용 */
    printf("local_const = %d\n", local_const);
    printf("G_LIMIT = %d\n", G_LIMIT);

    return 0;
}

void print_student(const Student *s) {
    printf("Student 정보: id=%d, name=%s, age=%d\n", s->id, s->name, s->age);
}

void increase_global_count(void) {
    g_count++;
}

void change_value(int x) {
    x = 999;
    printf("change_value 내부 x = %d\n", x);
}

void change_value_by_pointer(int *x) {
    *x = 999;
    printf("change_value_by_pointer 내부 *x = %d\n", *x);
}