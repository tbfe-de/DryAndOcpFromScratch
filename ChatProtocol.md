# DRY and OCP From Scratch

## How it all began

```cpp
class MyFloatArray20 {
    float data_[20];
public:
    float& operator[](size_t index) { return data_[index]; }
    float const& operator[](size_t index) const { return data_[index]; }
};
```

### Why the repetition (for now) may be acceptable

* Two versions of `operator[]` serve **different use cases**:
  * **Non-const version**: Allows modification (`arr[3] = 1.0f`)
  * **Const version**: Allows read-only access on const instances

* While they look almost identical, both are **necessary in C++**
* Cannot yet factor out logic easily without **losing clarity or correctness**
* There are already improvements planed that will:
  * Turn the class into a **generic template**
  * Replace duplication using **common helpers or base classes**

--------------------------------------------------------------------------------

## A simple improvement to centralize adaptions

```cpp
class MyFloatArray20 {
    using value_type = float;
    value_type data_[20];
public:
    value_type& operator[](size_t index) { return data_[index]; }
    value_type const& operator[](size_t index) const { return data_[index]; }
};
```

### Reducing duplication with a type alias

```cpp
using value_type = float;
value_type data_[20];
// ...
value_type& operator[](size_t index)
value_type const& operator[](size_t index) const
```

* The type `float` was **used in multiple places**
* By introducing `value_type`, we **centralize the type definition**
* Makes it easy to **change the element type** in just one place
* Boosts maintainability and reduces the chance of inconsistent updates
* A step toward making the class **generic or reusable**

### `using` vs. `typedef`: Modern C++ Style

* `using value_type = float;`
  ➤ Introduced in **C++11**
* Equivalent classic syntax:

  ```cpp
  typedef float value_type;
  ```

* In simple cases, both forms are **functionally identical**
* `using` is:

  * **More readable**, especially with complex types
  * **Essential for templates** involving parameter packs  
    (see below, covered later in more detail)

    ```cpp
    template<typename T>
    using ptr = T*; // not possible with typedef
    ```

### Should the type alias be `public`?

**Pros**

* Makes the type **accessible from outside** the class
  * Enables traits, templates, or generic utilities
  * Aligns with standard container patterns (e.g., `std::vector::value_type`)

**Cons**

* Exposes **implementation detail** if the type isn’t meant to be reused
* Can make future refactoring **more difficult** if external code depends on it

**Advice:**

* Make it **public** if you want your class to behave like a **container**
* Keep it **private** if it’s an **internal helper only**

### Alternative: Use `auto` / `decltype(auto)` for return types

```cpp
class MyFloatArray20 {
    float data_[20];
public:
    auto& operator[](size_t index) { return data_[index]; }
    decltype(auto) operator[](size_t index) const { return data_[index]; }
};
```

* `auto&` infers the return type **by value category** (reference here)
* `decltype(auto)` captures the **exact return type**, including reference and constness
* Works well here, avoids repeating the type name entirely
* Introduced in **C++14**, useful especially when the return type is complex or derived

⚠️ Still not suitable if you plan to **document or expose** `value_type` explicitly

--------------------------------------------------------------------------------

* 🧑🏻‍💻 Split the class into header file and implementation
* 🧑🏻‍💻 Show how reduce "syntax noise" with C++11's *"Trailing Return Type Syntax"*

## Mitigate Some "Syntax Noise"

For the member functions implemented outside of the class another form of
repetition becomes obvious.

### `MyFloatArray20::` Needs To Appear Twice per Function

```cpp
MyFloatArray20::value_type& MyFloatArray20::operator[](size_t index) {
    return data_[index];
}
```

* In a separate implementation file, **each symbol must be fully qualified**
* `MyFloatArray20::operator[]` tells the compiler this function belongs to the class
* `MyFloatArray20::value_type` ensures we’re referring to the class’s **nested alias**
* C++ requires both scopes for correctness and clarity
  ➤ Even though it looks redundant, it’s **not**—both parts do different jobs

### How the *Trailing Return Type Syntax* can be advantageous

```cpp
auto MyFloatArray20::operator[](size_t index)
    -> value_type& {
    return data_[index];
}
```

* Introduced in **C++11**, **trailing return types** (`-> type`) make return types more flexible
* We can write `value_type` without needing the `MyFloatArray20::` prefix again
* Especially helpful when:
  * Return type is **long or templated**
  * You want to keep the **signature cleaner up front**
* Still need class scope once for the function name
  ➤ But avoids **duplicate scope prefixes**

--------------------------------------------------------------------------------

## Getting Rid Of Header Files With C++20 Modules

**NOTE:** when this was put into a practical exercise it turned out that
even in 2025 C++20 modules were a bit rough to use. The two most often used
open source compilers (*GCC* and *Clang*) cannot be controlled with the same
command line switches when modules need to be created. While ChatGPT continued
to use C++20 modules in the code examples for further steps, in the practical
exercise I switched back to header and implementation files.

**File: `myfloatarray20.ixx`**

```cpp
export module myfloatarray20;

export class MyFloatArray20 {
    using value_type = float;
    value_type data_[20];
public:
    value_type& operator[](size_t index);
    value_type const& operator[](size_t index) const;
};

value_type& MyFloatArray20::operator[](size_t index) {
    return data_[index];
}

value_type const& MyFloatArray20::operator[](size_t index) const {
    return data_[index];
}
```

**File: `main.cpp`**

```cpp
import myfloatarray20;

int main() {
    // MyFloatArray20 can be used here as usual
}
```

* **Modules** replace traditional headers with **compiled interfaces**
* Avoids **redundant declarations** and **macro pollution**
* Significantly reduces **compilation time** and improves **encapsulation**
* Still a newer feature — best supported in modern compilers (e.g., MSVC, Clang,
  GCC with flags)

--------------------------------------------------------------------------------

## Still Not Quite There With DRY

```cpp
class MyFloatArray20 {
    float data_[20];
public:
    float& operator[](size_t index) { return data_[index]; }
    float const& operator[](size_t index) const { return data_[index]; }
};
```

### Why the Repetition Is (For Now) Acceptable

* Two versions of `operator[]` serve **different use cases**:

  * **Non-const version**: Allows modification (`arr[3] = 1.0f`)
  * **Const version**: Allows read-only access on const instances
* While they look almost identical, both are **necessary in C++**
* Cannot yet factor out logic easily without **losing clarity or correctness**
* Later improvements will show how to:

Perfect! Here’s how the next **Level 2 code slide** and three **explanation slides** would be structured.

--------------------------------------------------------------------------------

## DRY Gone Too Far?

In some situations when you try to avoid repetition, you may need to weigh the
advantage against KISS.

### A Shared Implementation Using `const_cast`

```cpp
class MyFloatArray20 {
    using value_type = float;
    value_type data_[20];
public:
    value_type& operator[](size_t index);
    value_type const& operator[](size_t index) const;
};

auto MyFloatArray20::operator[](size_t index)
    -> value_type& {
    return data_[index];
}

auto MyFloatArray20::operator[](size_t index) const
    -> value_type const& {
    return const_cast<MyFloatArray20*>(this)->operator[](index);
}
```

* Code deduplication by forwarding one `operator[]` to the other
* Uses `const_cast` to call non-const version from the const one
* ⚠️ But here the added indirection **hurts readability**
* For such trivial logic, DRY is arguably **counterproductive**

---

### Why do it this way?

