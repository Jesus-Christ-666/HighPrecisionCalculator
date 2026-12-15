# HighPrecisionCalculator

A C++ decimal-arithmetic project that defines a custom numeric type, `h`, and stores its value as a decimal string rather than relying on built-in floating-point storage for its core arithmetic.

本项目通过字符串保存十进制数，并自行实现逐位运算，主要用于学习 C++ 运算符重载、字符串处理和基础数值算法。

## Features

- Custom decimal type: `h`
- String-based decimal representation
- Arithmetic operators: `+`, `-`, `*`, `/`, `%`
- Comparison operators: `==`, `!=`, `<`, `<=`, `>`, `>=`
- Compound assignment: `+=`, `-=`, `*=`, `/=`
- Unary minus and prefix/postfix increment and decrement
- Helper functions: `abs`, `sqrt`, `fac`, `pow`
- Conversion helpers: `to_h`, `htod()`, `htoi()`
- Random number helpers: `randstring`, `randh`, `randint`, `randdouble`

## Source files

| File | Description |
|---|---|
| `hclasshead.hpp` | Public declaration of `h` and its operators/functions |
| `hclass.cpp` | Implementations of the numeric type and helper functions |

## Build environment

The current header includes `windows.h`, and the console input helpers in the implementation use `system("cls")`. The project is therefore currently intended for a Windows C++ environment (for example, Visual Studio or MinGW-w64).

The source uses C++ standard-library features available in C++11 or later.

Compile the implementation as an object file:

```bash
g++ -std=c++11 -c hclass.cpp -o hclass.o
```

To build an executable, add your own source file containing `main()`:

```bash
g++ -std=c++11 main.cpp hclass.cpp -o calculator.exe
```

Make sure `hclasshead.hpp` is in the same directory as `hclass.cpp` and your application source.

## Basic usage

```cpp
#include <iostream>
#include "hclasshead.hpp"

int main() {
    h a("12345678901234567890.123");
    h b("2.5");

    std::cout << a + b << std::endl;
    std::cout << a * b << std::endl;
    std::cout << a / b << std::endl;
    return 0;
}
```

## Precision settings

The implementation currently defines:

- `h::_hprecdivi = 100`: maximum iteration count used by the division routine.
- `h::_hprecsqrt = 200`: configured digit count used by the square-root routine.

These are implementation limits; the project should not be described as having mathematically unlimited precision.

## Authorship

The project was primarily designed and written manually by the repository author. The `sqrt` function was generated with assistance from GPT; the other project code was written manually.

## Known limitations

- The project has not yet been accompanied by a comprehensive automated test suite.
- `h::getprec()` is currently a placeholder that returns `h(0)`; decimal-place formatting is not implemented there.
- The current `abs()` implementation changes the sign in both directions, rather than always returning a non-negative value.
- The implementation defines console input helpers `cinstr()`, but their declarations are not currently present in the public header.
- The code has not been verified here with a full build or exhaustive arithmetic tests.

Issues and suggestions are welcome.
