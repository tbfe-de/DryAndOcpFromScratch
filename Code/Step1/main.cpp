#include <cstddef>
using std::size_t;

class MyFloatArray20 {
    float data_[20];
    using value_type = float;
public:
    value_type& operator[](size_t index) { return data_[index]; }
    value_type const& operator[](size_t index) const { return data_[index]; }
};

#include <iostream>

int main() {
    std::cout << "no tests yet" << std::endl;
}