Here `const_cast` is used to forward from `const` to the non-`const``
implementation:

* `const_cast` removes the `const` qualifier from a pointer or reference
* Needed here to **avoid recursion**:

* Without it, `operator[]` would call itself endlessly
* Safe **only if** the data isn't truly const (as it isn't here)
* General rule:
  ➤ Casting away `const` is **undefined behavior** if the object was declared `const` originally
* Acceptable when used **carefully** inside a class on `this` pointer

### Reversing It: Forward from non-`const` to `const`

This leads to even more convoluted code (= less KISS):

```cpp
auto MyFloatArray20::operator[](size_t index)
    -> value_type& {
    return const_cast<value_type&>(
        const_cast<MyFloatArray20 const*>(this)->operator[](index)
    );
}
```

* It requires even two `const_cast`-s:

  * to convert `this` to a `const` pointer
  * to cast away `const` on the return value
* More verbose and **even less readable**
* Adds complexity for no gain in this case

### Even More Variations - Even Less Readability

Version 1 (one cast):

```cpp
return const_cast<MyFloatArray20&>(*this).operator[](index);
```

Version 2 (two casts):

```cpp
return const_cast<value_type&>(
    static_cast<MyFloatArray20 const&>(*this).operator[](index)
);
```

* Both versions achieve the same forwarding behavior
* One works directly on `*this` as a reference
* The second adds an **explicit conversion to `const&`**, then casts back
* Slight semantic difference, but both rely on the same **safe assumption**:

* `*this` isn't truly `const` (we control the object)

--------------------------------------------------------------------------------

## Clean Separation: Bounds Checking in a `const` Helper

```cpp
export module myfloatarray20;

export class MyFloatArray20 {
    using value_type = float;
    value_type data_[20];
    void check_bounds(size_t index) const;
public:
    value_type& operator[](size_t index);
    value_type const& operator[](size_t index) const;
};

void MyFloatArray20::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
                  "If 'index' is signed, check index >= 0");
    if (index >= 20) throw std::out_of_range("index out of bounds");
}

auto MyFloatArray20::operator[](size_t index) -> value_type& {
    check_bounds(index);
    return data_[index];
}

auto MyFloatArray20::operator[](size_t index) const -> value_type const& {
    check_bounds(index);
    return data_[index];
}
```

### Why This Is the Cleanest and Most Maintainable Version

* ✔ **No duplication** of bounds checking or `static_assert` logic
* ✔ Helper method ensures a **single point of truth** for index validation
* ✔ `check_bounds` is `const`, so both `operator[]` versions can call it directly
* ✔ Clear separation of **validation logic** from **data access logic**
  ➤ Promotes **Single Level of Abstraction (SLA)**
* ✔ Each function has a **single responsibility**
  ➤ `check_bounds` = safety, `operator[]` = access
* ✔ Easier to evolve later (e.g., make bounds customizable)
* ✔ Improved readability and **self-documenting structure**

--------------------------------------------------------------------------------

## How Open Is Our Code for Extension? (OCP Perspective)

* Can we **adapt or extend** the class to new use cases **without modifying it**?
* Could we, for example:

  * Use **different element types** (e.g., `int`, `double`, `std::string`)
  * Support **different array sizes** (e.g., 10, 100, or dynamic size)
  * Add **logging, bounds policies, statistics**, etc.
* Current design is **not open for extension**:

  * `float` and size `20` are **hardcoded**
  * Requires **modifying the class** to change its behavior
* Our goal: make it **open to new requirements**, but **closed to breaking changes**
  ➤ Without rewriting or duplicating code
* Leads naturally to using **templates, traits, and policy-based design**

Excellent setup! Here's a **Level 2 slide with a table** that shows how the current class is **not yet open for extension**, detailing what needs to change for each variation, and the associated risks:

### What Must Change to Adapt Our Class (Pre-OCP Refactoring)

| New Class Name             | Description                                          | Code Locations Affected                               | Risk / Weakness                                                |
| -------------------------- | ---------------------------------------------------- | ----------------------------------------------------- | -------------------------------------------------------------- |
| **MyStringArray20**        | Store `std::string` instead of `float`               | `value_type` alias, `data_` declaration, return types | Missing a `float` use could cause a **type mismatch**          |
| **MyFloatArray1000**       | Store 1000 elements instead of 20                    | `data_` declaration, `check_bounds()` logic           | Hardcoded size makes it easy to **forget bound check update**  |
| **MyClampingFloatArray20** | Out-of-bounds indices are **clamped** to valid range | `check_bounds()` logic                                | Silent errors if clamping is unintended                        |
| **MyThrowingFloatArray20** | Current version: throws on out-of-bounds access      | Class name and file/module name                       | Nothing functionally changes — but name now conveys **intent** |

* Extensions require **modifying core logic**, which violates OCP.
* Risks include **missing updates**, **introducing bugs**, and **code duplication**.

This sets the stage perfectly for introducing **parameterization** via templates next.

### MyStringArray20: Copy-Paste vs. Templates

```cpp
class MyStringArray20 {
    using value_type = std::string;
    value_type data_[20];
    void check_bounds(size_t index) const;
public:
    value_type& operator[](size_t index);
    value_type const& operator[](size_t index) const;
};

void MyStringArray20::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
                  "If 'index' is signed, check index >= 0");
    if (index >= 20) throw std::out_of_range("index out of bounds");
}

auto MyStringArray20::operator[](size_t index) -> value_type& {
    check_bounds(index);
    return data_[index];
}

auto MyStringArray20::operator[](size_t index) const -> value_type const& {
    check_bounds(index);
    return data_[index];
}
```

#### Why Changing Just the Type Affects Code Generation

* Even though **only `value_type` changes**, this affects:

  * **Storage layout** of the array
  * **Function call ABI** (e.g., how strings vs. floats are passed/returned)
  * **Default construction and destruction**
  * **Copy and assignment semantics**
* Each type requires different **machine instructions**
  ➤ `float` is trivial (1 word), `std::string` is complex (heap, SSO, etc.)
* Compiler must generate a **fully independent version** for the new type

#### Default Construction Behavior Differs Significantly

* `MyFloatArray20`:

  * `float data_[20];` is **uninitialized** by default (if not zeroed explicitly)
  * Constructor does essentially **nothing**

* `MyStringArray20`:

  * `std::string data_[20];` requires **20 default constructors**
  * Compiler emits a loop to call `std::string()` **20 times**, or unrolls it
    ➤ This affects both **runtime behavior** and **generated code size**

#### Operator\[] Is a Gateway to More Than Access

* `arr[i] = x` invokes different mechanisms:

  * For `float`: usually just **a `mov` instruction**
  * For `std::string`:

    * Could invoke **copy assignment operator**
    * Might call **heap allocation routines**
    * Implementation-defined: might inline or delegate to **libstdc++ internals**

* Similarly, `std::string s = arr[i];` involves **copy construction**
* The point: `operator[]` is **just the start** — the **surrounding operations vary dramatically**

#### Templates Don’t Cause Bloat – The Code Is Already Different

* Templates avoid **manual duplication** without changing how code is generated
* Each type instantiation results in **distinct machine instructions** anyway
* `std::string` vs. `float` forces the compiler to:

  * Generate different **layout, constructors, destructors**
  * Emit different **function bodies and calling conventions**

* Templates simply let the **compiler do the repetition**, safely and clearly
  ➤ Not bloat — it’s **necessary specialization**

--------------------------------------------------------------------------------

## `MyArray20<T>` with External `operator[]` Definitions

**NOTE**: ChatGPT was still creating examples as C++20 modules as when this
chat took place I didn't yet know about the difficulties I ran in when I
actually tried to use C++ Modules with *Clang*, which claims to be version 15.x
and hence should support the feature but actually doesn't. When you try these
examples with *GCC* they may or may not work better. At the end I returned to
classic header files.

```cpp
export module myarray20;

