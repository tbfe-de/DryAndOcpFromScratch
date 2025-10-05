#ifndef MY_ARRAY_H
#define MY_ARRAY_H

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T, size_t N>
class MyArray {
    using value_type = T;
    value_type data_[N];
    void check_bounds(size_t index) const;
public:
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
void MyArray<T, N>::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
         "If `index` has a signed type a check for `index < 0`"
        " must be added to the test in the line below");
    if (index >= N) throw std::out_of_range("index out of bounds");
}

#endif // include guard