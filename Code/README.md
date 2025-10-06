# DRY and OCP From the Start

## Step0 - TODO

Review the code for duplications and propose possible ways to
avoid these.

## Step1 - ACHIEVED

* Multiple uses of the same type in several locations
* Identical implementation of `operator[]`

The type `float´ is used explicitly in more than one location. It
can be assumed if one of that location is changed to a different
type the others need to be changed too.

In case of the identical implementation not much can be done.
Their code appears to be exactly the same, but because of
`const`-correctness both need to return a different type.

## Step1 - TODO

Introduce a type alias for the multiply used type.

Also, from the single source file `main.cpp` extract the
definition of class `MyFloatArray20` into a header and an
implementation file (as usually is done in C++).

## Step1 - OPTIONAL

Discuss the purpose of the "include guard" in its usual form
(`#ifndef` - `#define` - `#endif`) vs. `#pragma once`.

Also discuss:

* in the first form the macro defined should rather start and
  end with one or two underscores or better not
* what additional considerations are necessary if the class
  `MyFloatArray20` were defined in a namespace of its own, as
  `my::FloatArray20`
* what are the pro's and con's of moving the common implementation
  of `operator[]` into a helper function

## Step2- ACHIEVED

The definition and implementation of `class MyFloatArray` is now
split into two files, as usually done.

## Step2 - TODO

Use `auto` together with the "trailing return type syntax" as
introduced with C++ 11 in both, the header and the implementation
file.

## Step2 - OPTIONAL

Try and discuss the various alternatives where to put the return
type qualifiers (`const` and `&` fo references).

Do you understand - at a level that you can explain it to others -
why `const` may appear twice after the function's argument list,
once directly after the functions argument list, and another once
after the arrow (`->`) that separates the trailing return type?

Do you have any idea what advantage the "trailing return type
syntax" (as introduced with C++11) could have and on that base
how a "best "practice guideline" might look like, based on *KISS*
and *POLS*?

## Step3 - ACHIEVED

## Step3 - TODO

Move the implementation of `operator[]` into the class definition,
ie. the header file and show how `auto&` or `decltype(auto)` may
be used as return type of the non-`const` version.

## Step3 - OPTIONAL

Also discuss:

* whether type alias should still be kept though it isn't used
* whether the file `MyFloatArray20` should be kept though it
  became an empty translation unit

## Step4 - ACHIEVED

For member functions defined outside a class the trailing return
type syntax allows to drop the class scope in front of an alias
defined in that class.

## Step4 - TODO

Revert back to the solution with

* file `MyFloatArray20.h` holding only the prototypes of
  `operator[]` inside the class definition and
* their implementation outside in file `MyFloatArray.cpp` 

Then use `const_cast` to delegate FROM the `const` version of
`MyFloatArray20::operator[]` TO the non-`const` version.

## Step4 - OPTIONAL

Discuss what would happen if the two implementations of
`MyFloatArray::operator[]` were moved

* FROM file `MyFloatArray.cpp`
* TO file `MyFloatArray.h`.

Discuss the variations under the aspect of both, *DRY* and *KISS*.

Compare forwarding from `const` to non-`const` with doing it vice
versa, from non-`const` to `const`.

## Step5 - ACHIEVED

In case `MyFloatArray20::operator[]` would need to assume more
responsibilities - like eg. index checking, only one function has
to be modified.

## Step5 - TODO