export template<typename T>
class MyArray20 {
    using value_type = T;
    value_type data_[20];
    void check_bounds(size_t index) const;
public:
    value_type& operator[](size_t index);
    value_type const& operator[](size_t index) const;
};

template<typename T>
void MyArray20<T>::check_bounds(size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
                  "If 'index' is signed, check index >= 0");
    if (index >= 20) throw std::out_of_range("index out of bounds");
}

template<typename T>
auto MyArray20<T>::operator[](size_t index) -> value_type& {
    check_bounds(index);
    return data_[index];
}

template<typename T>
auto MyArray20<T>::operator[](size_t index) const -> value_type const& {
    check_bounds(index);
    return data_[index];
}
```

### `MyArray20<T>` with In-Class `operator[]` Definitions

```cpp
export module myarray20;

export template<typename T>
class MyArray20 {
    using value_type = T;
    value_type data_[20];
    void check_bounds(size_t index) const {
        static_assert(std::is_unsigned_v<decltype(index)>,
                      "If 'index' is signed, check index >= 0");
        if (index >= 20) throw std::out_of_range("index out of bounds");
    }

public:
    value_type& operator[](size_t index) {
        check_bounds(index);
        return data_[index];
    }

    value_type const& operator[](size_t index) const {
        check_bounds(index);
        return data_[index];
    }
};
```

### External Function Definitions: Code Size vs. Runtime

* Member functions defined **outside** the class body:

  * Treated as **ordinary functions** (unless explicitly `inline`)
  * Compiler may generate a **shared subroutine**

* Can **reduce code size** if the function is called often
* Might introduce a **small runtime cost** due to function calls
* Better for **binary size and reuse**, especially in larger projects
* More flexible in C++20 with **modules**, less boilerplate needed

### Why Templates Need All Code in the Header (Pre-C++20)

* Template code must be **visible at the point of instantiation**

  * i.e., when you write `MyArray20<float>`

* So: all template member functions had to live in the **header file**
* Compiler generates type-specific code **on demand**
* If the header is included in multiple `.cpp` files:

* **Linker deduplicates** the identical template instantiations

--------------------------------------------------------------------------------

## Generalized Size: `MyThrowingArray<T, N>`

```cpp
template<typename T, std::size_t N>
class MyThrowingArray {
public:
    using value_type = T;
    static constexpr auto size() { return N; }

private:
    value_type data_[size()];
    void check_bounds(std::size_t index) const {
        static_assert(std::is_unsigned_v<decltype(index)>,
                      "If 'index' is signed, check index >= 0");
        if (index >= size()) throw std::out_of_range("index out of bounds");
    }

public:
    value_type& operator[](std::size_t index) {
        check_bounds(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        check_bounds(index);
        return data_[index];
    }
};
```

### Why Use `size()` Instead of `N` Directly?

* `N` is a **template parameter**, but `size()` is a **named concept**

  * Improves **readability**: `size()` clearly describes intent
  * Makes expressions like `data_[size()]` more self-documenting

* Enables future changes to **how size is defined** (e.g., from a trait or policy)
* `size()` is `constexpr`, so there's **no runtime overhead**
* Using `size()` supports the **single level of abstraction** principle
  ➤ Abstracts *what* we're doing (accessing size) from *how* it's defined

### What Would `MyClampingArray` Do Differently?

* Behavior on out-of-bounds access is the main difference
* Instead of **throwing**, it would **clamp the index**:

  * If `index >= size()` → use `size() - 1`
  * If (signed) `index < 0` → use `0` (requires type check or conversion)

* This change must happen **before indexing `data_[]`**
* Key design challenge:

  * `check_bounds(index)` in `MyThrowingArray` is `const` and returns `void`
  * But `MyClampingArray` needs to **modify or replace the index**

* So: must either

  * Return a **safe, clamped index** from `check_bounds()`
  * Or refactor to **accept and return an index**

--------------------------------------------------------------------------------

## `check_bounds`: Throwing vs. Clamping Version

```cpp
// MyThrowingArray<T, N>
void check_bounds(std::size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
                  "If 'index' is signed, check index >= 0");
    if (index >= size()) throw std::out_of_range("index out of bounds");
}

// MyClampingArray<T, N>
std::size_t check_bounds(std::size_t index) const {
    static_assert(std::is_unsigned_v<decltype(index)>,
                  "If 'index' is signed, check index >= 0");
    return std::clamp(index, std::size_t(0), size() - 1);
}
```

### Should the Name `check_bounds` Be Changed?

**Pros of renaming** (e.g., `fix_index`, `safe_index`, or `adjust_index`)

* Makes it **clearer** the function **returns a potentially modified value**
* Prevents misleading assumptions based on the old behavior
* Aligns better with **single responsibility**: no silent "fixes" under a “check” label

**Cons of keeping the name**

* Still operates on the index’s **validity**
* Keeps consistent naming across different behaviors
* Might help when both versions are used polymorphically or generically

🟰 Final judgment: Rename if **clarity is more important** than uniformity;
keep it if you're managing behavior via **policy classes** later.

### Prefer Standard Library Over Custom Code When Possibly

* `std::clamp` (C++17) improves **clarity and correctness**:

  ```cpp
  return std::clamp(index, std::size_t(0), size() - 1);
  ```
* Easier to **read, trust, and maintain** than custom bounds logic
* If stuck on pre-C++17, fallback looks like this:

```cpp
#if __cplusplus < 201703L
    return index < 0 ? 0 : (index >= size() ? size() - 1 : index);
#else
    return std::clamp(index, std::size_t(0), size() - 1);
#endif
```

* While preprocessor use is **controversial** for clean code:
  ➤ In **transitional projects**, **pragmatism wins**
  ➤ Clear macro usage with version detection is often acceptable

--------------------------------------------------------------------------------

## Base Class Using Template Method Pattern

```cpp
template<typename T, std::size_t N>
class MyBaseArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        index = validate_index(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        index = validate_index(index);
        return data_[index];
    }

protected:
    virtual std::size_t validate_index(std::size_t index) const = 0;

private:
    value_type data_[N];
};
```

### Derived Classes Implementing Behavior

```cpp
template<typename T, std::size_t N>
class MyThrowingArray : public MyBaseArray<T, N> {
protected:
    std::size_t validate_index(std::size_t index) const override {
        if (index >= this->size()) throw std::out_of_range("index out of bounds");
        return index;
    }
};

