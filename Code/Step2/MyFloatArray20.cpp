#include "MyFloatArray20.h"

using std::size_t;

MyFloatArray20::value_type& MyFloatArray20::operator[](size_t index) {
    return data_[index];
}

MyFloatArray20::value_type const& MyFloatArray20::operator[](size_t index) const {
    return data_[index];
}