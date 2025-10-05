#include "MyFloatArray20.h"

using std::size_t;

auto MyFloatArray20::operator[](size_t index)
    -> value_type& {
    return data_[index];
}

auto MyFloatArray20::operator[](size_t index) const
    -> value_type const& {
    return const_cast<MyFloatArray20*>(this)->operator[](index);
}