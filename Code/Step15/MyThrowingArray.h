#ifndef MY_THROWING_ARRAY_H
#define MY_THROWING_ARRAY_H

#include "MyArray_Base.h"

#include <cstddef>
using std::size_t;
#include <stdexcept>
#include <type_traits>

class MyThrowingArray_Details {
protected:
    template<size_t>
    void check_bounds(size_t index) const;
};

template<size_t N>
void MyThrowingArray_Details::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
         "If `index` has a signed type a check for `index < 0`"
        " must be added to the test in the line below");
    if (index >= N) throw std::out_of_range("index out of bounds");
}

template<typename T, size_t N>
using MyThrowingArray = MyArray_Base<T, N, MyThrowingArray_Details>;

#endif // include guard