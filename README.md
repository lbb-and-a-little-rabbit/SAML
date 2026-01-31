# SAML — Simple Algorithm and Mathematics Library

SAML is a lightweight C++ library focused on algorithmic utilities and arbitrary-precision mathematics.

The library currently provides a high-performance arbitrary-length integer implementation (`Real_Integer`), supporting basic arithmetic operations such as addition, subtraction, multiplication, and division. All operations are implemented without relying on third-party big number libraries, making SAML suitable for learning purposes, competitive programming utilities, and custom numerical systems.

### Features
- Arbitrary-precision integer arithmetic
- Support for `+`, `-`, `*`, `/` operators
- Clean and minimal C++20 interface
- Cross-platform build with CMake
- Static and shared library support

### Typical Use Cases
- Large integer calculations beyond built-in types
- Algorithm and data structure experiments
- Custom calculators or expression evaluators
- Educational projects involving number theory

### Example

```cpp
#include <SAML/Super_Calculator.h>

sa::Real_Integer a("12345678901234567890");
sa::Real_Integer b("987654321");

auto c = a * b;
```

