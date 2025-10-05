#ifndef MY_ARRAY_BASE_H
#define MY_ARRAY_BASE_H

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T, size_t N, typename BoundsChecker>
class MyArray_Base : public BoundsChecker {
public:
    using value_type = T;
private:
    value_type data_[N];
public:
    constexpr auto size() const noexcept { return N; }
    auto operator[](std::size_t index) -> value_type& {
        BoundsChecker::template check_bounds<N>(index);
        return data_[index];
    }
    auto operator[](std::size_t index) const -> value_type const& {
        BoundsChecker::template check_bounds<N>(index);
        return data_[index];
    }
};

#endif // include guard