#include <stdio.h>

int canvas[7][7] = {0, 0, 0, 0, 0, 0, 0, 
                    0, 0, 1, 1, 1, 0, 0, 
                    0, 1, 0, 0, 0, 1, 0, 
                    0, 1, 0, 0, 0, 1, 0, 
                    0, 1, 0, 0, 1, 0, 0, 
                    0, 0, 1, 1, 1, 0, 0, 
                    0, 0, 0, 0, 0, 0, 0};

void recur_fill(int x, int y);

void main() {
    recur_fill(3, 3);

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            printf("%d ", canvas[i][j]);
        }
        printf("\n");
    }
}

void recur_fill(int x, int y) {
  /* Terminate Condtion */
  if (canvas[y][x] == 1 || canvas[y][x] != 0)
    return;
  else {
    canvas[y][x] = 3;

    recur_fill(x - 1, y);
    recur_fill(x + 1, y);
    recur_fill(x, y - 1);
    recur_fill(x, y + 1);
  }
}