Add a `private` helper function `void check_bounds(size_t)` to
the class and call it from **both** implementations of
`MyFloatArray20`. The two `operator[] functions shall call this
function and what remains is just the simple `return`-statement
from the start. Hence these two function may moved back to the
class definition in the header file.

`MyFloatArray20i::check_bounds` will become the only function in
`MyFloatArray20.cpp`. It should do two things:

* At run-time check if the index is less than 20 and throw an
  `std::out_of_range` exception if this is not the case.  
  **As `size_t` is always an unsigned type you need NOT check for
  less than zero.**
* At compile-time use `static_assert` to make sure the argument
  type is actually an unsigned type - just in case someone might
  make that type signed and does not add checking of less than 0.

## Step6 - ACHIEVED

There is a run-time check for a valid index and compile time
check for the expectation the argument to the index operator is
an unsigned and needs not be tested against less than zero.

## Step6 - TODO

In preparation for turning this class into a template first use
"Copy&Paste programming to give `MyFloatArray20` a "sister"
called `MyStringArray20` which stores `std::string`-s instead of
`float`-s. Accordingly extend the tests in `mani.cpp`.

## Step7 - ACHIEVED

Giving a bad example by using Copy&Paste programming (= definitely
not DRY) but having verified th class actually works for different
types without delving deeper into the intricacies of the C++
template syntax.

## Step7 TODO

Unite the two classes `MyFloatArrray20` and `MyStringArray20`
as
```cpp
template<typename T> class MyArray20 {
// ...
};
```

**Note: Now all the code must go into the header file1***

## Step7 - OPTIONAL

Explain why a template cannot be compiled without the compiler
seeing the instantiation with concrete type.

Note: the tests can be kept if you add the following two type
aliases in `main`:

```cpp
using MyFloatArray20 = MyArray20<float>;
using MyStringArray20 = MyArray20<std:string>;
```

## Step8 - ACHIEVED

Having gone half the way on writing a tiny template class,
parametrized in a type.

## Step8 - TODO

Now do the obviously missing step to go all the way and add a
`size_t` template argument for the number of array elements.

## Step9 - ACHIEVED

Congrats - now the topic can will soon shift to OCP. The general
goal will be to make the class configurable wrt. its behavior if
an index is out of bounds.

## Step9 - TODO

To prepare this step it makes sense to rename `MyArray` to
`MyThrowingArray`. That way it can be clearly disambiguated from
other versions developed in follow-up steps.

## Step9 - OPTIONAL

As an unrelated change make the type and size currently
parametrized with `T` and `N` publicly visible with

* a type alias name `value_type` (already done)
* a `constexpr size_t size() const` member function.

Following TDD-style to implement nothing for which you don't have
a test feel free to add more tests to `main`.

## Step 10 - ACHIEVED

Everything is consistently renamed to indicate the
throwing behavior:

* the files
* the include guard
* the class itself (in its definition)
* the class used as scope (left side of `::`)

## Step10 - TODO

Again start with Copy&Paste programming:

* `MyThrowingArray.h` to be copied to `MyUncheckedArray.h`
* `MyThrowingArray.cpp` to be copied to `MyUncheckedArray.cpp`
* In both cases all the renaming to be done consistent
* **`MyUncheckedArray::check_bounds()`** implemented to do nothing
  at all
  


## Step10 - OPTIONAL

If you have a favorite framework for doing unit tests feel free to
change the main program to use it.

## Step 11 - ACHIEVED

...

# Step 11 - TODO

Make class that uses `MyUncheckedArray` the public base class
of `MyThrowingArray`. The member function `check_bounds` should
do nothing and gets overridden in the derived class.

Adapt the tests accordingly.

# Step 12 - TODO

Some people find it clearer if in an inheritance hierarchy only
leaf-classes were used to instantiate objects. Following this
rules would require three classes:

```cpp
class MyArray_Base {
  // common things of the next two and
  virtual void check_bounds() =0;
};

class MyUncheckedArray : public MyArray_Base {
  // empty implementation of `check_bounds`
};

class MyThrowingArray : public MyArray_Base {
  // throwing implementation of `check_bounds`
};
```

Again adapt the tests accordingly.

## Step13 - ACHIEVED.

## Step13 - TODO

Add another class `MyClampingArray` which "clamps" out of bounds
index values to the highest and lowest possible allowed values.

Now to achieve this `check_bounds a central location modify
`check_bounds` so that it returns the clamped value of the index
passed in to `operator[]`. The following needs to changed:

```cpp
class MyArrayBase {
  // ...
  virtual void check_bounds(size_t index) const =0
          ////------ previously returned nothing
  // ...
  value_type& operator[](size_t index) {
      check_bounds(index); // <---- called separately here
      return data[index];
  }
  value_type const& operator[](size_t index) const {
      check_bounds(index); // <---- adn here
      return data[index];
  }
  // ...
}
```

Into:

```cpp
class MyArrayBase {
  // ...
  virtual size_t check_bounds(size_t index) const =0
          ////------ now will return the clamped index
  // ...
  value_type& operator[](size_t index) {
      return data[check_bounds(index)];
                  ///////////////////---- now called here
  }
  value_type const& operator[](size_t index) const {
      return data[check_bounds(index)];
                  ///////////////////---- and here
}
// ...
```
## Step 14 - ACHIEVED

The `MyArray` class is now "closed" in regard to indexing, with
the behavior in case of out-of-bounds index is open to be adapted.
Basically done with the classic *"Template Method"* pattern as of
the GoF-book.

## Step14 - TODO

Modify the implementation into the *"Inverted Template Method"*
pattern.

# Step 15 - ACHIEVED

# Step 15 - OPTIONAL
