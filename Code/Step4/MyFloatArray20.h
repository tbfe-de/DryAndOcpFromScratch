#ifndef MY_FLOAT_ARRAY_20_H
#define MY_FLOAT_ARRAY_20_H

#include <cstddef>

class MyFloatArray20 {
    using value_type = float;
    value_type data_[20];
public:
    decltype(auto) operator[](std::size_t index) {
        return data_[index];
    }

    auto operator[](std::size_t index) const { 
        return data_[index];
    }
};

#endif // include guard
