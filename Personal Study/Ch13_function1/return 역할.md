## C에서 `return`의 역할

### 기본
- C에서 `return`은 함수를 즉시 끝내고, 어떤 값을 바깥으로 돌려주는 명령

```c
int f() {
    return 3;
}
```
- 이 함수는 실행되면 3을 반환하고 바로 종료
- `int a = f();` $\rightarrow$ `a`에 3이 들어감

---

### `return 0`, `return 1`의 의미
- 소수 판별 함수 예시
```c
int is_prime(int num)
{
    if (num < 2>)
        return 0;

    for (int i = 2; i < num; i++)
    {
        if (num % i == 0)
            return 0;
    }

    return 1;
}
```
- `return` : 함수를 즉시 끝내고, 어떤 값을 바깥으로 돌려주는 명령
- `is_prime()` 함수의 목적
  - 소수이면 : 맞다
  - 소수가 아니면 : 아니다
  - $\rightarrow$를 판단
- 이런 `참/거짓` 성격의 결과는 C에서 보통 숫자로 표현
  - `0` : 거짓
  - `1` : 참
- 따라서, `is_prime()` 함수는 `num`이 소수이면 `1`을 반환하고, 소수가 아니면 `0`을 반환
- `int a = is_prime(7);` $\rightarrow$ `a`에 1이 들어감
- `int b = is_prime(6);` $\rightarrow$ `b`에 0이 들어감

---
### `is_prime()` 함수의 단계별 분석
- 1단계
  ```c
    if(num < 2)
        return 0;
  ```
  - `num`이 2보다 작으면 소수가 아니다
    - 소수는 2이상의 자연수 중에서 정의됨
  - 따라서, 더 볼 필요도 없이 바로 `return 0;`
  - 즉, "소수 아님"을 반환하고 함수 종료

- 2단계
  ```c
    for (int i = 2; i < num; i++)
    {
        if (num % i == 0)
            return 0;
    }
  ```
    - `2`부터 `num-1`까지 나눠보는 과정
    - `num % i == 0` : `num`이 `i`로 나누어떨어진다
      - `num`이 1과 자기 자신 외의 약수를 가진다는 의미
      - 즉, 소수가 아님
      - 그러면 그 순간 바로 `return 0;` $\rightarrow$ 함수 종료
  
  - 핵심 : 소수가 아니라는 사실을 발견한 순간, 더 이상 검사할 필요가 없다

- 3단계
  ```c
    return 1;
  ```
    - 여기까지 왔다?
      - 즉, `num`은 소수이다
    - 왜 **마지막**에 `return 1;`이 있는가?
      - 함수는 모든 경우에 대해 *반드시* 반환값을 가져야 한다
      - `is_prime()`는 반환형이 `int` $\rightarrow$ `int` 값을 반환해야 한다

---

### 참고 : `return`과 `break`의 차이
- `return`
  - 함수 자체를 종료
  - 값을 바깥으로 돌려줌
- `break`
  - 반복문(loop)만 종료
  - 함수는 계속 아래로 진행
  ```c
    for (int i = 0; i < 10; i++)
    {
        if (i == 3)
            break;
    }
    printf("End \n");
  ```
  - 이 경우 반복문만 끝나고 `printf("End \n");`는 실행됨
  
  ---

  ```c
    int f()
    {
        for (int i = 0; i < 10; i++)
        {
            if (i == 3)
                return 0;
        }
        printf("End \n);
    }
  ```
  - 이 경우 `i == 3`이 되는 순간 함수 자체가 **종료**됨
  - 따라서 `printf("End \n");`는 **절대 실행되지 않는다**
  - 즉, `return`은 훨씬 강력함