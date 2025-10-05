#include "MyFloatArray20.h"

#include <cassert>
#include <iostream>

int main() {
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
    
    std::cout << "** TESTS PASSED **" << std::endl;
}