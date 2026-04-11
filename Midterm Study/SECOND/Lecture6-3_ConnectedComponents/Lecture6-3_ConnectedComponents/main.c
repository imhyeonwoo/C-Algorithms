#include <stdio.h>
#include <stdlib.h>

#define ROW 7
#define COL 7

int canvas[ROW][COL] = {0, 0, 0, 0, 0, 0, 0, 
                        0, 0, 0, 1, 0, 0, 0, 
                        0, 0, 0, 1, 0, 0, 0, 
                        0, 1, 1, 1, 1, 0, 0, 
                        0, 1, 0, 0, 0, 1, 0, 
                        0, 0, 0, 1, 0, 0, 0, 
                        0, 1, 0, 0, 0, 0, 0};

void display_canvas(int canvas[][COL]);
void fill(int x, int y, int label);
void connected_component();

int main(void) {
    printf("Before\n");
    display_canvas(canvas);

    printf("\nAfter\n");
    connected_component();
    display_canvas(canvas);
	
	return 0;
}

void display_canvas(int canvas[][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%-2d", canvas[i][j]);
        }
        printf("\n");
    }
}

void fill(int x, int y, int label) {
    /*
    seed : (x,y) -> label로 채우기
    주변 4개 검사 후 label로 채우기
        - label로 채워질 조건 : 1이어야함
    */
    // Range Check
    if (x >= COL || x < 0 || y >= ROW || y < 0)
        return;

    /* Terminate Condition */
    if (canvas[y][x] != 1)
        return;

    // seed label로 채우기
    canvas[y][x] = label;
    /* 인접 4개에 대해서 recursion */
    fill(x - 1, y, label);
    fill(x + 1, y, label);
    fill(x, y - 1, label);
    fill(x, y + 1, label);
}

void connected_component() {
    int label = 2;

    // 전체 탐색
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (canvas[i][j] == 1) {
                fill(j, i, label);
                label++;
            }
        }
    }
}