#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX 20

/* Stack */
int stack[MAX];
int top;		// index for top of the stack

/* Function Prototypes */
void move(int from, int to);
void hanoi(int n, int from, int by, int to);

void init_stack();
int push(int t);
int pop();
int stack_empty();
void print_stack();

void nr_hanoi(int n, int from, int by, int to);

/* Main Function */
int main(void) {
	printf("Hanoi Tower Problem\n");
	int height;

	printf("Input -1 to Quit\n");

	while (1) {
		printf("Input Height of the hanoi tower : ");
		scanf("%d", &height);

		if (height == -1)
			break;

		hanoi(height, 1, 2, 3);
	}

	return 0;
}

/* Function Implementations */
void move(int from, int to) {
	printf("Move from %d to %d\n", from, to);
}

void hanoi(int n, int from, int by, int to) {
	/* Terminate Condition */
	if (n == 1)
		move(from, to);
	else {
		/*
		1. from에 있는 (n-1)개를 by로
		2. from에 있는 맨 밑의 n번 원판을 to로 move
		3. by에 있는 (n-1)개를 recursive하게 : by -> from -> to
		*/
		hanoi(n - 1, from, to, by);
		move(from, to);
		hanoi(n - 1, by, from, to);
	}
}

void init_stack() {
	top = -1;
}

int push(int t) {
	if (top >= MAX - 1) {
		printf("Stack Overflow!!!\n");
		return -1;
	}
	else {
		stack[++top] = t;
		return t;
	}
}

int pop() {
	if (top < 0) {
		printf("Stack Underflow!!!\n");
		return -1;
	}
	else
		return stack[top--];
}

int stack_empty() {
	return (top < 0);
}

void print_stack() {
	for (int i = top; i >= 0; i--)
		printf("%d ", stack[i]);
	printf("\n");
}

void nr_hanoi(int n, int from, int by, int to); {
	init_stack();
}