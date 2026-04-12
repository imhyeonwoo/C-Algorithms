# malloc 실패 검사 코드 설명

## 코드

```c
if ((t = (dnode *)malloc(sizeof(dnode))) == NULL) {
    printf("Out of Memory!!!\n");
    return -1;
}
```

---

## 1. 코드 의미

이 코드는 **메모리 할당이 실패했는지 검사하는 코드**이다.

### 동작 과정

1. `malloc(sizeof(dnode))`
   - `dnode` 하나 크기의 메모리를 heap에 요청

2. 성공 시
   - 메모리 주소 반환
   - `t`에 저장됨

3. 실패 시
   - `NULL` 반환

---

## 2. NULL 체크 이유

```c
t->key = k;
```

만약 `t == NULL`이면:

👉 `NULL->key` 접근  
👉 프로그램 오류 (segmentation fault)

따라서 반드시 검사 필요

---

## 3. 언제 malloc이 실패하나

### 1. 메모리 부족
- heap에 남은 공간 없음

### 2. 너무 큰 요청
- 큰 배열 등 과도한 요청

### 3. fragmentation
- 총 메모리는 충분하지만
- 연속된 공간이 부족

### 4. 임베디드 환경
- STM32 등에서는 heap이 작아서 자주 발생 가능

---

## 4. 코드 해석 방식

```c
if ((t = malloc(...)) == NULL)
```

이 구조는:

1. malloc 수행
2. 결과를 t에 저장
3. 바로 NULL인지 검사

---

## 5. 풀어서 쓰면

```c
t = (dnode *)malloc(sizeof(dnode));

if (t == NULL) {
    printf("Out of Memory!!!\n");
    return -1;
}
```

👉 완전히 동일한 코드

---

## 6. 핵심 정리

- `malloc`은 실패하면 `NULL` 반환
- 반드시 NULL 체크 필요
- 체크 안 하면 런타임 에러 발생 가능

---

## 7. 한 줄 요약

👉 **"메모리 할당이 성공했는지 확인하는 안전 코드"**
