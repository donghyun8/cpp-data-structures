//2019323043 신동현
#include <iostream>
#include "MyStringVector.h"

int main() {
    // 1. 기본 생성자 테스트
    MyStringVector vec1;
    std::cout << "vec1 is empty: " << (vec1.is_empty() ? "true" : "false") << std::endl;

    // 2. push_back() 테스트
    vec1.push_back("hello");
    vec1.push_back("world");
    std::cout << "vec1 size after push_back: " << vec1.size() << std::endl;

    // 3. [] 연산자 테스트
    std::cout << "vec1[0]: " << vec1[0] << std::endl;
    std::cout << "vec1[1]: " << vec1[1] << std::endl;

    // 4. pop_back() 테스트
    vec1.pop_back();
    std::cout << "vec1 size after pop_back: " << vec1.size() << std::endl;

    // 5. 복사 생성자 테스트
    MyStringVector vec2(vec1);
    std::cout << "vec2 size (copy of vec1): " << vec2.size() << std::endl;

    // 6. 할당 연산자 테스트
    MyStringVector vec3;
    vec3 = vec1;
    std::cout << "vec3 size (assigned from vec1): " << vec3.size() << std::endl;

    // 7. += 연산자 테스트
    vec3 += vec2;
    std::cout << "vec3 size after +=: " << vec3.size() << std::endl;

    // 8. capacity(), size() 테스트
    std::cout << "vec3 capacity: " << vec3.capacity() << std::endl;
    std::cout << "vec3 size: " << vec3.size() << std::endl;

    // 9. reserve() 테스트
    vec3.reserve(10);
    std::cout << "vec3 capacity after reserve(10): " << vec3.capacity() << std::endl;

    // 10. shrink_to_fit() 테스트
    vec3.shrink_to_fit();
    std::cout << "vec3 capacity after shrink_to_fit: " << vec3.capacity() << std::endl;

    // 11. clear() 테스트
    vec3.clear();
    std::cout << "vec3 size after clear: " << vec3.size() << std::endl;
    std::cout << "vec3 is empty after clear: " << (vec3.is_empty() ? "true" : "false") << std::endl;

    return 0;
}
