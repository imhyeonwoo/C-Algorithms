#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX 10	// 10으로 하면 hanoi tower height 3 넘어가면 stack 크기 부족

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
	/*
	1. Push 3, 6, 9, 1, 6, 3 and print top -> bottom (DONE)
	2. Conduct pop and print top -> bottom	(DONE)
	3. Push 4, 8, 7, 2, 0, 5, 8, 1, ... => what would happen? : Stack Overflow	(DONE)
	4. Initialize your stack <=> top을 -1로랑 같은 의미	(DONE)
	5. Conduct pop => what would happen? : Stack Underflow
	*/
	init_stack();
	push(3); push(6); push(9); push(1); push(6); push(3);
	// printf("%d\n", top);
	for (int i = top; i >= 0; i--) {
		printf("%d\n", stack[i]);
	}
	printf("\n");

	pop();
	for (int i = top; i >= 0; i--) {
		printf("%d\n", stack[i]);
	}

	// 현재 Stack 현황 : top->bottom : 6 1 9 6 3 -> 5칸 남음
	push(4); push(8); push(7); push(2); push(0); 
	// 여기서부터 Stack Overflow 예정 (확인을 위해 push는 함)
	push(5); push(8); push(1);
	for (int i = top; i >= 0; i--) {
		printf("%d\n", stack[i]);
	}

	//init_stack();
	top = -1;	// functions same as init_stack()
	//for (int i = top; i >= 0; i--) {
	//	printf("%d\n", stack[i]);
	//}
	
	pop();	// Since top == -1, Stack Underflow will occur!
	printf("\n");


	/* Hanoi Tower Example */
	printf("Hanoi Tower Example\n");
	init_stack();
	printf("\nIf you want to quit, input '-1'");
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
	printf("Stack Initialized!\n");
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