template<typename T, std::size_t N>
class MyClampingArray : public MyBaseArray<T, N> {
protected:
    std::size_t validate_index(std::size_t index) const override {
        return std::clamp(index, std::size_t(0), this->size() - 1);
    }
};
```

#### Many Paths to Extension

* This GoF-style *Template Method Pattern* is **just one way**
* Alternatives include:

  * Policy classes via templates
  * Traits or strategy patterns
  * Function pointers or lambdas
* We’ll explore these in later sections
  ➤ *\[Insert link to “Extension Mechanisms in C++” chapter]*

---

#### Should `validate_index` Be Private?

* From an **information hiding** perspective, yes
* But: in C++, a `private` virtual function can **still be overridden**

  * The override must be in a derived class, not an unrelated caller
* Benefit:

  * Prevents **external access**
  * Keeps the override strictly internal to the implementation
* Surprise for many: `virtual + private` **is valid and useful**

#### Marking `operator[]` as `final` (NVI Idiom)

* According to the **Non-Virtual Interface (NVI)** idiom:

  * Make `operator[]` **non-virtual and `final`**
  * All variation comes through `validate_index()`
* This protects `operator[]` from unintended override
  ➤ Ensures the core behavior doesn’t drift
* *\[Insert link to “C++ Idioms” chapter – TBD]*

#### Choosing Access Level for Base Class

| Access      | Pros                                    | Cons                                  |
| ----------- | --------------------------------------- | ------------------------------------- |
| `public`    | Allows polymorphic use of base pointers | Leaks implementation interface easily |
| `protected` | Enables reuse in derived classes only   | May be too permissive if not careful  |
| `private`   | Total encapsulation, useful for CRTP    | No polymorphism — tightest control    |

* No one-size-fits-all; depends on the **long-term design goals**

#### `using` to Expose Hidden Members

* If base class is `protected` or `private`, derived class may need:

  ```cpp
  using MyBaseArray<T, N>::operator[];
  ```

* Promotes selected **interface forwarding**
* Necessary if:

  * You want to **change access level**
  * You want to **make inherited methods visible** again

* Promotes **explicit interface management**

#### Should Base Class Provide a Default Implementation?

* Idea: make `validate_index` return index as-is

  ```cpp
  return index;
  ```

* Rename class to reflect behavior:

* `MyFastArray` or `MyUnsafeArray`

 . * Pros:
   * **No need** for derived class unless behavior differs
    * Supports optional safety by **composition or policy**

* Cons:

  * Silently allows unsafe access unless carefully documented
  * Encourages misuse if developers **don’t realize the risk**

#### Prefer Final Derived Classes for Instantiation

* Instead of making base class instantiable:

  * Create a `MyFastArray` as another **derived class**
  * Mark all **derived classes as `final`**

* Pros:

  * Enforces **leaf node** instantiation
  * Prevents unintended further subclassing

* Reflects principle:
  ➤ “Every concrete class should be a leaf class”

* Encourages clean, stable **extension without hierarchy drift**

--------------------------------------------------------------------------------

**NOTE:** The reason why ChatGPT here introduced the `Catch2` test framework
is why I suggested it in my prompt. As testing is not in the focus of the
practical exercise created from this chat I stayed with `assert`-based testing.

## Reusing Tests with Type Aliases (Catch2 Example)

```cpp
// Type aliases let us reuse old test code unchanged
using MyFloatArray20 = MyThrowingArray<float, 20>;
using MyFloatArray100 = MyThrowingArray<float, 100>;
using MyStringArray20 = MyThrowingArray<std::string, 20>;

#include <catch2/catch_test_macros.hpp>

TEST_CASE("MyFloatArray20 stores and retrieves values") {
    MyFloatArray20 arr;
    arr[0] = 3.14f;
    REQUIRE(arr[0] == Approx(3.14f));
}

TEST_CASE("MyStringArray20 stores and retrieves strings") {
    MyStringArray20 arr;
    arr[1] = "hello";
    REQUIRE(arr[1] == "hello");
}

TEST_CASE("MyFloatArray20 throws on out-of-bounds access") {
    MyFloatArray20 arr;
    REQUIRE_THROWS_AS(arr[25] = 1.0f, std::out_of_range);
}
```

*These tests originally worked with hand-written fixed-type classes — with type aliases,
they now apply to the new templated and refactored design without changes.*

### Why Automatic Testing Matters

* Tests serve as **safety nets** during refactoring
* Let you **detect regressions immediately**
* Greatly reduce the need for **manual debugging**
* Help document **intended behavior** clearly and unambiguously
* Testing libraries like **Catch2** make writing tests fast and expressive
* With type aliases, even test code can remain **DRY and maintainable**

### Test-Driven Development (TDD): When to Write Tests?

* In **TDD**, tests are written **first**, before implementation
  ➤ Forces clarity of intent and expected behavior

* In practice:
  * **Legacy code** often has no tests
  * When refactoring, write tests **before each improvement step**

* Clean code and TDD go hand in hand:
  * Tests provide confidence to **change code safely**
  * Clean code makes tests **easier to write and reason about**

--------------------------------------------------------------------------------

## CRTP Base Class with Compile-Time `check_bounds`

```cpp
template<typename T, std::size_t N, typename Derived>
class MyCRTPArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        static_cast<const Derived*>(this)->check_bounds(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        static_cast<const Derived*>(this)->check_bounds(index);
        return data_[index];
    }

protected:
    // No virtuals — called via static dispatch
    inline void check_bounds(std::size_t) const {} // default no-op

private:
    value_type data_[N];
};
```

### Derived Variants Using CRTP

```cpp
template<typename T, std::size_t N>
class MyThrowingArray : public MyCRTPArray<T, N, MyThrowingArray<T, N>> {
public:
    inline void check_bounds(std::size_t index) const {
        if (index >= this->size()) throw std::out_of_range("index out of bounds");
    }
};

template<typename T, std::size_t N>
class MyClampingArray : public MyCRTPArray<T, N, MyClampingArray<T, N>> {
public:
    inline void check_bounds(std::size_t& index) const {
        index = std::clamp(index, std::size_t(0), this->size() - 1);
    }
};

template<typename T, std::size_t N>
class MyFastArray : public MyCRTPArray<T, N, MyFastArray<T, N>> {
    // Inherits default empty check_bounds — no checks, no overhead
};
```

### Why CRTP Enables Truly Zero-Overhead Behavior

* **No virtual dispatch** — calls are resolved at compile time
* If `check_bounds` is empty and `inline`, it's **completely optimized away**
  ➤ No machine code, no function call, no overhead
* Result:

  * As safe (or unsafe) as desired
  * As fast as **hand-written C-style arrays** when using `MyFastArray`
* Clear separation of **behavioral variations**
  ➤ Fully in line with the **Open/Closed Principle**
* Bonus: template instantiation makes it **type-safe and self-contained**
  ➤ Compiler errors are often easier to trace than runtime ones

--------------------------------------------------------------------------------

## The Real Cost of Virtual Function Calls

* **Virtual dispatch** adds **indirection**, but not much else — or so it seems...
* On early CPUs (e.g., **Motorola 6809**, early 1980s):

  * VTABLE address and slot offset in registers
  * One specialized instruction: indirect subroutine call
  * Overhead \~30% vs. plain `JSR` (Jump to SubRoutine)
    ➤ Virtual calls were **relatively cheap**

### Why Virtual Calls Hurt Performance on Modern CPUs

* Modern processors have:

  * Deep **instruction pipelines**
  * Multiple **cache levels**
  * Aggressive **branch prediction** and **speculative execution**

* **Virtual call = code unpredictability**:
  * Breaks **code linearity**: can't preload or prefetch efficiently
  * Causes **pipeline stalls**, **cache misses**, **branch mispredictions**

* Result:
  ➤ Virtual calls can cost **several times more** than simple jumps
  ➤ Worst case: CPU ends up **waiting**, not computing

**Conclusion:**
Virtual functions are **not evil** — they're essential in many designs.
But if you can avoid them **without losing clarity**, do so.
That’s what CRTP and policy-based design aim to achieve.

------------------------------------------------------------------

## Interface: `MyIBoundsChecker`

```cpp
template<typename T, std::size_t N>
class MyIBoundsChecker {
public:
    virtual void operator()(std::size_t& index) const = 0;
    virtual ~MyIBoundsChecker() = default;
};
```

### Implementation: `MyThrowingBoundsChecker`

```cpp
template<typename T, std::size_t N>
class MyThrowingBoundsChecker : public MyIBoundsChecker<T, N> {
public:
    void operator()(std::size_t& index) const override {
        if (index >= N) {
            throw std::out_of_range("Index out of bounds");
        }
    }
};
```

### Implementation: `MyClampingBoundsChecker`

```cpp
#include <algorithm> // for std::clamp

