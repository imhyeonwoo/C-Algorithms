#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define BLK 20

/* Function Prototypes */
void recursive_line(int *canvas, int x1, int y1, int x2, int y2);

/* Main Function */
int main(void) {
	int *canvas = (int *)calloc(BLK * BLK, sizeof(int));

	recursive_line(canvas, 1, 1, 15, 15);

	// For Display
	for (int i = 0; i < BLK; i++) {
		for (int j = 0; j < BLK; j++) {
			printf("%-2d", canvas[j * BLK + i]);
		}
		printf("\n");
	}

	return 0;
}

/* Function Implementations */
void recursive_line(int *canvas, int x1, int y1, int x2, int y2) {
	/* (x1,y1)과 (x2,y2) 1로 */
	canvas[y1 * BLK + x1] = 1;
	canvas[y2 * BLK + x2] = 1;

	/* Terminate Condtion */
	if ((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) <= 2)
		return;
	/* Call myself with reduced-size input */
	/*
	- 중점 cx, cy 구하고 그리기 (선은 1로 표시)
	- (x1,y1)과 (cx,cy) 중점 & (cx, cy)와 (x2,y2) 중점
	*/
	int cx = (x1 + x2) / 2;
	int cy = (y1 + y2) / 2;
	canvas[cy * BLK + cx] = 1;
	recursive_line(canvas, x1, y1, cx, cy);
	recursive_line(canvas, cx, cy, x2, y2);
}