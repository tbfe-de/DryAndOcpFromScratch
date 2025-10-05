#ifndef MY_UNCHECKED_ARRAY_H
#define MY_UNCHECKED_ARRAY_H

#include "MyArray_Base.h"

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T, size_t N>
class MyUncheckedArray : public MyArray_Base<T, N> {
public:
    using value_type = T;
private:
    virtual void check_bounds(size_t) const override { /*empty*/ }
};

#endif // include guard