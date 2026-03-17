무한루프 돌아

현재 열려있는 두 파일을 확인해 볼게요.

Analyzed
Analyzed

260317/main.c
의 

nr_hanoi
 함수에 버그가 있습니다. 문제는 if (!is_stack_empty()) 블록이 while (!done) 루프 밖에 있어서 스택 팝과 done 설정이 절대 실행되지 않는다는 점입니다.

구조상 문제:

while (!done) {
    while (n > 1) { ... }  // n을 1까지 줄이고 push
    move(from, to);
    // ← 여기서 루프가 다시 돌아감, 아래 if는 실행 안 됨!
}
if (!is_stack_empty()) {  // ← while 밖에 있음 → 절대 안 옴
    ...
    done = -1;  // ← done이 바뀌지 않으니 무한루프
}
if/else 블록을 while 루프 안으로 넣어야 합니다.

Edited
+18
-18
수정 완료입니다!

원인 요약:

// 수정 전 (버그) — if/else가 while 밖에 있음
while (!done) {
    while (n > 1) { ... }
    move(from, to);
}                          // ← while이 여기서 닫힘
if (!is_stack_empty()) {   // ← 절대 도달 못함
    ...
}
else
    done = -1;             // ← done이 안 바뀌니 무한루프!
// 수정 후 — if/else를 while 안으로
while (!done) {
    while (n > 1) { ... }
    move(from, to);
    if (!is_stack_empty()) {   // ← 루프마다 체크
        ...
    }
    else
        done = -1;             // ← 스택이 비면 종료
}
중괄호 위치 하나 차이로 done = -1이 실행되지 않아서 루프가 끝나지 않았던 것입니다. 이제 스택이 비었을 때 done이 설정되어 정상 종료됩니다.