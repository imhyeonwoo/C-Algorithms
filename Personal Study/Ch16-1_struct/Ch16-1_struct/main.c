#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* Function Prototypes */
char copy_str(char *dest, const char *src);

struct Human {
	int age;
	int height;
	int weight;
};

struct Books {
	/* 책 이름 */
	char name[30];
	/* 저자 이름 */
	char auth[30];
	/* 출판사 이름 */
	char publ[30];
	/* 빌려졌나요? */
	int borrowed;		// int borrowed = 0; 처럼 구조체 정의 부분에서는 어떠한 경우에도 값을 할당 불가 (설계도 안에 값 넣지 말 것)
};
/*
C에서의 문자열 = char 배열 로 저장함
즉, char name[30]; -> 책 이름을 최대 29글자 정도 저장할 수 있는 공간(왜냐면 맨 뒤에 \0까지 고려해야함)
C에서는 python처럼 string 타입이 따로 없음 -> 따라서 char 배열로 문자열 저장해야함
*/

int main(void) {
	struct Human Ihw;

	Ihw.age = 26;
	Ihw.height = 173;
	Ihw.weight = 80;
	printf("Ihw Info \n");
	printf("Age : %d \n", Ihw.age);
	printf("Height : %.2f \n", (float)Ihw.height / 100);
	printf("Weight : %d \n", Ihw.weight);
	printf("\n");

	//struct Books Harry_Potter;

	//copy_str(Harry_Potter.name, "Harry Potter");
	//copy_str(Harry_Potter.auth, "J.K Rolling");
	//copy_str(Harry_Potter.publ, "Scholastic");
	//Harry_Potter.borrowed = 0;

	struct Books Harry_Potter = { "Harry Potter", "J.K Rolling", "Scholastic", 0 };

	printf("Book Name : %s\n", Harry_Potter.name);
	printf("Author Name : %s\n", Harry_Potter.auth);
	printf("Publisher Name : %s\n", Harry_Potter.publ);
	printf("\n");

	struct Books book_list[3];	// struct Books가 하나의 타입임

	for (int i = 0; i < 3; i++) {
		printf("Input Book no.%d Info : ", i);
		scanf("%29s %29s %29s", book_list[i].name, book_list[i].auth, book_list[i].publ);	// %29s -> 앞에서 29글자까지만 저장 -> 오버플로우 방지
		book_list[i].borrowed = 0;
	}

	for (int i = 0; i < 3; i++) {
		printf("---------------------------\n");
		printf("Book %s Info\n", book_list[i].name);
		printf("Author : %s\n", book_list[i].auth);
		printf("Publihser : %s\n", book_list[i].publ);
		if (book_list[i].borrowed == 0)
			printf("Not borrowed\n");
		else
			printf("Borrowed\n");
	}

	return 0;
}

/* Functions Implementation */
char copy_str(char *dest, const char *src) {
	while (*src) {
		*dest = *src;
		src++;
		dest++;
	}

	*dest = '\0';

	return 1;
}