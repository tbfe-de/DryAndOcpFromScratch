#include "MyThrowingArray.h"

#include <cassert>
#include <functional>
#include <iostream>
#include <string>
#include <type_traits>

template<typename TypeOfExpectedException>
void verify_exception_thrown(std::string what_message_text,
                             std::function<void()> func) {
    // NOTE: !!! this is experimental code !!!
    // an improved version should do better reporting of the failure,
    // like what was expected and what actually came in (see below)
    try {
        func();
        assert(!"Expected exception not thrown");
        // TBD: report what the expected exception would have been
    } catch (const TypeOfExpectedException& ex) {
        // TBD: expected exception (type) was thrown ... (OK)
        assert(ex.what() == what_message_text);
        // ... but if not the expected message report difference
    } catch (const std::exception& ex) {
        assert(!"Unexpected standard exception thrown");
        // TBD: report which exception and the message
    }
    catch (...) {
        assert(!"Unexpected non-standard exception type thrown");
    }
}

class MyClass {};

int main() {

    MyThrowingArray<MyClass, 55> obj;
    assert((std::is_same_v<decltype(obj)::value_type, MyClass>)); 
    assert(obj.size() == 55);
 
    using MyFloatArray20 = MyThrowingArray<float, 20>;
    MyFloatArray20 arr{};

    arr[3] = 1.0f;
    assert(arr[3] == 1.0f);
    verify_exception_thrown<std::out_of_range>(
            "index out of bounds",
            [&] { arr[42]; });

    using MyStringArray20 = MyThrowingArray<std::string, 20>;
    MyStringArray20 arr2{};

    arr2[17] = "hello, world!";
    assert(arr2[17] == "hello, world!");
    
    std::cout << "** TESTS PASSED **" << std::endl;
}