# Lotus C++ Core Framework (LC++)

**Version:** 0.7.43
**License:** MIT
**Author:** Lotus Framework Team

---

## Overview

**Lotus C++ (LC++)** is a **header-only** framework designed to enhance C++ with modern, expressive, and maintainable patterns. It provides:

- **Pascal-like procedure syntax** for cleaner code organization.
- **Aspect-oriented programming (AOP) decorators** for cross-cutting concerns like logging, timing, and validation.
- **Variable management system** with mutable, immutable, and global variable wrappers.
- **Solidity-like documentation** (`Netspec`) for clear, self-documenting code.
- **Namespace utilities** for better scope management.

---

## Features

### 1. **Announce Block System**
- Generate **visually appealing headers** for your programs.
- Example:
  ```cpp
  LCPP_ANNOUNCE("MyApp", "John Doe", "A demo application", "1.0");
  ```

### 2. **Pascal-like Procedure Syntax**
- Define procedures with a **clean, readable syntax**:
  ```cpp
  procedure(void, greet, const std::string& name)
  begin_code
      std::cout << "Hello, " << name << "!" << std::endl;
  end_code
  ```

### 3. **Decorator System (AOP)**
- **Log**, **time**, **validate**, and **retry** function executions:
  ```cpp
  auto loggedFunc = Lotus::make_logged([]() { return 42; }, "myFunction");
  auto timedFunc = Lotus::make_timed([]() { return 42; }, "myFunction");
  ```

### 4. **Variable Platform**
- **Mutable**, **immutable**, and **global** variable wrappers:
  ```cpp
  Lotus::Var<int> counter(0); // Mutable
  Lotus::Immutable<int> pi(3.14); // Immutable
  Lotus::GlobalVar<int> globalCounter; // Global
  ```

### 5. **Netspec Documentation**
- **Solidity-like** documentation tags for functions and procedures:
```cpp
///@notice This function calculates the factorial of a number.
///@param n The input number.
///@return The factorial result.
```

### 6. **Namespace Utilities**
- **Scope management** for namespaces:
  ```cpp
  begin_namespace(MyNamespace)
      // Code here
  end_namespace
  ```

### 7. **Utility Macros**
- **Print separators**, **assertions**, **unique IDs**, and more:
  ```cpp
  LCPP_PRINT_SEPARATOR();
  LCPP_ASSERT(x > 0, "x must be positive");
  ```

### 8. **Predefined Procedures**
- **Common operations** like `swapValues`, `findMax`, `factorial`, etc.

### 9. **Standardized Main Entry Point**
- **Consistent program startup**:
  ```cpp
  LCPP_MAIN("MyApp", "John Doe", "1.0")
      // Program logic here
  LCPP_MAIN_END
  ```

---

## Installation

### **Header-Only Usage**
1. **Download** `lcpp_framework.hpp`.
2. **Include** it in your project:
   ```cpp
   #include "lcpp_framework.hpp"
   ```

### **Dependencies**
- **C++17 or later** (required for features like `std::optional`, `std::variant`, and nested namespaces).
- **Standard Library** (no external dependencies).

---

## Usage Examples

### **1. Basic Procedure**
```cpp
procedure(int, add, int a, int b)
begin_code
    return a + b;
end_code
```

### **2. Decorated Function**
```cpp
auto loggedAdd = Lotus::make_logged(
    []() { return add(2, 3); },
    "addFunction"
);
loggedAdd(); // Logs entry/exit
```

### **3. Immutable Variable**
```cpp
Lotus::Immutable<double> pi(3.14159);
std::cout << pi.get(); // 3.14159
```

### **4. Global Variable**
```cpp
Lotus::GlobalVar<int> appCounter;
appCounter.initialize(100);
std::cout << appCounter.get(); // 100
```

### **5. Netspec Documentation**
```cpp
///@title My Utility Library
///@author John Doe
///@notice This library provides math utilities.
```

---

## Documentation

### **Code Documentation**
- Use **Doxygen** or similar tools to generate documentation from `Netspec` tags.

### **Examples**
- See the `/examples` directory for sample programs.

---

## Contributing

1. **Fork** the repository.
2. **Create a feature branch**.
3. **Submit a pull request**.

---

## License

**MIT License** – See [LICENSE](LICENSE) for details.

---

## Support

- **Issues:** Report bugs or request features on GitHub.
- **Community:** Join the discussion on [Lotus C++ Forum](https://lotuschain.org/casestudy).

---

**Happy coding with Lotus C++!** 🌸