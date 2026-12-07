//2019323043 신동현
#include "MyStringVector.h"
#include <iostream>
#include <cstdlib>

// 기본 생성자
MyStringVector::MyStringVector()
// precondition: 없음
// postcondition: 빈 벡터가 생성되고, _size와 _capacity는 0으로 설정됨.
{
    str_data = nullptr;
    _size = 0;
    _capacity = 0;
}

// 소멸자
MyStringVector::~MyStringVector()
// precondition: str_data가 가리키는 메모리가 존재할 수 있음
// postcondition: str_data가 가리키는 메모리가 해제됨.
{
    delete[] str_data;
}

// 복사 생성자
MyStringVector::MyStringVector(const MyStringVector& v)
// precondition: v는 유효한 MyStringVector 객체여야 함
// postcondition: v와 동일한 크기와 데이터를 가진 새로운 벡터가 생성됨.
{
    _size = v._size;
    _capacity = v._capacity;
    if (_capacity > 0)
    {
        str_data = new std::string[_capacity];
        for (size_t i = 0; i < _size; ++i)
        {
            str_data[i] = v.str_data[i];
        }
    }
    else
    {
        str_data = nullptr;
    }
}

// 복사 대입 연산자
MyStringVector& MyStringVector::operator=(const MyStringVector& v)
// precondition: v는 유효한 MyStringVector 객체여야 함
// postcondition: 객체는 v와 동일한 데이터와 크기로 갱신됨. 이전 데이터는 해제됨.
{
    if (this != &v) {
        delete[] str_data;

        _size = v._size;
        _capacity = v._capacity;

        if (_capacity > 0) {
            str_data = new std::string[_capacity];
            for (size_t i = 0; i < _size; ++i) {
                str_data[i] = v.str_data[i];
            }
        }
        else {
            str_data = nullptr;
        }
    }
    return *this;
}

// 벡터 추가 연산자
MyStringVector& MyStringVector::operator+=(const MyStringVector& v)
// precondition: v는 유효한 MyStringVector 객체여야 함
// postcondition: v의 데이터가 현재 벡터의 끝에 추가되고, 필요하면 용량이 확장됨.
{
    if (_size + v._size > _capacity) {
        reserve(_size + v._size);
    }

    for (size_t i = 0; i < v._size; ++i) {
        str_data[_size + i] = v.str_data[i];
    }
    _size += v._size;
    return *this;
}

// 인덱스 접근 연산자 (비상수)
std::string& MyStringVector::operator[](size_t index)
// precondition: index는 _size 미만이어야 함 (유효한 인덱스)
// postcondition: index 위치의 문자열이 반환됨.
{
    if (index >= _size) {
        std::cerr << "Index out of bounds!" << std::endl;
        exit(EXIT_FAILURE);
    }
    return str_data[index];
}

// 인덱스 접근 연산자 (상수)
const std::string& MyStringVector::operator[](size_t index) const
// precondition: index는 _size 미만이어야 함 (유효한 인덱스)
// postcondition: index 위치의 문자열이 상수 참조로 반환됨.
{
    if (index >= _size) {
        std::cerr << "Index out of bounds!" << std::endl;
        exit(EXIT_FAILURE);
    }
    return str_data[index];
}

// 요소 추가
void MyStringVector::push_back(const std::string& s)
// precondition: 없음
// postcondition: 벡터의 끝에 새로운 문자열 s가 추가됨. 필요하면 용량이 확장됨.
{
    if (_size == _capacity) {
        reserve(_capacity == 0 ? 1 : _capacity * 2);
    }
    str_data[_size++] = s;
}

// 마지막 요소 제거
void MyStringVector::pop_back()
// precondition: 벡터가 비어있지 않아야 함 (_size > 0)
// postcondition: 벡터의 마지막 요소가 제거되고, _size가 감소됨.
{
    if (_size > 0) {
        --_size;
    }
    else {
        std::cerr << "Vector is already empty!" << std::endl;
    }
}

// 용량 반환
size_t MyStringVector::capacity() const
// precondition: 없음
// postcondition: 벡터의 현재 용량(_capacity)이 반환됨.
{
    return _capacity;
}

// 크기 반환
size_t MyStringVector::size() const
// precondition: 없음
// postcondition: 벡터의 현재 크기(_size)가 반환됨.
{
    return _size;
}

// 사용하지 않는 메모리 축소
void MyStringVector::shrink_to_fit()
// precondition: 없음
// postcondition: _capacity가 _size와 같아짐. 불필요한 메모리가 해제됨.
{
    if (_size < _capacity) {
        std::string* new_data = new std::string[_size];
        for (size_t i = 0; i < _size; ++i) {
            new_data[i] = str_data[i];
        }
        delete[] str_data;
        str_data = new_data;
        _capacity = _size;
    }
}

// 메모리 할당
void MyStringVector::reserve(size_t n)
// precondition: n은 현재 _capacity보다 커야 함
// postcondition: _capacity가 n으로 확장되고, 기존 데이터는 그대로 유지됨.
{
    if (n > _capacity) {
        std::string* new_data = new std::string[n];
        for (size_t i = 0; i < _size; ++i) {
            new_data[i] = str_data[i];
        }
        delete[] str_data;
        str_data = new_data;
        _capacity = n;
    }
}

// 빈 벡터인지 확인
bool MyStringVector::is_empty() const
// precondition: 없음
// postcondition: 벡터가 비어 있으면 true, 그렇지 않으면 false가 반환됨.
{
    return _size == 0;
}

// 벡터 초기화
void MyStringVector::clear()
// precondition: 없음
// postcondition: 벡터의 크기가 0으로 설정되고, 용량은 변하지 않음.
{
    _size = 0;
}
