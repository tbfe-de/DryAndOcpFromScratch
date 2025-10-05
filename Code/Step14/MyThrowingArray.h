#ifndef MY_THROWING_ARRAY_H
#define MY_THROWING_ARRAY_H

#include "MyArray_Base.h"

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T, size_t N>
class MyThrowingArray : public MyArray_Base<T, N> {
    size_t adjust_bounds(size_t index) const override;
public:
    constexpr auto size() const noexcept { return N; }
};

template<typename T, size_t N>
size_t MyThrowingArray<T, N>::adjust_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
         "If `index` has a signed type a check for `index < 0`"
        " must be added to the test in the line below");
    if (index >= size()) throw std::out_of_range("index out of bounds");
    return index;
}

#endif // include guard