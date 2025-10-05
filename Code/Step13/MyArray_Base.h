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
    virtual void check_bounds(size_t) const =0;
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

#endif // include guard