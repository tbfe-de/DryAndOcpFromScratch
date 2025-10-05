#include "MyArray20.h"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    using MyFloatArray20 = MyArray20<float>;
    MyFloatArray20 arr{};
    arr[3] = 1.0f;
    assert(arr[3] == 1.0f);
    try {
        arr[42];
        assert(!"Should not reach here");
    }
    catch(const std::exception& e) {
        assert(e.what() == std::string("index out of bounds"));
    }
    using MyStringArray20 = MyArray20<std::string>;
    MyStringArray20 arr2{};
    arr2[17] = "hello, world!";
    assert(arr2[17] == "hello, world!");
    
    std::cout << "** TESTS PASSED **" << std::endl;
}