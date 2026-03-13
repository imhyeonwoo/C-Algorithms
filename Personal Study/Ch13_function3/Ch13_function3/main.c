#include <stdio.h>

/* Function Prototypes */
void pswap(int **, int **);

int main(void) {
    int a, b;
    int *pa = &a, *pb = &b; // pa는 a의 주소, pb는 b의 주소

    printf("pa가 가리키는 변수의 주소값 : %p\n", pa);   // &a 출력과 동일
    printf("pa의 주소값 : %p\n", &pa);  // pa도 변수이므로 주소가 있음
    printf("pb가 가리키는 변수의 주소값 : %p\n", pb);
    printf("pb의 주소값 : %p\n", &pb);

    // pa와 pb의 값을 swap
    pswap(&pa, &pb);
    printf("pa가 가리키는 변수의 주소값 : %p\n", pa);   // &a 출력과 동일
    printf("pa의 주소값 : %p\n", &pa);  // pa도 변수이므로 주소가 있음
    printf("pb가 가리키는 변수의 주소값 : %p\n", pb);
    printf("pb의 주소값 : %p\n", &pb);

    return 0;
}

/* Function Implementations */
// int형 변수를 가리키는 포인터(pa, pb)의 값을 swap하는 함수
void pswap(int **ppa, int **ppb) {
    int *temp = *ppa;   // 주소값 저장해야하므로 int* 형
    *ppa = *ppb;
    *ppb = temp;
}