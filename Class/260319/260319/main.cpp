#include <math.h>
#include <stdio.h>
#include <stdlib.h>


#define BLK 20

void fill(int *canvas, int x, int y);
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
}

void fill(int *canvas, int x, int y) { canvas[x * BLK + y] = 1; }

void recursive_line(int *canvas, int x1, int y1, int x2, int y2) {
  /* Terminate Condition : Distance <= 1 */
  if (pow(x1 - x2, 2) + pow(y1 - y2, 2) <= 1)
    return;
  else {
    int cx = (x1 + x2) / 2;
    int cy = (y1 + y2) / 2;
    recursive_line(canvas, x1, y1, cx, cy);
    recursive_line(canvas, cx, cy, x2, y2);
  }
}