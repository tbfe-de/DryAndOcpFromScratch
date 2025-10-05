#ifndef MY_UNCHECKED_ARRAY_H
#define MY_UNCHECKED_ARRAY_H

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T, size_t N>
class MyUncheckedArray {
public:
    using value_type = T;
private:
    value_type data_[N];
    virtual void check_bounds(size_t) const { /*empty*/ }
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