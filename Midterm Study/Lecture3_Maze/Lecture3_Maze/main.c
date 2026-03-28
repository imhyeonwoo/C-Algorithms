#define _CRT_SECURE_NO_WARNINGS
#include <Windows.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAZE_SIZE 19
#define MOUSE 2

#define UP 1		// 0001
#define RIGHT 2		// 0010
#define DOWN 4		// 0100
#define LEFT 8		// 1000

/* Global Variables */
int *rec;
int sx = MAZE_SIZE - 1;
int sy = MAZE_SIZE - 2;

/* Function Prototypes */
void gotoxy(int x, int y);
void record(int x, int y);
void delay(clock_t n);
void forward(int *x, int *y, int dir);
int still_in_maze(int x, int y);
int wall_ahead(int m[][MAZE_SIZE], int x, int y, int dir);
void right(int *dir);
void left(int *dir);
void right_hand_on_wall(int m[][MAZE_SIZE], int x, int y, int dir);

/* main function */
int main(void) {
	rec = (int *)calloc(MAZE_SIZE * MAZE_SIZE, sizeof(int));

	// Maze
	int maze[MAZE_SIZE][MAZE_SIZE] = {
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
		{0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
		{1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1},
		{1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1},
		{1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1},
		{1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
		{1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1, 0, 1},
		{1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1},
		{1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
		{1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1},
		{1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1} };

	// Draw Maze
	for (int y = 0; y < MAZE_SIZE; y++) {
		if (y == 0) gotoxy(0, 1);

		for (int x = 0; x < MAZE_SIZE; x++) {
			if (x == 0) printf(" ");

			if (maze[y][x] == 1) printf("%%");
			else printf(" ");
		}
		printf("\n");
	}

	// Right Hand on Wall Algorithm
	right_hand_on_wall(maze, sx, sy, LEFT);

	gotoxy(0, MAZE_SIZE + 2);

	return 0;
}

/* Function Implementations */
void gotoxy(int x, int y) {
	COORD Pos = { x, y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

void record(int x, int y) {
	static int index = 0;
	rec[index++] = x;
	rec[index++] = y;
}

void delay(clock_t n) {
	clock_t start = clock();
	while (clock() - start < n);
}

void forward(int *x, int *y, int dir) {
	gotoxy(*x + 1, *y + 1);
	_putch(' ');

	*x = (dir == LEFT) ? --(*x) : (dir == RIGHT) ? ++(*x) : *x;
	*y = (dir == UP) ? --(*y) : (dir == DOWN) ? ++(*y) : *y;

	record(*x, *y);
	gotoxy(*x + 1, *y + 1);
	_putch(MOUSE);
}

int still_in_maze(int x, int y) {
	if (x > 0 && x < MAZE_SIZE - 1 && y > 0 && y < MAZE_SIZE - 1)
		return 1;
	else
		return 0;
}

int wall_ahead(int m[][MAZE_SIZE], int x, int y, int dir) {
	x = (dir == LEFT) ? --x : (dir == RIGHT) ? ++x : x;
	y = (dir == UP) ? --y : (dir == DOWN) ? ++y : y;

	return m[y][x];
}

void right(int *dir) {
	*dir <<= 1;
	*dir = (*dir > LEFT) ? UP : *dir;
}

void left(int *dir) {
	*dir >>= 1;
	*dir = (*dir == 0) ? LEFT : *dir;
}

void right_hand_on_wall(int m[][MAZE_SIZE], int x, int y, int dir) {
	gotoxy(x + 1, y + 1);
	_putch(MOUSE);
	record(x, y);
	forward(&x, &y, dir);

	while (still_in_maze(x, y)) {
		delay(100);
		// Turn Right
		right(&dir);
		while (wall_ahead(m, x, y, dir))
			// Turn Left
			left(&dir);
		// Go Forward
		forward(&x, &y, dir);
	}
	// 끝임을 알기 위해 (-1, -1) 저장
	record(-1, -1);
}