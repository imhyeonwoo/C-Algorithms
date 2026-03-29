#include <stdio.h>
#include <stdlib.h>

#define ROW 7
#define COL 7

//int canvas[ROW][COL] = {0, 0, 0, 0, 0, 0, 0, 
//                        0, 0, 1, 1, 1, 0, 0, 
//                        0, 1, 0, 0, 0, 1, 0, 
//                        0, 1, 0, 0, 0, 1, 0, 
//                        0, 1, 0, 0, 1, 0, 0, 
//                        0, 0, 1, 1, 1, 0, 0, 
//                        0, 0, 0, 0, 0, 0, 0};
int canvas[ROW][COL] = {0, 0, 0, 0, 0, 0, 0, 
                        0, 0, 0, 1, 0, 0, 0, 
                        0, 0, 0, 1, 0, 0, 0, 
                        0, 1, 1, 1, 1, 0, 0, 
                        0, 1, 0, 0, 0, 1, 0, 
                        0, 0, 0, 1, 0, 0, 0, 
                        0, 1, 0, 0, 0, 0, 0};

/* Function Prototypes */
void display_canvas(int canvas[][7]);
void fill(int x, int y, int label);     // (x,y)를 label로 채우는 함수
void connected_component();

/* Main Function */
int main(void) {
    connected_component();

    display_canvas(canvas);

	return 0;
}

/* Function Implementations */
void display_canvas(int canvas[][7]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%-2d", canvas[i][j]);
        }
        printf("\n");
    }
}

void fill(int x, int y, int label) {
    /* Range Check */
    if (x < 0 || x >= COL || y < 0 || y >= ROW)
        return;

    /* Terminate Condition */
    if (canvas[y][x] != 1)
        return;
    // 현재 칸을 label로
    canvas[y][x] = label;
    /* Call Myself */
    fill(x - 1, y, label);
    fill(x + 1, y, label);
    fill(x, y - 1, label);
    fill(x, y + 1, label);
}

void connected_component() {
    int label = 2;  // 첫 label은 2로 지정

    // 전체 탐색
    for (int y = 0; y < ROW; y++) {
        for (int x = 0; x < COL; x++) {
            if (canvas[y][x] == 1) {
                fill(x, y, label);
                label++;
            }
        }
    }
}