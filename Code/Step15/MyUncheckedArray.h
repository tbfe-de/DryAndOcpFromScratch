#ifndef MY_UNCHECKED_ARRAY_H
#define MY_UNCHECKED_ARRAY_H

#include "MyArray_Base.h"

#include <cstddef>
using std::size_t;
#include <stdexcept>

class MyUncheckedArray_Details {
protected:
    template<size_t>
    void check_bounds(size_t) const { /*empty*/ }
};

template<typename T, size_t N>
using MyUncheckedArray = MyArray_Base<T, N, MyUncheckedArray_Details>;

#endif // include guard