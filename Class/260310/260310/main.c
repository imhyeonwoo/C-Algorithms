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
int sx = MAZE_SIZE - 1; // Starting Position x : 18
int sy = MAZE_SIZE - 2; // Starting Position y : 17

/* Function Prototypes */
void gotoxy(int, int);
void record(int, int);
void delay(clock_t);
void forward(int *, int *, int);
int still_in_maze(int, int);
int wall_ahead(int [][MAZE_SIZE], int, int, int);
void right(int *);
void left(int *dir);
void right_hand_on_wall(int[][MAZE_SIZE], int, int, int);
// Assignment #1 : The Shortest Path
int del_path(int, int);
void shortest_path();

// Main Function
void main() {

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
  printf("\n");

  // Right Hand on Wall
  // maze 배열, Starting Point (x, y, dir) 입력
  right_hand_on_wall(maze, sx, sy, LEFT);

  gotoxy(0, MAZE_SIZE + 2);

  // rec 배열 확인 : ( x_i, y_(i+1) )
  printf("Original Path\n");
  for (int i = 0; ; i += 2) {
      if (rec[i] == -1 && rec[i + 1] == -1) {
          printf(" END\n");
          break;
      }
      printf("(%d, %d) -> ", rec[i], rec[i + 1]);
  }
  printf("\n");

  shortest_path();

  printf("Shortest Path\n");
  for (int i = 0; ; i += 2) {
      if (rec[i] == -1 && rec[i + 1] == -1) {
          printf(" END\n");
          break;
      }
      printf("(%d, %d) -> ", rec[i], rec[i + 1]);
  }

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
        delay(10); // for display
        right(&dir);
        while (wall_ahead(m, x, y, dir))
            left(&dir);
        forward(&x, &y, dir);
    }
    record(-1, -1);
}

int del_path(int i, int j) {
    int k = i;

    while (rec[j] >= 0)
        rec[i++] = rec[j++];  // rec[i] 자리에 rec[j] 대입
    rec[i] = -1;    // right_hand_on_wall()에서 경로 끝 지점의 값을 (-1,-1)로 지정함
    rec[i + 1] = -1;

    return k;
}

void shortest_path() {
    for (int i = 0; rec[i] >= 0; i += 2) {
        for (int j = i + 2; rec[j] >= 0; j += 2) {
            if (rec[i] == rec[j] && rec[i + 1] == rec[j + 1]) {
                i = del_path(i, j);
                j = i;
            }
        }
    }
}