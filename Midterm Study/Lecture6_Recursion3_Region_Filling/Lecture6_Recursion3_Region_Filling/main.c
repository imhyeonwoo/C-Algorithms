#include <stdio.h>
#include <stdlib.h>

#define MAX 40

int stack[MAX];
int top;    // index for the top of the stack

int canvas[7][7] = {0, 0, 0, 0, 0, 0, 0, 
                    0, 0, 1, 1, 1, 0, 0, 
                    0, 1, 0, 0, 0, 1, 0, 
                    0, 1, 0, 0, 0, 1, 0, 
                    0, 1, 0, 0, 1, 0, 0, 
                    0, 0, 1, 1, 1, 0, 0, 
                    0, 0, 0, 0, 0, 0, 0};
// Border : represented by using "1"

/* Function Prototypes */
void display_canvas(int canvas[][7]);
void recur_fill(int x, int y);
void init_stack();
int is_stack_empty();
int push(int t);
int pop();
void nr_fill(int x, int y);

/* Main Function */
int main(void) {
    //recur_fill(4, 3);
     nr_fill(4, 3);

    // For Display
    display_canvas(canvas);

	return 0;
}

/* Function Implementations */
void display_canvas(int canvas[][7]) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            printf("%-2d", canvas[i][j]);
        }
        printf("\n");
    }
}

void recur_fill(int x, int y) {
    // (x,y) : seed
    // 채우는건 "3"으로 표현
    /* Terminate Condition */
    if (canvas[y][x] == 1 || canvas[y][x] == 3)
        return;
    canvas[y][x] = 3;
    recur_fill(x - 1, y);
    recur_fill(x + 1, y);
    recur_fill(x, y - 1);
    recur_fill(x, y + 1);
}

void init_stack() {
    printf("Stack Initialized!!!\n");
    top = -1;
}

int is_stack_empty() {
    if (top == -1)
        return 1;
    else
        return 0;
}

int push(int t) {
    // Stack Overflow
    if (top >= MAX - 1) {
        printf("Stack Overflow!!!\n");
        return -1;
    }

    stack[++top] = t;
    //return t;
}

int pop() {
    // Stack Underflow
    if (top < 0) {
        printf("Stack Underflow!!!\n");
        return -1;
    }

    return stack[top--];
}

void nr_fill(int x, int y) {
    int cx, cy;

    init_stack();

    // Seed 등록
    push(x); push(y);

    while (!is_stack_empty()) {
        // Stack은 LIFO이므로
        cy = pop();
        cx = pop();

        // 종료 조건
        if (canvas[cy][cx] == 1 || canvas[cy][cx] == 3)
            continue;   // continue이므로 이 좌표는 무시하고 다음 좌표 처리

        // 현재 지점 처리
        canvas[cy][cx] = 3;

        // 재귀 호출부분 stack의 push, pop으로 변환
        push(cx - 1); push(cy);
        push(cx + 1); push(cy);
        push(cx); push(cy - 1);
        push(cx); push(cy + 1);
    }
}