template<typename T, std::size_t N>
class MyClampingBoundsChecker : public MyIBoundsChecker<T, N> {
public:
    void operator()(std::size_t& index) const override {
        index = std::clamp(index, std::size_t(0), N - 1);
    }
};
```

### Implementation: `MyNoOpBoundsChecker`

```cpp
template<typename T, std::size_t N>
class MyNoOpBoundsChecker : public MyIBoundsChecker<T, N> {
public:
    void operator()(std::size_t&) const override {
        // No operation performed; index remains unchanged
    }
};
```

**Explanation:**

* **Design Choice:** By defining a common interface `MyIBoundsChecker` with a virtual `operator()`, we allow for different bounds-checking strategies to be implemented and interchanged seamlessly.

* **Implementations:**

  * `MyThrowingBoundsChecker` enforces strict bounds checking by throwing an exception when an index is out of range.
  * `MyClampingBoundsChecker` adjusts out-of-range indices to the nearest valid value using `std::clamp`.
  * `MyNoOpBoundsChecker` performs no bounds checking, allowing for maximum performance when safety checks are unnecessary.

* **Flexibility:** This design adheres to the Open/Closed Principle, enabling the extension of bounds-checking behaviors without modifying existing code.

* **Naming Convention:** Utilizing `operator()` in the interface avoids the redundancy of method names like `check_bounds`, promoting cleaner and more intuitive code.

For a satirical take on the overuse of noun-based class names in object-oriented programming, you might enjoy reading ["Execution in the Kingdom of Nouns"](https://steve-yegge.blogspot.com/2006/03/execution-in-kingdom-of-nouns.html) by Steve Yegge. 😊

--------------------------------------------------------------------------------

## `MyBaseArray` Using Pointer to Bounds Checker Interface

```cpp
template<typename T, std::size_t N>
class MyBaseArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        (*checker_)(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        (*checker_)(index);
        return data_[index];
    }

protected:
    MyBaseArray(MyIBoundsChecker<T, N> const* checker)
        : checker_{checker} {}

    ~MyBaseArray() { delete checker_; }

private:
    value_type data_[N];
    MyIBoundsChecker<T, N> const* checker_; // pointer is const: never reassigned
};

// Derived classes inject behavior via constructor
template<typename T, std::size_t N>
class MyThrowingArray : public MyBaseArray<T, N> {
public:
    MyThrowingArray() : MyBaseArray<T, N>{new MyThrowingBoundsChecker<T, N>{}} {}
};

template<typename T, std::size_t N>
class MyClampingArray : public MyBaseArray<T, N> {
public:
    MyClampingArray() : MyBaseArray<T, N>{new MyClampingBoundsChecker<T, N>{}} {}
};

template<typename T, std::size_t N>
class MyFastArray : public MyBaseArray<T, N> {
public:
    MyFastArray() : MyBaseArray<T, N>{new MyNoOpBoundsChecker<T, N>{}} {}
};
```

📝 *Note: curly brace initializer list `{}` used (C++11+). In pre-C++11, round parentheses `()` were required.*

### Why the Interface Destructor Must Be `virtual`

* `checker_` is a pointer to **base class** `MyIBoundsChecker<T, N>`
* When using `delete` on base pointers, the destructor must be `virtual` to:

  * Ensure **derived class destructors are called**
  * Prevent **memory/resource leaks** from incomplete destruction
* Clean code principle:
  ➤ If your class has **any virtual methods**, always give it a **virtual destructor**

### Understanding `const` with Pointers (Clean Code Angle)

* In `MyIBoundsChecker<T, N> const* checker_;`:

  * The **pointer itself is not const** (can change)
  * But what it points to is **read-only** (can’t modify the checker object)

* To make the pointer itself immutable (what we want here):

  ```cpp
  MyIBoundsChecker<T, N>* const checker_;
  ```

* Best practice: use both:

  ```cpp
  MyIBoundsChecker<T, N> const* const checker_;
  ```

  ➤ Pointer **can’t change**, and pointed-to object is **read-only**

* Regarding syntax style:

  * `T const*` is now favored over `const T*`
    ➤ Follows the rule: "`const` modifies what’s on its **left**"
    ➤ Cleaner and more uniform for multiple declarations

--------------------------------------------------------------------------------

## `MyBaseArray` Using `std::unique_ptr` and `std::make_unique`

```cpp
#include <memory> // for std::unique_ptr and std::make_unique

template<typename T, std::size_t N>
class MyBaseArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        (*checker_)(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        (*checker_)(index);
        return data_[index];
    }

protected:
    MyBaseArray(std::unique_ptr<MyIBoundsChecker<T, N>> checker)
        : checker_{std::move(checker)} {}

private:
    value_type data_[N];
    std::unique_ptr<MyIBoundsChecker<T, N> const> checker_;
};

// Derived classes: simpler and safer construction
template<typename T, std::size_t N>
class MyThrowingArray : public MyBaseArray<T, N> {
public:
    MyThrowingArray()
        : MyBaseArray<T, N>{std::make_unique<MyThrowingBoundsChecker<T, N>>()} {}
};

template<typename T, std::size_t N>
class MyClampingArray : public MyBaseArray<T, N> {
public:
    MyClampingArray()
        : MyBaseArray<T, N>{std::make_unique<MyClampingBoundsChecker<T, N>>()} {}
};

