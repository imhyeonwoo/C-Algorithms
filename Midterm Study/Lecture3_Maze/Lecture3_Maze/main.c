#define _CRT_SECURE_NO_WARNINGS
#include <Windows.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAZE_SIZE 19
#define MOUSE 2

#define UP 1
#define RIGHT 2
#define DOWN 4
#define LEFT 8

/* Global Variables */
int *rec;
int sx = MAZE_SIZE - 1;
int sy = MAZE_SIZE - 2;

/* Function Prototypes */
void gotoxy(int x, int y);
void delay(clock_t n);
void forward(int *x, int *y, int dir);

int main(void) {


	return 0;
}

/* Function Implementations */
void gotoxy(int x, int y) {
	COORD Pos = { x, y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

void delay(clock_t n) {
	clock_t start = clock();
	while (clock() - start < n);
}

void forward(int *x, int *y, int dir) {
	gotoxy(*x + 1, *y + 1);
	_putch('';
	
	)
}