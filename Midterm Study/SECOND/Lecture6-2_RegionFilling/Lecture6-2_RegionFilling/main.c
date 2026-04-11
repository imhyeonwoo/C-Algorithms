#include <stdio.h>
#include <stdlib.h>

#define MAX 40

int canvas[7][7] = {0, 0, 0, 0, 0, 0, 0, 
                    0, 0, 1, 1, 1, 0, 0, 
                    0, 1, 0, 0, 0, 1, 0, 
                    0, 1, 0, 0, 0, 1, 0, 
                    0, 1, 0, 0, 1, 0, 0, 
                    0, 0, 1, 1, 1, 0, 0, 
                    0, 0, 0, 0, 0, 0, 0};       // Border : represented by using "1"

int stack[MAX];
int top;

typedef struct _Point {
    int x;
    int y;
}Point;

/* Function Prototypes */
void display_canvas(int canvas[][7]);
void recur_fill(int x, int y);
void recur_fill_s(Point p);

void init_stack();
int push(int t);
int pop();
int stack_empty();

void nr_fill(int x, int y);

/* Main Function */
int main(void) {
    Point sp;
    sp.x = 4;
    sp.y = 3;

    //recur_fill(4, 3);
    //recur_fill_s(sp);
    nr_fill(4, 3);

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
    /*
    - (x,y) : seed
    - fill은 3으로 표시
    */
    /*
    - starts at (x,y)
    - terminate condition : (x,y) at wall || (x,y) already filled
    - else
        - search left : (x-1, y)
        - search right : (x+1, y)
        - search up : (x, y-1)
        - search down : (x, y+1)
    */
    /* Terminate Condition */
    if (canvas[y][x] == 1 || canvas[y][x] == 3)
        return;

    canvas[y][x] = 3;
    recur_fill(x - 1, y);
    recur_fill(x + 1, y);
    recur_fill(x, y - 1);
    recur_fill(x, y + 1);
}

void recur_fill_s(Point p) {
    if (canvas[p.y][p.x] == 1 || canvas[p.y][p.x] == 3)
        return;

    canvas[p.y][p.x] = 3;
    
    Point left, right, up, down;
    left.x = p.x - 1, left.y = p.y;
    right.x = p.x + 1, right.y = p.y;
    up.x = p.x, up.y = p.y - 1;
    down.x = p.x, down.y = p.y + 1;
    recur_fill_s(left);
    recur_fill_s(right);
    recur_fill_s(up);
    recur_fill_s(down);
}

void init_stack() {
    top = -1;
}

int push(int t) {
    if (top >= MAX - 1) {
        printf("Stack Overflow!!!\n");
        return -1;
    }
    else {
        stack[++top] = t;
        return t;
    }
}

int pop() {
    if (top < 0) {
        printf("Stack Underflow!!!\n");
        return -1;
    }
    else
        return stack[top--];
}

int stack_empty() {
    return (top < 0);
}

void nr_fill(int x, int y) {
    init_stack();

    /* Seed 등록 : seed 좌표 stack에 저장 */
    push(x); push(y);       // 함수 인자 Point p : seed 좌표

    while (!stack_empty()) {
        /* 중점 구하기 */
        int cy = pop();
        int cx = pop();

        /* Boundary Check */
        if (cx < 0 || cx >= 7 || cy < 0 || cy >= 7)
            continue;

        /* Terminate Condition :*/
        if (canvas[cy][cx] == 1 || canvas[cy][cx] == 3)
            continue;

        /* 현재 지점 Fill */
        canvas[cy][cx] = 3;

        /* 재귀 순서 : LEFT -> RIGHT -> UP -> DOWN */
        // LIFO -> 따라서 반대로 push
        push(cx);     push(cy + 1);   // down
        push(cx);     push(cy - 1);   // up
        push(cx + 1); push(cy);       // right
        push(cx - 1); push(cy);       // left
    }
}