template<typename T, std::size_t N>
class MyFastArray : public MyBaseArray<T, N> {
public:
    MyFastArray()
        : MyBaseArray<T, N>{std::make_unique<MyNoOpBoundsChecker<T, N>>()} {}
};
```

### Still Need a `virtual` Destructor? Yes!

* `std::unique_ptr` **automatically deletes** the object it holds
* But the deletion still calls the **destructor via a base class pointer**
* Without a **`virtual ~MyIBoundsChecker()`**, only the base destructor is called
  ➤ Results in **partial destruction** (leaks, bugs)
* Summary: `unique_ptr` manages deletion, but **virtual destructors enable it to be correct**

### Prefer `std::make_unique` but Know Its History

* C++11:

  ```cpp
  std::unique_ptr<MyThrowingBoundsChecker<T, N>>{new MyThrowingBoundsChecker<T, N>{}};
  ```

  * OK but **verbose**, error-prone

* C++14:

  ```cpp
  std::make_unique<MyThrowingBoundsChecker<T, N>>()
  ```

  * Cleaner, safer, exception-safe
  * Only **round parentheses allowed** (it’s a function call)

* Prefer:

  * `T{}` with `new` (empty braces ensure value initialization)
  * `T()` with `make_unique` (must use parentheses)

### Implementing Your Own `make_unique` with Perfect Forwarding

```cpp
template<typename T, typename... Args>
std::unique_ptr<T> make_unique_fwd(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}
```

* Allows **perfect forwarding** of constructor arguments
* Same usage:

  ```cpp
  auto p = make_unique_fwd<MyType>(1, "text", someObject);
  ```

* Internally ensures:

  * `rvalues` stay rvalues
  * `lvalues` stay lvalues
    ➤ Preserves **move semantics**, avoids unnecessary copies

### Why `Args&&...` Enables Perfect Forwardin

* `Args&&...` is not a typical rvalue reference — it's a **forwarding reference**
* Acts like an lvalue **or** rvalue depending on the caller
* Then, `std::forward<Args>(args)...` ensures:

  * If the original argument was an rvalue → it's **moved**
  * If it was an lvalue → it's **passed as reference**

* Magic is in how **template type deduction + `&&`** combine
* In our case:

  * No constructor args to forward, but useful in real-world generalization

--------------------------------------------------------------------------------

## Comparison of Array Design Variants

| **Variant**                 | **Extensibility** | **Runtime Cost**      | **Code Clarity**       | **Memory Safety**        | **Refactoring Friendly**   |
| --------------------------- | ----------------- | --------------------- | ---------------------- | ------------------------ | -------------------------- |
| **Manual Copy-Paste**       | ❌ Very Low        | ✅ Optimal             | ❌ Redundant/Noisy      | ❌ High risk of bugs      | ❌ Fragile                  |
| **Virtual Method**          | ✅ OK              | ⚠️ Indirect call cost | ✅ Clear inheritance    | ⚠️ `new`/`delete` errors | ✅ Behavior isolated        |
| **`unique_ptr` + virtual**  | ✅ High            | ⚠️ Indirect call cost | ✅ Cleaner memory mgmt  | ✅ Safe ownership         | ✅ Very safe, modern        |
| **CRTP (static polym.)**    | ✅ Very High       | ✅ Zero overhead       | ⚠️ More complex syntax | ✅ Fully static           | ✅ Excellent if well-scoped |
| **BoundsChecker Interface** | ✅ Very High       | ⚠️ Virtual call       | ✅ Clear separation     | ✅ With `unique_ptr`      | ✅ Behavior as object       |

**Legend**

* ✅ = Strong advantage
* ⚠️ = Acceptable with caveats
* ❌ = Significant drawback

**Takeaway:**
No single solution is “best” — it depends on whether your priority is:

* Performance
* Safety
* Flexibility
* Simplicity

--------------------------------------------------------------------------------

## Using `std::shared_ptr` Without a Virtual Destructor

```cpp
template<typename T, std::size_t N>
class MyBaseArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        (*checker_)(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        (*checker_)(index);
        return data_[index];
    }

protected:
    MyBaseArray(std::shared_ptr<MyIBoundsChecker<T, N> const> checker)
        : checker_{std::move(checker)} {}

private:
    value_type data_[N];
    std::shared_ptr<MyIBoundsChecker<T, N> const> checker_;
};

// Derived classes (unchanged logic, different ownership)
template<typename T, std::size_t N>
class MyThrowingArray : public MyBaseArray<T, N> {
public:
    MyThrowingArray()
        : MyBaseArray<T, N>{std::make_shared<MyThrowingBoundsChecker<T, N>>()} {}
};

// NOTE: With std::shared_ptr, the correct destructor is invoked automatically.
//       So technically, a virtual destructor in MyIBoundsChecker is not required.
//       BUT SHOULD IT BE OMITTED?

```

### Virtual Destructor: Omit or Keep?

* ✅ **Leaving it in (empty `virtual ~...{}`)**:

  * Provides a **safety net** if someone uses raw/delete again later
  * But incurs a **runtime jump**: `JSR`/`RTS` even if the body is empty

* ❌ **Removing it**:

  * Requires **guarantee** that all destruction is via `std::shared_ptr`
  * Interface cannot enforce this on its own → **design fragility**
  * Code reviewers must verify **no direct deletion** happens

* 🔁 Clean code rule: if you **can't guarantee** destruction discipline,
  ➤ **Prefer virtual destructor for safety**

### Factory-Based Instantiation (No Virtual Destructor Needed)

```cpp
template<typename T, std::size_t N>
class MyIBoundsChecker {
public:
    virtual void operator()(std::size_t&) const = 0;

    template<typename Concrete>
    static std::shared_ptr<MyIBoundsChecker<T, N> const> instantiate() {
        static_assert(std::is_base_of<MyIBoundsChecker, Concrete>::value,
                      "Must derive from MyIBoundsChecker");
        return std::shared_ptr<MyIBoundsChecker<T, N> const>(
            new Concrete{} // internally uses correct destructor
        );
    }

protected:
    MyIBoundsChecker() = default;
    // No need for virtual destructor anymore!
};
```

### Summary: Factory + `shared_ptr` = Safety without Virtual Call

* `instantiate<Concrete>()` guarantees:

  * **Controlled allocation** with `shared_ptr`
  * **Correct type destruction** via internal pointer metadata
* `virtual ~` no longer necessary — avoids **JSR + RTS** runtime penalty
* Clean, safe, and ensures interface isn’t misused outside controlled factory
* Trade-off: now **must use `instantiate<>()`**, else ownership unsafe
* Tip: to **analyze actual machine code**, use:

🔍 **[Matt Godbolt’s Compiler Explorer](https://godbolt.org/)** – compare effect of:

* Virtual vs. non-virtual destructors
* `new` vs. `make_shared`
* CRTP vs. vtables

--------------------------------------------------------------------------------

## Declaring Bounds Checker Classes Inside `MyArray`

```cpp
template<typename T, std::size_t N>
class MyArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        (*checker_)(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        (*checker_)(index);
        return data_[index];
    }

    // Bounds checking interface and implementations (declarations only)
    class IBoundsChecker;                 // Abstract interface
    class ThrowingBoundsChecker;         // Throws on out-of-bounds
    class ClampingBoundsChecker;         // Clamps to valid range
    class NoOpBoundsChecker;             // Does nothing

protected:
    MyArray(std::unique_ptr<IBoundsChecker const> checker)
        : checker_{std::move(checker)} {}

private:
    value_type data_[N];
    std::unique_ptr<IBoundsChecker const> checker_;
};
```

### Why Nesting the Bounds Checkers Makes Sense

* These classes are **logically tied** to `MyArray` — used nowhere else
* Avoids **namespace pollution** from unrelated global classes
* Nesting makes the **relationship clear and encapsulated**
* The actual **definitions can follow later** for clarity
  ➤ Keeps the class declaration concise
* Alternatively: define them fully inline

  * ✔ Fine for **very small functors or traits**
  * ❌ Hurts **readability** when logic gets non-trivial
* Clean code tip: prefer **short, inline logic** only when it improves clarity

--------------------------------------------------------------------------------

## Full Definitions of Nested Bounds Checker Classes

```cpp
template<typename T, std::size_t N>
class MyArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        (*checker_)(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        (*checker_)(index);
        return data_[index];
    }

    // Interface
    class IBoundsChecker {
    public:
        virtual void operator()(std::size_t&) const = 0;
        virtual ~IBoundsChecker() = default;
    };

    // Throws std::out_of_range if index >= size()
    class ThrowingBoundsChecker : public IBoundsChecker {
    public:
        void operator()(std::size_t& index) const override {
            if (index >= size()) {
                throw std::out_of_range("index out of bounds");
            }
        }
    };

    // Clamps index to [0, size() - 1]
    class ClampingBoundsChecker : public IBoundsChecker {
    public:
        void operator()(std::size_t& index) const override {
            index = std::clamp(index, std::size_t(0), size() - 1);
        }
    };

    // Performs no bounds check
    class NoOpBoundsChecker : public IBoundsChecker {
    public:
        void operator()(std::size_t&) const override {
            // no-op
        }
    };

