#ifndef MY_FLOAT_ARRAY_20_H
#define MY_FLOAT_ARRAY_20_H

#include <cstddef>

class MyFloatArray20 {
    using value_type = float;
    value_type data_[20];
public:
    value_type& operator[](std::size_t index);
    value_type const& operator[](std::size_t index) const;
};

#endif // include guard