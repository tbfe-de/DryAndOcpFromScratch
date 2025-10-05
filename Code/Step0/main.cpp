#include <cstddef>
using std::size_t;

class MyFloatArray20 {
    float data_[20];
public:
    float& operator[](size_t index) { return data_[index]; }
    float const& operator[](size_t index) const { return data_[index]; }
};

#include <iostream>

int main() {
    std::cout << "no tests yet" << std::endl;
}