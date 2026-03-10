
record
 함수에서 두 가지 문제를 발견했습니다.

문제 1: 

rec
 배열이 선언되지 않음 (가장 큰 문제)

record
 함수는 rec[index++]를 사용하지만, 

rec
은 

main
 함수 내의 지역 변수입니다. 

record
 함수는 

rec
을 인식하지 못합니다.

c
// record 함수 — rec을 모름!
void record(int x, int y) {
    static int index = 0;
    rec[index++] = x;   // ❌ rec이 선언되지 않음
    rec[index++] = y;   // ❌
}
// main 함수 — rec이 여기에만 있음
void main() {
    int* rec;
    rec = (int*)calloc(MAZE_SIZE * MAZE_SIZE, sizeof(int));
    ...
}
해결 방법: 

rec
을 전역 변수로 선언하거나, 

record
 함수에 매개변수로 넘겨줍니다.

문제 2: 

forward
 호출 시 &y & dir ← 연산자 오류 (Line 80)
c
forward(&x, &y & dir);   // ❌ &y & dir → 비트AND 연산
forward(&x, &y, dir);    // ✅ 세 번째 인수 쉼표 누락
&y & dir은 &y와 dir의 비트AND 연산이 되어버려, 

forward
가 잘못된 인자를 받게 됩니다.

수정 코드
두 문제를 동시에 고치겠습니다:

Edited
+4
-2
lint 경고가 생긴 이유는 int* rec; 전역 선언을 추가하면서 #define MOUSE 2 위에 위치하게 되어 순서가 바뀐 것입니다. 파일을 확인하고 순서를 정돈하겠습니다.

Analyzed
int* rec;이 #define MOUSE 2 바로 위에 끼어서 lint가 "macro redefined" 경고를 냄. #define 블록 다음으로 이동시키면 해결됩니다.