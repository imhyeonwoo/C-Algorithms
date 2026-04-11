#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define BLK 20

typedef struct _point {
	int x1;
	int y1;
	int x2;
	int y2;
}point;

void recursive_line(int *canvas, int x1, int y1, int x2, int y2);
void recursive_line_s(int *canvas, point p);
void print_line(int *canvas);

int main(void) {
	int *canvas = (int *)calloc(BLK * BLK, sizeof(int));

	//recursive_line(canvas, 1, 1, 15, 15);

	/* 구조체 쓰는 연습용 */
	point sp;	// starting points
	sp.x1 = 1, sp.y1 = 1;
	sp.x2 = 15, sp.y2 = 15;
	recursive_line_s(canvas, sp);

	print_line(canvas);

	free(canvas);

	return 0;
}

void recursive_line(int *canvas, int x1, int y1, int x2, int y2) {
	// 선을 이루는 점들을 1로 표시
	/* (x1, y1), (x2, y2) 1*/
	canvas[y1 * BLK + x1] = 1;
	canvas[y2 * BLK + x2] = 1;

	/* Terminate Condition : (x1,y1)과 (x2,y2) 거리가 sqrt(2) 이하 */
	if ((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) <= 2)
		return;

	/* Call Myself with Reduced-size Input */
	int cx = (x1 + x2) / 2;
	int cy = (y1 + y2) / 2;
	// 중점에 해당하는 (cx,cy)도 1로
	canvas[cy * BLK + cx] = 1;
	recursive_line(canvas, x1, y1, cx, cy);
	recursive_line(canvas, cx, cy, x2, y2);
}

void recursive_line_s(int *canvas, point p) {
	// starting point들은 우선 1로
	canvas[p.y1 * BLK + p.x1] = 1;
	canvas[p.y2 * BLK + p.x2] = 1;

	/* Terminate Condtion */
	if ((p.x1 - p.x2) * (p.x1 - p.x2) + (p.y1 - p.y2) * (p.y1 - p.y2) <= 2)
		return;
	
	/* LEFT, RIGHT 부분 처리 */
	point left;
	point right;

	int cx = (p.x1 + p.x2) / 2;
	int cy = (p.y1 + p.y2) / 2;
	// 중점에 해당하는 (cx,cy)도 1로
	canvas[cy * BLK + cx] = 1;

	left.x1 = p.x1, left.y1 = p.y1, left.x2 = cx, left.y2 = cy;
	right.x1 = cx, right.y1 = cy, right.x2 = p.x2, right.y2 = p.y2;
	recursive_line_s(canvas, left);
	recursive_line_s(canvas, right);
}

void print_line(int *canvas) {
	for (int i = 0; i < BLK; i++) {
		for (int j = 0; j < BLK; j++) {
			printf("%-2d", canvas[i * BLK + j]);
		}
		printf("\n");
	}
}