protected:
    MyArray(std::unique_ptr<IBoundsChecker const> checker)
        : checker_{std::move(checker)} {}

private:
    value_type data_[N];
    std::unique_ptr<IBoundsChecker const> checker_;
};
```

### Why Nested Class Definitions Work Well Here

* These bounds checkers are **implementation details** of `MyArray`
  ➤ Keeping them **nested improves encapsulation**
* Code becomes **self-contained**, easier to reason about
* Logical grouping helps readers **navigate the API structure**
* Definitions inside the class are fine here because:

  * Each checker has a **single, compact responsibility**
  * Helps avoid back-and-forth between separate header/source files
* Reminder: avoid in-class definitions if logic becomes **long or complex**
  ➤ In that case, split into a `.cpp` or `inline` module part instead

--------------------------------------------------------------------------------

## Static Instances of Stateless Bounds Checkers (No Heap, No Interface)

```cpp
template<typename T, std::size_t N>
class MyArray {
public:
    using value_type = T;
    static constexpr std::size_t size() { return N; }

    value_type& operator[](std::size_t index) {
        checker_(index);
        return data_[index];
    }

    value_type const& operator[](std::size_t index) const {
        checker_(index);
        return data_[index];
    }

    // Concrete stateless functor implementations
    class ThrowingBoundsChecker {
    public:
        void operator()(std::size_t& index) const {
            if (index >= size()) {
                throw std::out_of_range("index out of bounds");
            }
        }
    };

    class ClampingBoundsChecker {
    public:
        void operator()(std::size_t& index) const {
            index = std::clamp(index, std::size_t(0), size() - 1);
        }
    };

    class NoOpBoundsChecker {
    public:
        void operator()(std::size_t&) const {
            // no-op
        }
    };

protected:
    // Use reference to static instance instead of pointer
    MyArray(auto const& checker) : checker_{checker} {}

    static inline ThrowingBoundsChecker throwing_checker{};
    static inline ClampingBoundsChecker clamping_checker{};
    static inline NoOpBoundsChecker no_op_checker{};

private:
    value_type data_[N];
    const decltype(throwing_checker)& checker_;
};
```

Derived class example (optional):

```cpp
template<typename T, std::size_t N>
class MyThrowingArray : public MyArray<T, N> {
public:
    MyThrowingArray() : MyArray<T, N>{MyArray<T, N>::throwing_checker} {}
};
```

### Static, Stateless, and Stronger: The Cleanest Yet

* These bounds checkers have **no state**, so one instance suffices
* Declaring them as `static inline` inside `MyArray` avoids:

  * Redundant memory allocation
  * Polymorphism
  * Manual `delete` or smart pointer management

* Since we no longer use `new`, there's **no need for virtual destructors**
* Instead of a base interface, we now use:

  * A **reference** to a static object
  * Cleaner, faster, and **zero-overhead**

**⚠ Practical Tip:**

* When using **nested classes and static instances**, compilation order matters
* Suggestion:

  * **Declare inline member functions inside the class** only as prototypes
  * Define them **outside in correct dependency order**
  * Let compiler errors guide you if ordering isn’t obvious 😄

--------------------------------------------------------------------------------

## Inverted Template Method Pattern (Part 1: Includes and Using)include <algorithm>

using std::clamp;

#include <cstddef>
using std::size_t;

#include <type_traits>
using std::is_unsigned_v;

#include <stdexcept>
using std::is_unsigned_v;

#include <string>
using namespace std::string_literals;
using std::to_string;
```

### Explanation of Part 1

* Generally prefer **qualified names** like `std::size_t`, `std::string`
  ➤ Reminds the reader it's from the standard library
* However, unqualified names are acceptable and often clearer for:

  * **Types that feel language-native** (e.g., `size_t`, `string`)
  * **Literal suffixes** like `"text"s` → must `using namespace std::string_literals;`
* This setup strikes a **pragmatic balance** between clarity and verbosity
* Especially in teaching, this shows how to lift useful features like `s` into scope **explicitly**

### Inverted Template Method Pattern (Part 2: MyArray Template)

```cpp
template<typename T, size_t N, typename B>
class MyArray : private B {
public:
	using value_type = T;
	using size_type = size_t;
	static_assert(std::is_unsigned_v<size_type>,
				  "for signed type bound checkers "
				  "must test for `index >= 0` too");
	static constexpr auto size() { return N; }
	using checkAndSetBounds = B;
private:
	using checkAndSetBounds::operator();
	T data_[size()];
public:
	value_type& operator[](size_type const index) {
		return data_[checkAndSetBounds{}(index)];
	}
	value_type const& operator[](size_type const index) const {
		return data_[checkAndSetBounds{}(index)];
	}
};
```

### Explanation of Part 2

* This is a **true inverted template method pattern**:

  * `MyArray` is the **closed part** of the OCP (not meant to change)
  * The bounds checker `B` is the **open part**, injected via template
* Notable features:

  * `checkAndSetBounds` gives `B` a **semantic alias** inside the class
  * `using checkAndSetBounds::operator();` pulls in the function from `B`
    ➤ Needed to ensure **unqualified lookup** works properly
* ✅ Clear separation of *structure* (MyArray) and *policy* (bounds logic)
* Allows runtime performance of **direct inlined calls** with **compile-time substitution**
* Clean code bonus: logic is **readable and consistent** even with templates

### Inverted Template Method Pattern (Part 3: Bound Checkers)

```cpp
template<size_t N>
struct MyArray_Unchecked {
	auto operator()(auto const index) { return index; }
};

template<size_t N>
struct MyArray_Clamping {
	auto operator()(auto const index) { return clamp(index, 0, N-1); }
};

template<size_t N>
struct MyArray_Throwing {
	auto operator()(size_t const index) const -> size_t;
};

template<size_t N>
auto MyArray_Throwing<N>::operator()(size_t const index) const
		-> size_t { 
	if (index >= N) {
		auto const message = "invalid index in "s + __FILE__ + ":";
		throw std::out_of_range{message + to_string(__LINE__)};
	}
	return index;
}
```

### Explanation of Bound Checkers (1/4)

* Not all three follow the same structure — intentionally so:

  * `MyArray_Unchecked` and `MyArray_Clamping`:

    * Defined **inline** with `auto` return type deduction
    
  * `MyArray_Throwing`:

    * Defined **out-of-line** to emphasize structure
    * Uses **suffix return type** syntax for clarity and consistency

* This illustrates a design guideline:
  ➤ Short logic can live inline, **complex logic belongs outside**

### Explanation of Bound Checkers (2/4)

* `MyArray_Throwing` constructs a detailed error message:

  * Uses **string literal suffix** `"s"` to enable `"text"s` → `std::string`
  * Concatenates file name `__FILE__` and line number `__LINE__` into message
* This creates an error message like:

  ```
  "invalid index in myarray.cpp:123"
  ```

* Clean, local diagnostics — **great for debugging and test coverage**
* Encourages **meaningful exceptions** rather than generic messages

### Explanation of Bound Checkers (3/4): Macro Variant

```cpp
#define MY_INDEX_ERROR_MSG \
	("invalid index in "s + __FILE__ + ":" + to_string(__LINE__))
```

