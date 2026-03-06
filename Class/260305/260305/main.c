#include <stdio.h>
#include <Windows.h>

int gcd_minus(int a, int b) {
	while (b != 0) {
		if (a < b) {
			// swap(a, b)
			int temp = a;
			a = b;
			b = temp;
		}
		a = a - b;
	}

	return a;
}

int gcd_mod(int a, int b) {
	while (b != 0) {
		int r = a % b;	// mod
		 //(a, b) <- (b, a%b)
		a = b;
		b = r;
	}

	return a;
}

int main(void) {
	// input two values
	int a = 280, b = 30;

	LARGE_INTEGER freq, start, stop;
	double t_sub, t_mod;

	QueryPerformanceFrequency(&freq);  // 1) PC 주파수(틱/초)

	 //--- subtraction 측정 ---
	QueryPerformanceCounter(&start);   // 2) 시작
	int val1 = gcd_minus(a, b);        // 3) 측정할 코드
	QueryPerformanceCounter(&stop);    // 4) 끝
	t_sub = (double)(stop.QuadPart - start.QuadPart) / (double)freq.QuadPart;

	// --- mod 측정 ---
	QueryPerformanceCounter(&start);
	int val2 = gcd_mod(a, b);
	QueryPerformanceCounter(&stop);
	t_mod = (double)(stop.QuadPart - start.QuadPart) / (double)freq.QuadPart;

	// 결과 출력
	printf("GCD using Subtraction : %d\n", val1);
	printf("Time (Subtraction)    : %.9f sec\n", t_sub);

	printf("GCD using Division(mod): %d\n", val2);
	printf("Time (mod)            : %.9f sec\n", t_mod);

	return 0;
}