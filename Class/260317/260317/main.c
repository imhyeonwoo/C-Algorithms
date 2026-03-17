#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX 20	// 10으로 하면 hanoi tower height 3 넘어가면 stack 크기 부족

int stack[MAX];
int top;

/* Function Prototypes */
void init_stack(void);
int push(int t);
int pop();
void move(int, int);
int is_stack_empty();
void nr_hanoi(int n, int from, int by, int to);

void main() {
	init_stack();
	//push(3);
	//push(6);

	//for (int i = 0; i <= top; i++) {
	//	printf("%d\n", stack[i]);
	//}

	/* Hanoi Tower Example */
	printf("If you want to quit, input '-1'");
	int height;

	while (1) {
		printf("\nInput the height of hanoi tower : ");
		scanf("%d", &height);

		if (height == -1)
			break;

		nr_hanoi(height, 1, 2, 3);
	}
}

/* Function Implementations */
void init_stack(void) {
	top = -1;
}

int push(int t) {
	if (top >= MAX - 1) {
		printf("\nStack Overflow!!!\n");
		return -1;
	}

	stack[++top] = t;
	return t;
}

int pop() {
	if (top < 0) {
		printf("\nStack Underflow!!!\n");
		return -1;
	}

	return stack[top--];
}

void move(int from, int to) {
	printf("Move from %d to %d\n", from, to);
}

int is_stack_empty() {
	if (top == -1)
		return 1;
	else
		return 0;
}

// non-recursvie Hanoi Tower problem : 이전 시간의 recursive 버전의 Hanoi Tower 문제 참고할 것
void nr_hanoi(int n, int from, int by, int to) {
	int done = 0;
	init_stack();
	while (!done) {
		while (n > 1) {
			push(to);
			push(by);
			push(from);
			push(n);

			// input_list1 : exchange by and to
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

			// input_list2 : exchange from and by
			n--;
			push(from);
			from = by;
			by = pop();
		}

		else
			done = -1;
	}
}