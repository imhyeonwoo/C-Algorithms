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

int *rec; // 전역 선언: record 함수에서 접근 가능
// Starting Position (sx, sy)
int sx = MAZE_SIZE - 1;
int sy = MAZE_SIZE - 2;

void gotoxy(int x, int y) {
  COORD Pos = {x, y};
  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

void record(int x, int y) {
  static int index = 0;
  rec[index++] = x;
  rec[index++] = y;
}

void delay(clock_t n) {
  clock_t start = clock();
  while (clock() - start < n)
    ;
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

  return m[y][x]; // return 1 or 0 value
}

// Turn Right
void right(int *dir) {
  *dir <<= 1;
  *dir = (*dir > LEFT) ? UP : *dir;
}

// Turn Left
void left(int *dir) {
  *dir >>= 1;
  *dir = (*dir == 0) ? LEFT : *dir;
}

// Right Hand on Wall
void right_hand_on_wall(int m[][MAZE_SIZE], int x, int y, int dir) {
  gotoxy(x + 1, y + 1);
  _putch(MOUSE);
  record(x, y);

  forward(&x, &y, dir);
  while (still_in_maze(x, y)) {
    delay(100); // for display
    right(&dir);
    while (wall_ahead(m, x, y, dir))
      left(&dir);
    forward(&x, &y, dir);
  }
  record(-1, -1);
}

// Main Function
void main() {

  rec = (int *)calloc(MAZE_SIZE * MAZE_SIZE, sizeof(int));

  // Maze Drawing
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
      {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};

  // Draw Maze
  for (int y = 0; y < MAZE_SIZE; y++) {
    if (y == 0)
      gotoxy(0, 1);

    for (int x = 0; x < MAZE_SIZE; x++) {
      if (x == 0)
        printf(" ");

      if (maze[y][x] == 1)
        printf("%%");
      else
        printf(" ");
    }
    printf("\n");
  }

  // Right Hand on Wall
  // maze 배열, Starting Point (x, y, dir) 입력
  right_hand_on_wall(maze, sx, sy, LEFT);

}