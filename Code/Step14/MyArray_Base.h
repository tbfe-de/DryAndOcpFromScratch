#ifndef MY_ARRAY_BASE_H
#define MY_ARRAY_BASE_H

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T, size_t N>
class MyArray_Base {
public:
    using value_type = T;
private:
    value_type data_[N];
    virtual size_t adjust_bounds(size_t) const =0;
public:
    constexpr auto size() const noexcept { return N; }
    auto operator[](std::size_t index) -> value_type& {
        return data_[adjust_bounds(index)];
    }
    auto operator[](std::size_t index) const -> value_type const& {
        return data_[adjust_bounds(index)];
    }
};

#endif // include guard