## Euclidean Examples

### 목차
1. Substraction & Replacement
2. Division-based
3. Via Recursion

---

### 내가 우선 무작정 해본 코드
```c
#include <stdio.h>

int main(void) {
	int a = 280, b = 30;

	// 최대공약수(GCD)는 둘 num 이하
	int num = a > b ? b : a;	// 조건 ? 참일 때 값 : 거짓일 때 값
	int gcd = 1;	// 임시 GCD (최대공약수는 최소 1)

	// GCD -> a, b 모두 나누어 떨어지게 -> 따라서 안 나누어 떨어지면
	for (int i = 1; i <= num; i++) {
		if (a % i == 0 && b % i == 0) {
			gcd = i;
		}
	}

	printf("GCD of %d and %d : %d \n", a, b, gcd);

	return 0;
}
```
- `for (int i = 0; i <= num; i++)` : `num`번 반복
- 내부 루프에서 하는 일
  - `a % i == 0 && b % i == 0` : `a`와 `b`를 `i`로 나누었을 때 나머지가 0인지 확인
  - `gcd = i` : 나머지가 0이면 `gcd`를 `i`로 업데이트
  - 한 번 반복당 상수 시간(O(1))
- 따라서, 전체 시간을 `num`에 비례
$\rightarrow$ O(num) = O(min(a,b))

---

### 1. Substraction & Replacement
```c
#include <stdio.h>

int main(void) {
	int a = 280, b = 30;

	/*
	Example1 : Find GCD using Subtraction & Replacement
	- gcd(a, b) = gcd(a-b, b)	(a > b)
	- gcd(a, b) = gcd(b, a)		(순서 바꿔도 동일)
	- gcd(a, 0) = a				(종료 조건)
	*/

	/*
	1. A와 B 중 큰 값을 A로
	2. A = A - B
	3. A가 B보다 작아지면 swap
	4. B가 0이 될 때까지 반복
	*/
	
	while (b != 0) {
		printf("GCD(%d, %d) \n", a, b);		// 과정 보여주는 용도
		
		// 항상 a >= b가 되도록 하기
		if (a < b) {
			// swap(a, b)
			int temp = a;
			a = b;
			b = temp;
			printf("[SWAP]GCD(%d, %d) \n", a, b);	// 과정 보여주는 용도
		}

		// 이제부터 a >= b -> sub & replacement
		a = a - b;
	}
	// while문 탈출 구간 -> 즉, b == 0이 된 순간 <=> gcd(a, b) = gcd(a, 0) = a

	printf("GCD of the two numbers = %d \n", a);

	return 0;
}
```
```bash
GCD(280, 30)
GCD(250, 30)
GCD(220, 30)
GCD(190, 30)
GCD(160, 30)
GCD(130, 30)
GCD(100, 30)
GCD(70, 30)
GCD(40, 30)
GCD(10, 30)
[SWAP]GCD(30, 10)
GCD(20, 10)
GCD(10, 10)
GCD(0, 10)
[SWAP]GCD(10, 0)
GCD of the two numbers = 10
```
---
- 주석 다는 Tip (by ChatGPT)
```c
// Euclid (subtraction): keep a>=b, replace (a,b)->(a-b,b) until b==0
while (b != 0) {
    if (a < b) { int t=a; a=b; b=t; }  // ensure a>=b
    a -= b;
}
```
---
### 2. Division-based : `mod` 사용
- `gcd(A, B)` = `gcd(mod(A,B), B)`
- `mod` : 나머지
  - `mod(A, B)` : A를 B로 나눈 나머지

```c
#include <stdio.h>

int main(void) {
    int a = 280, b = 30;
    
    /*
    Example2 : Division-based
    - gcd(a, b) = gcd(mod(a,b), b)  (a > b)
    - gcd(a, b) = gcd(b, a)         (순서 바꿔도 동일)
    - gcd(a, 0) = a                 (종료 조건)
    */

    /*
    1. A와 B 중 큰 값을 A로
    2. A = A % B
    3. A가 B보다 작아지면 swap
    4. B가 0이 될 때까지 반복
    */

    // 과정 출력(슬라이드처럼)
    printf("GCD(%d, %d)", a, b);

    while (b != 0) {
        int r = a % b;          // r = a mod b (나머지)

        // (a, b) <- (b, r)
        a = b;
        b = r;

        printf(" = GCD(%d, %d)", a, b);
    }

    // b==0이면 gcd는 a
    printf(" = %d\n", a);

    return 0;
}
```
- 1번 방식에 비해 2번 방식 : How many operations are significantly reduced?