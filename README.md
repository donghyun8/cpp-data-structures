# C++ Data Structures

C++ 자료구조 과제 모음.

| 폴더 | 내용 |
| --- | --- |
| [01-string-vector](01-string-vector) | 동적 배열 기반 문자열 벡터. 복사·대입, 용량 관리, 연산자 오버로딩 |
| [02-expression-calculator](02-expression-calculator) | 스택을 이용한 중위식 → 후위식 변환과 정수 수식 계산 |
| [03-heap-display](03-heap-display) | STL 힙 연산을 이용한 문자 삽입·삭제와 트리 출력 |

## 빌드

Linux·WSL의 G++와 GNU Make 사용.

```bash
make
```

## 실행

```bash
# 문자열 벡터 사용 예제
./build/string-vector

# 수식 계산: 한 줄에 식 하나, EOI로 종료
printf '2+3*4\n(2+3)*4\nEOI\n' | ./build/expression-calculator

# 힙: i문자로 삽입, d로 최댓값 삭제, e로 입력 종료 후 출력
printf 'iA iC iB d e\n' | ./build/heap-display
```

당시 작성한 과제 코드를 바탕으로 파일 인코딩과 줄바꿈을 UTF-8·LF로 통일.
