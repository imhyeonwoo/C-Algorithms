#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX 20

int stack[MAX];
int top;	// index for the top of stack

/* Function Prototypes */
void init_stack();
int push(int t);
int pop();
void print_stack();
void move(int from, int to);
void r_hanoi(int n, int from, int by, int to);
int is_stack_empty();
void nr_hanoi(int n, int from, int by, int to);

int main(void) {
	init_stack();
	push(3); push(6); push(9); push(1); push(6); push(3);
	print_stack();
	printf("\n");

	printf("Conduct pop\n");
	pop();
	print_stack();
	printf("\n");

	printf("Push 4,8,7,2,0,5,8,1\n");
	push(4); push(8); push(7); push(2); push(0); push(5); push(8); push(1);
	print_stack();
	printf("\n");

	init_stack();
	printf("\n");

	printf("Conduct Pop\n");
	pop();
	printf("\n");

	/* ========================================================================== */
	/* ============== Convert Hanoi Tower Problem to Non-Recursive ============== */
	/* ========================================================================== */
	printf("Hanoi Tower Problem (Recursive)\n");
	r_hanoi(4, 1, 2, 3);
	printf("\n");

	printf("Hanoi Tower Proble (Non-Recursive)\n");
	nr_hanoi(4, 1, 2, 3);

	return 0;
}

/* Function Implementations */
void init_stack() {
	printf("Stack Initialized!!!\n");
	top = -1;
}

int push(int t) {
	if (top >= MAX - 1) {
		printf("Stack Overflow!!!\n");
		return -1;
	}

	stack[++top] = t;
	return t;
}

int pop() {
	if (top < 0) {
		printf("Stack Underflow!!!\n");
		return -1;
	}

	return stack[top--];
}

void print_stack() {
	for (int i = top; i >= 0; i--) {
		printf("%d ", stack[i]);
	}
	printf("\n");
}

void move(int from, int to) {
	printf("Move from %d to %d\n", from, to);
}

void r_hanoi(int n, int from, int by, int to) {
	/* Terminate Condtion */
	if (n == 1)
		move(from, to);
	else {
		r_hanoi(n - 1, from, to, by);
		move(from, to);
		r_hanoi(n - 1, by, from, to);
	}
}

int is_stack_empty() {
	if (top == -1)
		return 1;
	else
		return 0;
}

void nr_hanoi(int n, int from, int by, int to) {
	// Task is Done?
	int done = 0;
	init_stack();
	while (!done) {
		while (n > 1) {
			push(to);
			push(by);
			push(from);
			push(n);

			// Exchange by and to
			n--;
			push(to);
			to = by;
			by = pop();
		}
		move(from, to);

		if (!is_stack_empty()) {
			n = pop();
			from = pop();
			by = pop();
			to = pop();
			move(from, to);

			// Exchange from and by
			n--;
			push(from);
			from = by;
			by = pop();
		} else
			done = -1;
	}
}