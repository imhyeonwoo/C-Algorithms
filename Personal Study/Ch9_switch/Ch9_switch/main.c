#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main() {
	int input;

	printf("My Pet Upgrade \n");
	printf("Select Task \n");
	printf("1.Feed ");
	printf("2.Shower ");
	printf("3.Sleep \n");

	scanf("%d", &input);

	switch (input) {
	case 1:
		printf("Yummy \n");
		break;
	
	case 2:
		printf("Fresh \n");
		break;
		
	case 3:
		printf("Zzz \n");
		break;

	default:
		printf("?? \n");
		break;
	}


	// C에서는 char, short, int, long이 모두 정수 타입

	char input2;
	printf("Enter Alphabet(lowercase) : ");

	scanf("%c", &input2);

	switch (input2) {
	case 'a':
		printf("a \n");
		break;
		
	case 'b':
		printf("b \n");
		break;

	case 'c':
		printf("c \n");
		break;

	default:
		printf("select a, b, or c");
		break;
	}

	return 0;
}