#ifndef MY_STRING_ARRAY_20_H
#define MY_STRING_ARRAY_20_H

#include <cstddef>
#include <string>

class MyStringArray20 {
    using value_type = std::string;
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

#endif // include guard