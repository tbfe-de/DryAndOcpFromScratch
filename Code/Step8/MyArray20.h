#ifndef MY_ARRAY_20_H
#define MY_ARRAY_20_H

#include <cstddef>
using std::size_t;
#include <stdexcept>

template<typename T>
class MyArray20 {
    using value_type = T;
    value_type data_[20];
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

template<typename T>
void MyArray20<T>::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
                  "If 'index' is signed, check index >= 0");
    if (index >= 20) throw std::out_of_range("index out of bounds");
}

#endif // include guard