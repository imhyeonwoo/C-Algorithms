#include <stdio.h>

/* prototypes */
char copy_str(char *dest, const char *src);

struct Human {
	int age;
	int height;
	int weight;
};

int main(void) {
	struct Human Ihw;

	Ihw.age = 26;
	Ihw.height = 173;
	Ihw.weight = 80;
	printf("Ihw Info \n");
	printf("Age : %d \n", Ihw.age);
	printf("Height : %.2f \n", (float)Ihw.height / 100);
	printf("Weight : %d \n", Ihw.weight);

	return 0;
}

/* functions */
char copy_str(char *dest, const char *src) {

}