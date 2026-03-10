#include <stdio.h>
/*
- 1차원 배열을 가리키는 포인터
- 2차원 배열을 가리키는 포인터 (배열 포인터)
- 포인터 배열
- 더블 포인터 (**)
*/

int main(void) {
	int arr[10] = { 1,2,3,4,5,6,7,8,9,10 };

	int *parr = arr;
	int sum = 0;

	while (parr - arr <= 9) {
		sum += (*parr);		// sum에 parr의 값 더하기
		parr++;				
		/*
		- 초기 *parr == arr[0]	즉, parr == &arr[0]		(arr은 계속 &arr[0])
		- parr++;  ->  parr = parr +1  ->  pointer가 sizeof(int)만큼 이동  -> parr = &arr[1]
		- parr
		- 반복
		- parr[9]까지 왔음  ->  
		*/
	}
	/*
	/*
	초기 상태
	parr = arr = &arr[0]

	1번째 반복
	sum += *parr → arr[0]
	parr++ → parr = &arr[1]

	2번째 반복
	sum += *parr → arr[1]
	parr++ → parr = &arr[2]

	...

	parr = &arr[9] 까지 반복
	*/

	printf("Sum of elements of arr using pointer : %d \n", sum);

	return 0;
}