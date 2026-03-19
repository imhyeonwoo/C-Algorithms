#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BLK 20

void recursive_line(int *canvas, int x1, int y1, int x2, int y2);

void main() {
    int i, j;
    int *canvas = (int *)calloc(BLK * BLK, sizeof(int));

    recursive_line(canvas, 1, 1, 15, 15);

    for (i = 0; i < BLK; i++) {
        for (j = 0; j < BLK; j++) {
            printf("%-2d", canvas[i * BLK + j]);
        }
        printf("\n");
    }

    free(canvas);
}

void recursive_line(int *canvas, int x1, int y1, int x2, int y2) {
    /* Terminate Condition : Distance <= sqrt(2) */
    // abs, sqrt 공부하기
    /*
    - abs : absolute(절대값)   (abs는 integer 용, float은 math.h의 fabs 사용)
    - sqrt : 제곱근
    */
    //if ((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) <= 2)
    //  return;   // break는 반복문용, return은 함수 종료용(함수 자체를 종료)
    if (sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)) <= sqrt(2))
        return;
    else {
      int cx = (x1 + x2) / 2;
      int cy = (y1 + y2) / 2;
      canvas[cy * BLK + cx] = 1; // ....
      recursive_line(canvas, x1, y1, cx, cy);
      recursive_line(canvas, cx, cy, x2, y2);
    }
}