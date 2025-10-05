#ifndef MY_THROWING_ARRAY_H
#define MY_THROWING_ARRAY_H

#include "MyUncheckedArray.h"

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T, size_t N>
class MyThrowingArray : public MyUncheckedArray<T, N> {
public:
    using value_type = T;
private:
    value_type data_[N];
    void check_bounds(size_t index) const;
public:
    constexpr auto size() const noexcept { return N; }
    auto operator[](std::size_t index) -> value_type& {
        check_bounds(index);
        return data_[index];
    }
    auto operator[](std::size_t index) const -> value_type const& {
        check_bounds(index);
        return data_[index];
    }

};

template<typename T, size_t N>
void MyThrowingArray<T, N>::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
         "If `index` has a signed type a check for `index < 0`"
        " must be added to the test in the line below");
    if (index >= size()) throw std::out_of_range("index out of bounds");
}

#endif // include guard