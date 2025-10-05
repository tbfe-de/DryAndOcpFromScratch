#include "MyStringArray20.h"

#include <stdexcept>
#include <type_traits>

using std::size_t;

void MyStringArray20::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
                  "If 'index' is signed, check index >= 0");
    if (index >= 20) throw std::out_of_range("index out of bounds");
}
