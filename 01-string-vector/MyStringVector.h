//2019323043 신동현
#include <string>

class MyStringVector
{
public:
    // 1. 기본 생성자
    MyStringVector();

    // 2. 복사 생성자
    MyStringVector(const MyStringVector& v);

    // 3. 소멸자
    ~MyStringVector();

    // 4. 할당 연산자
    MyStringVector& operator=(const MyStringVector& v);

    // 5. += 연산자
    MyStringVector& operator+=(const MyStringVector& v);

    // 6. [] 연산자 (인덱스로 접근)
    std::string& operator[](size_t index);
    const std::string& operator[](size_t index) const;

    // 7. push_back 함수
    void push_back(const std::string& s);

    // 8. pop_back 함수
    void pop_back();

    // 9. capacity 함수
    size_t capacity() const;

    // 10. size 함수
    size_t size() const;

    // 11. shrink_to_fit 함수
    void shrink_to_fit();

    // 12. reserve 함수
    void reserve(size_t n);

    // 13. is_empty 함수
    bool is_empty() const;

    // 14. clear 함수
    void clear();

private:
    std::string* str_data; // 문자열 데이터 포인터 (동적 배열)
    size_t _size;          // 현재 저장된 문자열의 개수
    size_t _capacity;      // 할당된 메모리 크기
};
#pragma once