* A macro is needed if you want to capture **call-site line numbers**
* Why? If wrapped in a helper function, `__LINE__` resolves to the function’s line — not the caller’s
* So while macros break some "clean code" rules, **this is a legit exception**
  ➤ Used responsibly, macros still serve valuable use cases

### Explanation of Bound Checkers (4/4): C++20 Version with Defaults

```cpp
std::string make_index_error(
	std::string_view msg,
	std::string_view file = __builtin_FILE(),
	int line = __builtin_LINE()
) {
	return std::string(msg) + " at " + std::string(file) + ":" + std::to_string(line);
}
```

* C++20 introduces **default parameters** with `__builtin_FILE()` and `__builtin_LINE()`
* Now you can write:

  ```cpp
  throw std::out_of_range{make_index_error("index out of range")};
  ```

* Cleaner than macros, yet retains **correct source location**
* A great example of modern C++ making **safe and clean code easier**

--------------------------------------------------------------------------------

## Why This Clamping Checker Won’t Work as-is

```cpp
struct MyArray_Clamping {
	size_t const min_{};
	size_t const max_{};
public:
	MyArray_Clamping(size_t const min, size_t const max)
		: min_{min}, max_{max}
	{/*empty*/}
	auto operator()(auto const index) { return clamp(index, min_, max_); }
};
```

### Explanation: Constructor Needed, But No Way to Pass It

* `MyArray_Clamping` now has **constructor parameters** — not default-constructible
* In the inverted template method pattern:

  * The **base class is the bounds checker**, i.e., `MyArray_Clamping`
  * The **derived class (`MyArray`) owns the structure**, but is supposed to be “closed”

* Problem:

  * Without modifying `MyArray`, there’s **no way to pass constructor arguments to `B`**
  * This **violates OCP**: to extend behavior, we’d need to modify the "closed" part
    ➤ And that breaks the very goal of this design!

### Solution: Perfect Forwarding Constructor for Base Class

```cpp
template<typename T, size_t N, typename B>
class MyArray : private B {
public:
	using value_type = T;
	using size_type = size_t;
	static constexpr auto size() { return N; }
private:
	T data_[size()];
public:
	template<typename... Ts>
	MyArray(Ts&&... args)
		: B{std::forward<Ts>(args)...}
	{/*empty*/}

	value_type& operator[](size_type const index) {
		return data_[B::operator()(index)];
	}
	value_type const& operator[](size_type const index) const {
		return data_[B::operator()(index)];
	}
};
```

### Explanation: Variadic Constructor Saves the Pattern

* With `template<typename... Ts>`, the constructor can:

  * Accept **any number of arguments**
  * Forward them **perfectly** to the base class constructor

* The use of `std::forward<Ts>(args)...`:

  * Ensures **move semantics** are preserved for rvalues
  * Maintains references for lvalues

* Clean code outcome:

  * **Zero runtime overhead**
  * Full **constructor flexibility**
  * No violation of **OCP**

* Design stays elegant and **fully generic**

### Alternative: Manual Constructor Forwarding (0–3 args)

```cpp
template<typename T, size_t N, typename B>
class MyArray : private B {
public:
	MyArray() : B() {}
	template<typename T1>
	MyArray(T1&& t1) : B(std::forward<T1>(t1)) {}
	template<typename T1, typename T2>
	MyArray(T1&& t1, T2&& t2) : B(std::forward<T1>(t1), std::forward<T2>(t2)) {}
	template<typename T1, typename T2, typename T3>
	MyArray(T1&& t1, T2&& t2, T3&& t3)
		: B(std::forward<T1>(t1), std::forward<T2>(t2), std::forward<T3>(t3)) {}
};
```

### Explanation: Manual Overloads Work Too

* In **pre-C++11** or highly constrained environments, variadic templates may not be available
* You can still **manually forward** a fixed number of constructor overloads
  ➤ Tedious, but effective
* From a **pragmatic** standpoint:

  * Most use cases involve **few constructor arguments**
  * If you need more, just pass in a **single config struct**

    ```cpp
    struct BoundsConfig { size_t min, max; };
    MyArray<T, N, MyArray_Clamping> arr{BoundsConfig{1, 99}};
    ```

--------------------------------------------------------------------------------

## Summary: Comparing Clean Design Variants

| **Design Style**                 | **Open Part**                                   | **Closed Part**           | **Extensibility**                               | **Performance Notes**                           |
| -------------------------------- | ----------------------------------------------- | ------------------------- | ----------------------------------------------- | ----------------------------------------------- |
| Virtual Function in Base Class   | `virtual check_bounds()`                        | Derived classes           | Classic OOP extensibility (GoF Template Method) | Requires VTABLE → indirect call + JSR/RTS       |
| CRTP (Curiously Recurring...)    | Derived classes                                 | Base class template       | Static dispatch, highly optimized               | Fully inlined; no runtime dispatch              |
| Strategy via Interface & Pointer | Bounds checker via `shared_ptr` or `unique_ptr` | Array wrapper             | Runtime pluggable, flexible                     | Indirection + memory mgmt overhead              |
| Static Strategy (Nested Classes) | Nested `check_bounds`                           | `MyArray` structure       | Compact, readable for limited variants          | Fully inlined, great if checker is stateless    |
| Inverted Template Method Pattern | Base class template                             | Derived class (`MyArray`) | Elegant static structure reuse                  | Requires constructor forwarding for flexibility |

### Clean Code Checklist: Flexible Design in C++

* ✅ **Avoid repetition** with type and size generalization via templates
* ✅ **Prefer composition** of behaviors (e.g., bounds policy) over inheritance chains
* ✅ **Use standard tools** when available (`clamp`, `static_assert`, etc.)
* ✅ **Keep open/closed balance** with flexibility injected via templates or policy types
* ✅ **Favor inlined logic** when performance is critical and behavior is simple
* ✅ **Use `const`, `constexpr`, and `static`** wherever possible to clarify intent
* ✅ **Introduce complexity only when needed**, not preemptively (YAGNI!)
* ✅ **Choose the right pattern**: virtual, CRTP, strategy, or inverted depending on needs
* ✅ **Respect the STL idioms** and integrate with them when extending low-level types
* ✅ **Automate tests** early — helps during refactoring, teaches TDD mindset

--------------------------------------------------------------------------------

## Coming Full Circle: Alias Magic with `using`

```cpp
template<typename T, size_t N>
using MyUnchecked      = MyArray<T, N, MyArray_Unchecked<N>>;

template<typename T, size_t N>
using MyClampingArray  = MyArray<T, N, MyArray_Clamping<N>>;

template<typename T, size_t N>
using MyThrowingArray  = MyArray<T, N, MyArray_Throwing<N>>;

// Nesting works, too:
using MyFloatArray20 = MyThrowingArray<float, 20>;
```

✅ **Reuses old test code unchanged**
✅ **Clean type interface** for the “closed” part
✅ **Configuration** of behavior stays “open” via template aliases

### Why `using` Is the Cleanest Way

* `using` aliases allow **descriptive renaming** of complex template instantiations
* Helps **separate concerns**:

  * *How it works* (configured via template params)
  * *What it’s for* (named for clarity via alias)
* Aliases allow **building readable type hierarchies** from building blocks
* Makes the code **DRY**, expressive, and **testable**
* Keeps unit tests **stable across refactors** as long as the alias stays valid

✅ If your `MyFloatArray20` tests used the original hardcoded class...
➡ Just update the type alias to point to the flexible version — tests still pass!
