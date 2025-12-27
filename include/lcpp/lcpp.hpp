/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Lotus C++ Core Framework Header
 * /// @author Lotus Framework Team
 * /// @notice The core header file for the LC++ Framework providing procedural syntax,
 * ///         decorator patterns, and variable management systems
 * /// @dev All macros, templates, and utilities for the Lotus C++ coding style
 *
 * ============================================================================
 * ============================================================================
 *                          LC++ FRAMEWORK CORE
 *                     Lotus C++ Framework Version 0.7.43
 * ============================================================================
 * ============================================================================
 *
 * This header-only framework provides:
 * - Procedure syntax (Pascal-like named code blocks)
 * - Decorator system (aspect-oriented programming)
 * - Variable platform (mutable, immutable, constant)
 * - Netspec documentation style (Solidity-like)
 * - Namespace utilities for non-global libraries
 *
 * ============================================================================
 */

#ifndef LCPP_FRAMEWORK_HPP
#define LCPP_FRAMEWORK_HPP

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>
#include <optional>
#include <variant>
#include <chrono>
#include <thread>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <type_traits>
#include <concepts>

// ============================================================================
// SECTION: ANNOUNCE BLOCK TEMPLATE
// ============================================================================
/**
 * @defgroup AnnounceBlock Announce Block System
 * @brief Macros to generate Solidity-like announce blocks at the top of files
 * @{
 */

/**
 * @brief Generates the LC++ announce block header
 * @param PROGRAM_NAME The name of the program
 * @param AUTHOR The author's name
 * @param NOTICE A brief description of the program
 * @param VERSION The version of the program
 */
#define LCPP_ANNOUNCE(PROGRAM_NAME, AUTHOR, NOTICE, VERSION) \
    std::cout << "╔══════════════════════════════════════════════════════════╗\n"; \
    std::cout << "║  LC++ (Lotus C++ Framework)                               ║\n"; \
    std::cout << "║  Program: " << PROGRAM_NAME << std::string(41 - strlen(PROGRAM_NAME), ' ') << "║\n"; \
    std::cout << "║  Author: " << AUTHOR << std::string(43 - strlen(AUTHOR), ' ') << "║\n"; \
    std::cout << "║  Notice: " << NOTICE << std::string(43 - strlen(NOTICE), ' ') << "║\n"; \
    std::cout << "║  Version: " << VERSION << std::string(39 - strlen(VERSION), ' ') << "║\n"; \
    std::cout << "╚══════════════════════════════════════════════════════════╝\n\n"

/** @} */

// ============================================================================
// SECTION: PROCEDURE SYNTAX (PASCAL-LIKE)
// ============================================================================
/**
 * @defgroup Procedures Procedure System
 * @brief Pascal-like procedure syntax for C++
 * @{
 */

/**
 * @brief Defines a procedure with parameters (Pascal-like syntax)
 * @param RETURN_TYPE The return type of the procedure
 * @param NAME The name of the procedure
 * @param ... Parameter list
 */
#define procedure(RETURN_TYPE, NAME, ...) \
    RETURN_TYPE NAME(__VA_ARGS__)

/**
 * @brief Defines a void procedure (no return value)
 * @param NAME The name of the procedure
 * @param ... Parameter list
 */
#define void_procedure(NAME, ...) \
    void NAME(__VA_ARGS__)

/**
 * @brief Begins a code block (alternative to '{')
 * @note Syntactic sugar for better readability
 */
#define begin_code {

/**
 * @brief Ends a code block (alternative to '}')
 * @note Syntactic sugar for better readability
 */
#define end_code }

/**
 * @brief Defines a local procedure (nested function-like macro)
 * @param RETURN_TYPE The return type
 * @param NAME The procedure name
 * @param ... Parameters
 */
#define local_procedure(RETURN_TYPE, NAME, ...) \
    std::function<RETURN_TYPE(__VA_ARGS__)> NAME = [&](__VA_ARGS__) -> RETURN_TYPE

/** @} */

// ============================================================================
// SECTION: DECORATOR SYSTEM
// ============================================================================
/**
 * @defgroup Decorators Decorator System
 * @brief Aspect-oriented programming decorators for functions and procedures
 * @{
 */

namespace Lotus {
namespace Decorators {

/**
 * @class DecoratorBase
 * @brief Base class for all decorators
 * @tparam T The return type of the decorated function
 */
template<typename T>
class DecoratorBase {
public:
    virtual ~DecoratorBase() = default;
    virtual T execute() = 0;
};

/**
 * @class FunctionDecorator
 * @brief Wraps a function with decorator logic
 * @tparam T The return type of the function
 */
template<typename T>
class FunctionDecorator : public DecoratorBase<T> {
private:
    std::function<T()> m_function;
    std::string m_name;

public:
    /**
     * @brief Constructor for FunctionDecorator
     * @param func The function to decorate
     * @param name The name of the function
     */
    FunctionDecorator(std::function<T()> func, std::string name)
        : m_function(func), m_name(name) {}

    /**
     * @notice Executes the decorated function
     * @return The result of the function execution
     */
    T execute() override {
        return m_function();
    }

    /**
     * @notice Gets the name of the decorated function
     * @return The function name
     */
    std::string getName() const { return m_name; }
};

/**
 * @class LoggingDecorator
 * @brief Decorator that logs function entry and exit
 * @tparam T The return type of the function
 */
template<typename T>
class LoggingDecorator : public FunctionDecorator<T> {
private:
    bool m_enabled;

public:
    LoggingDecorator(std::function<T()> func, std::string name, bool enabled = true)
        : FunctionDecorator<T>(func, name), m_enabled(enabled) {}

    T execute() override {
        if (m_enabled) {
            std::cout << "[LOG] Entering: " << this->getName() << std::endl;
        }
        T result = FunctionDecorator<T>::execute();
        if (m_enabled) {
            std::cout << "[LOG] Exiting: " << this->getName() << std::endl;
        }
        return result;
    }
};

/**
 * @class TimingDecorator
 * @brief Decorator that measures execution time
 * @tparam T The return type of the function
 */
template<typename T>
class TimingDecorator : public FunctionDecorator<T> {
private:
    bool m_enabled;

public:
    TimingDecorator(std::function<T()> func, std::string name, bool enabled = true)
        : FunctionDecorator<T>(func, name), m_enabled(enabled) {}

    T execute() override {
        if (m_enabled) {
            std::cout << "[TIMING] Starting: " << this->getName() << std::endl;
        }
        auto start = std::chrono::high_resolution_clock::now();
        T result = FunctionDecorator<T>::execute();
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        if (m_enabled) {
            std::cout << "[TIMING] " << this->getName() << " took " 
                      << duration.count() << " microseconds" << std::endl;
        }
        return result;
    }
};

/**
 * @class ValidationDecorator
 * @brief Decorator that validates preconditions before execution
 * @tparam T The return type of the function
 */
template<typename T>
class ValidationDecorator : public FunctionDecorator<T> {
private:
    std::function<bool()> m_validator;
    std::string m_errorMessage;

public:
    ValidationDecorator(std::function<T()> func, std::string name,
                       std::function<bool()> validator, std::string errorMsg)
        : FunctionDecorator<T>(func, name), m_validator(validator), m_errorMessage(errorMsg) {}

    T execute() override {
        if (!m_validator()) {
            throw std::runtime_error("[VALIDATION] " + m_errorMessage);
        }
        return FunctionDecorator<T>::execute();
    }
};

/**
 * @class RetryDecorator
 * @brief Decorator that retries failed operations
 * @tparam T The return type of the function
 */
template<typename T>
class RetryDecorator : public FunctionDecorator<T> {
private:
    int m_maxRetries;
    int m_currentRetry;

public:
    RetryDecorator(std::function<T()> func, std::string name, int maxRetries = 3)
        : FunctionDecorator<T>(func, name), m_maxRetries(maxRetries), m_currentRetry(0) {}

    T execute() override {
        while (m_currentRetry < m_maxRetries) {
            try {
                return FunctionDecorator<T>::execute();
            } catch (const std::exception& e) {
                m_currentRetry++;
                if (m_currentRetry >= m_maxRetries) {
                    throw;
                }
                std::cout << "[RETRY] Attempt " << m_currentRetry + 1 << " of " 
                          << m_maxRetries << " for " << this->getName() << std::endl;
            }
        }
        throw std::runtime_error("Max retries exceeded");
    }
};

} // namespace Decorators

/**
 * @brief Creates a decorated function with logging
 * @param func The function to decorate
 * @param name The name for logging
 * @return A decorated function wrapper
 */
template<typename T>
std::function<T()> make_logged(std::function<T()> func, const std::string& name) {
    return [func, name]() -> T {
        std::cout << "[LOG] Entering: " << name << std::endl;
        T result = func();
        std::cout << "[LOG] Exiting: " << name << std::endl;
        return result;
    };
}

/**
 * @brief Creates a decorated function with timing
 * @param func The function to decorate
 * @param name The name for timing output
 * @return A decorated function wrapper
 */
template<typename T>
std::function<T()> make_timed(std::function<T()> func, const std::string& name) {
    return [func, name]() -> T {
        auto start = std::chrono::high_resolution_clock::now();
        T result = func();
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "[TIMING] " << name << " took " << duration.count() << " microseconds" << std::endl;
        return result;
    };
}

/**
 * @brief Creates a decorated function with validation
 * @param func The function to decorate
 * @param name The name for error messages
 * @param validator The validation function
 * @param errorMessage The error message if validation fails
 * @return A decorated function wrapper
 */
template<typename T>
std::function<T()> make_validated(std::function<T()> func, const std::string& name,
                                  std::function<bool()> validator, const std::string& errorMessage) {
    return [func, name, validator, errorMessage]() -> T {
        if (!validator()) {
            throw std::runtime_error("[VALIDATION] " + errorMessage);
        }
        return func();
    };
}

} // namespace Lotus

/** @} */

// ============================================================================
// SECTION: VARIABLE PLATFORM
// ============================================================================
/**
 * @defgroup Variables Variable Platform
 * @brief Comprehensive variable management system with different storage semantics
 * @{
 */

namespace Lotus {
namespace Variable {

/**
 * @class Mutable
 * @brief Standard mutable variable wrapper
 * @tparam T The type of the variable
 * @note Can be modified after initialization
 */
template<typename T>
class Mutable {
private:
    T m_value;

public:
    /**
     * @brief Default constructor
     */
    Mutable() : m_value(T{}) {}

    /**
     * @brief Value constructor
     * @param value The initial value
     */
    explicit Mutable(const T& value) : m_value(value) {}

    /**
     * @brief Copy constructor
     */
    Mutable(const Mutable& other) : m_value(other.m_value) {}

    /**
     * @notice Gets the current value
     * @return The current value
     */
    T get() const { return m_value; }

    /**
     * @notice Sets a new value
     * @param value The new value to set
     */
    void set(const T& value) { m_value = value; }

    /**
     * @notice Modifies the value using a function
     * @param func The modification function
     */
    void modify(std::function<void(T&)> func) { func(m_value); }

    /**
     * @notice Gets a reference to the value (for advanced manipulation)
     * @return Reference to the value
     */
    T& ref() { return m_value; }

    /**
     * @notice Assignment operator
     */
    Mutable& operator=(const T& value) { m_value = value; return *this; }

    /**
     * @notice Addition assignment operator
     */
    Mutable& operator+=(const T& value) { m_value += value; return *this; }

    /**
     * @notice Subtraction assignment operator
     */
    Mutable& operator-=(const T& value) { m_value -= value; return *this; }
};

/**
 * @class Immutable
 * @brief Immutable (const) variable wrapper
 * @tparam T The type of the variable
 * @note Can only be read, not modified after initialization
 */
template<typename T>
class Immutable {
private:
    const T m_value;

public:
    /**
     * @brief Value constructor
     * @param value The initial value (cannot be changed later)
     */
    explicit Immutable(const T& value) : m_value(value) {}

    /**
     * @notice Gets the current value (read-only)
     * @return The current value
     */
    T get() const { return m_value; }

    /**
     * @notice Gets the value as a different type (type conversion)
     * @tparam U The target type
     * @return The converted value
     */
    template<typename U>
    U as() const { return static_cast<U>(m_value); }

    /**
     * @notice Comparison operator (equality)
     */
    bool operator==(const Immutable& other) const { return m_value == other.m_value; }

    /**
     * @notice Comparison operator (inequality)
     */
    bool operator!=(const Immutable& other) const { return m_value != other.m_value; }
};

/**
 * @class Constant
 * @brief Compile-time constant wrapper
 * @tparam T The type of the constant
 * @note Must be initialized with a constexpr value
 */
template<typename T, T V>
class Constant {
public:
    /**
     * @notice The constant value (compile-time accessible)
     */
    static constexpr T value = V;

    /**
     * @notice Gets the constant value
     * @return The constant value
     */
    constexpr T get() const { return V; }

    /**
     * @notice Gets the type of the constant
     * @return The type as a string
     */
    static constexpr const char* type() { return typeid(T).name(); }
};

/**
 * @class Global
 * @brief Global variable wrapper with singleton pattern
 * @tparam T The type of the global variable
 * @note Accessible from any scope
 */
template<typename T>
class Global {
private:
    static T* m_instance;
    static bool m_initialized;

public:
    /**
     * @brief Gets the singleton instance
     * @return Reference to the global instance
     */
    static T& get() {
        if (!m_initialized) {
            static T instance;
            m_instance = &instance;
            m_initialized = true;
        }
        return *m_instance;
    }

    /**
     * @brief Initializes the global with a value
     * @param value The initial value
     */
    static void initialize(const T& value) {
        get() = value;
    }

    /**
     * @notice Resets the global instance (for testing)
     */
    static void reset() {
        if (m_initialized) {
            m_instance->~T();
            m_initialized = false;
        }
    }
};

// Static member definitions
template<typename T>
T* Global<T>::m_instance = nullptr;

template<typename T>
bool Global<T>::m_initialized = false;

/**
 * @class NonGlobal
 * @brief Namespace-scoped variable (not global)
 * @tparam T The type of the variable
 * @note Accessible only within its namespace scope
 */
template<typename T>
class NonGlobal {
private:
    T m_value;
    std::string m_scope;

public:
    /**
     * @brief Constructor with scope name
     * @param scope The namespace scope name
     * @param value The initial value
     */
    NonGlobal(const std::string& scope, const T& value = T{})
        : m_value(value), m_scope(scope) {}

    /**
     * @notice Gets the current value
     * @return The current value
     */
    T get() const { return m_value; }

    /**
     * @notice Sets a new value
     * @param value The new value
     */
    void set(const T& value) { m_value = value; }

    /**
     * @notice Gets the scope name
     * @return The scope name
     */
    std::string scope() const { return m_scope; }

    /**
     * @notice Resets to default value
     */
    void reset() { m_value = T{}; }
};

} // namespace Variable

// Type aliases for convenience
template<typename T>
using Var = Variable::Mutable<T>;

template<typename T>
using Const = Variable::Constant<T, T{}>;

template<typename T>
using Immutable = Variable::Immutable<T>;

template<typename T>
using GlobalVar = Variable::Global<T>;

template<typename T>
using NonGlobalVar = Variable::NonGlobal<T>;

} // namespace Lotus

/** @} */

// ============================================================================
// SECTION: NETSPEC DOCUMENTATION SYSTEM
// ============================================================================
/**
 * @defgroup Netspec Netspec Documentation System
 * @brief Solidity-like documentation comments for procedures and functions
 * @{
 */

/**
 * @defgroup NetspecTags Netspec Tags
 * @brief Documentation tags similar to Solidity's NatSpec
 * @{
 */

/**
 * @notice Brief description of a function or procedure (public-facing)
 */
#define nnotice /** @notice

/**
 * @dev Detailed description for developers
 */
#define ndev /** @dev

/**
 * @param Procedure parameter documentation
 */
#define nparam /** @param

/**
 * @return Return value documentation
 */
#define nreturn /** @return

/**
 * @title Title documentation
 */
#define ntitle /** @title

/**
 * @author Author documentation
 */
#define nauthor /** @author

/**
 * @brief Brief summary (alternative to notice)
 */
#define nbrief /** @brief

/**
 * @tpl Template parameter documentation
 */
#define ntpl /** @tparam

/** @} */

/** @} */

// ============================================================================
// SECTION: NAMESPACE UTILITIES
// ============================================================================
/**
 * @defgroup NamespaceUtils Namespace Utilities
 * @brief Utilities for creating and managing non-global namespaces
 * @{
 */

namespace Lotus {
namespace NamespaceUtils {

/**
 * @class ScopeGuard
 * @brief RAII helper for managing scope transitions
 */
class ScopeGuard {
private:
    std::string m_name;
    std::function<void()> m_exitCallback;

public:
    /**
     * @brief Constructor
     * @param name The scope name
     * @param enterCallback Function to call on scope entry
     * @param exitCallback Function to call on scope exit
     */
    ScopeGuard(const std::string& name, 
               std::function<void()> enterCallback = nullptr,
               std::function<void()> exitCallback = nullptr)
        : m_name(name), m_exitCallback(exitCallback) {
        if (enterCallback) enterCallback();
        std::cout << "[SCOPE] Entering namespace: " << m_name << std::endl;
    }

    /**
     * @brief Destructor - automatically exits scope
     */
    ~ScopeGuard() {
        std::cout << "[SCOPE] Exiting namespace: " << m_name << std::endl;
        if (m_exitCallback) m_exitCallback();
    }

    /**
     * @notice Gets the scope name
     * @return The scope name
     */
    std::string name() const { return m_name; }
};

/**
 * @brief Creates a namespace block with automatic scope management
 * @param NAMESPACE_NAME The name of the namespace
 */
#define begin_namespace(NAMESPACE_NAME) \
    namespace NAMESPACE_NAME { \
    Lotus::NamespaceUtils::ScopeGuard _scope_guard_(#NAMESPACE_NAME);

/**
 * @brief Ends a namespace block
 */
#define end_namespace \
    }

/**
 * @brief Creates an anonymous namespace block
 */
#define begin_anon_namespace \
    namespace {

/**
 * @brief Ends an anonymous namespace block
 */
#define end_anon_namespace \
    }

/**
 * @brief Creates a nested namespace (C++17 feature)
 */
#define nested_namespace(NAMESPACE_OUTER, NAMESPACE_INNER) \
    namespace NAMESPACE_OUTER::NAMESPACE_INNER {

} // namespace NamespaceUtils
} // namespace Lotus

/** @} */

// ============================================================================
// SECTION: UTILITY MACROS
// ============================================================================
/**
 * @defgroup Utilities Utility Macros and Functions
 * @brief General-purpose utilities for the Lotus framework
 * @{
 */

/**
 * @brief Prints a separator line
 */
#define LCPP_PRINT_SEPARATOR() \
    std::cout << std::string(60, '-') << std::endl

/**
 * @brief Prints a section header
 * @param TITLE The section title
 */
#define LCPP_SECTION(TITLE) \
    std::cout << "\n=== " << TITLE << " ===" << std::endl

/**
 * @brief Safe deletion macro
 * @param PTR The pointer to delete
 */
#define LCPP_SAFE_DELETE(PTR) \
    if (PTR) { delete PTR; PTR = nullptr; }

/**
 * @brief Creates a unique identifier
 * @param PREFIX The prefix for the identifier
 */
#define LCPP_UID(PREFIX) \
    (PREFIX + std::to_string(__LINE__) + std::to_string((intptr_t)__FILE__))

/**
 * @brief Converts a value to string
 * @param X The value to convert
 */
#define LCPP_TO_STRING(X) \
    ([](auto x) { std::ostringstream oss; oss << x; return oss.str(); }(X))

/**
 * @brief Foreach loop macro
 * @param IT Element variable name
 * @param COLLECTION The collection to iterate
 */
#define LCPP_FOREACH(IT, COLLECTION) \
    for (auto IT : COLLECTION)

/**
 * @brief Checks a condition and throws if false
 * @param COND The condition to check
 * @param MSG The error message
 */
#define LCPP_ASSERT(COND, MSG) \
    if (!(COND)) throw std::runtime_error("[ASSERT] " + std::string(MSG))

/**
 * @brief Gets the size of an array
 * @param ARR The array
 */
#define LCPP_ARRAY_SIZE(ARR) \
    (sizeof(ARR) / sizeof((ARR)[0]))

/** @} */

// ============================================================================
// SECTION: PROCEDURE DEFINITIONS
// ============================================================================
/**
 * @defgroup FrameworkProcedures Framework Procedures
 * @brief Pre-defined procedures for common operations
 * @{
 */

namespace Lotus {
namespace Procedures {

/**
 * @notice Prints a welcome message
 * @param programName The name of the program
 */
procedure(void, printWelcome, const std::string& programName)
begin_code
    std::cout << "Welcome to " << programName << "!" << std::endl;
    std::cout << "Running on LC++ Framework v0.7.43" << std::endl;
end_code

/**
 * @notice Prints a goodbye message
 * @param programName The name of the program
 */
procedure(void, printGoodbye, const std::string& programName)
begin_code
    std::cout << "Thank you for using " << programName << "!" << std::endl;
    std::cout << "Goodbye!" << std::endl;
end_code

/**
 * @notice Swaps two values
 * @tparam T The type of the values
 * @param a First value (reference)
 * @param b Second value (reference)
 */
template<typename T>
procedure(void, swapValues, T& a, T& b)
begin_code
    T temp = a;
    a = b;
    b = temp;
end_code

/**
 * @notice Finds the maximum of two values
 * @tparam T The type of the values
 * @param a First value
 * @param b Second value
 * @return The maximum value
 */
template<typename T>
procedure(T, findMax, const T& a, const T& b)
begin_code
    return (a > b) ? a : b;
end_code

/**
 * @notice Finds the minimum of two values
 * @tparam T The type of the values
 * @param a First value
 * @param b Second value
 * @return The minimum value
 */
template<typename T>
procedure(T, findMin, const T& a, const T& b)
begin_code
    return (a < b) ? a : b;
end_code

/**
 * @notice Calculates the factorial of a number
 * @param n The number
 * @return The factorial result
 */
procedure(long long, factorial, int n)
begin_code
    if (n <= 1) return 1;
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
end_code

/**
 * @notice Checks if a number is prime
 * @param n The number to check
 * @return True if prime, false otherwise
 */
procedure(bool, isPrime, int n)
begin_code
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
end_code

/**
 * @notice Reverses a string
 * @param str The string to reverse
 * @return The reversed string
 */
procedure(std::string, reverseString, const std::string& str)
begin_code
    std::string result = str;
    std::reverse(result.begin(), result.end());
    return result;
end_code

/**
 * @notice Converts a string to uppercase
 * @param str The string to convert
 * @return The uppercase string
 */
procedure(std::string, toUpperCase, const std::string& str)
begin_code
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), 
                   [](unsigned char c) { return std::toupper(c); });
    return result;
end_code

/**
 * @notice Converts a string to lowercase
 * @param str The string to convert
 * @return The lowercase string
 */
procedure(std::string, toLowerCase, const std::string& str)
begin_code
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
end_code

} // namespace Procedures
} // namespace Lotus

/** @} */

// ============================================================================
// SECTION: MAIN FRAMEWORK ENTRY POINT
// ============================================================================

/**
 * @defgroup MainEntry Main Entry Point
 * @brief Standardized main function for LC++ programs
 * @{
 */

/**
 * @brief Standardized main function with framework initialization
 * @note Use this macro to create a standard LC++ main entry point
 */
#define LCPP_MAIN(PROGRAM_NAME, AUTHOR, VERSION) \
    int main(int argc, char* argv[]) { \
        LCPP_ANNOUNCE(PROGRAM_NAME, AUTHOR, "LC++ Framework Application", VERSION); \
        std::cout << "Starting " << PROGRAM_NAME << "..." << std::endl; \
        LCPP_PRINT_SEPARATOR(); \

/**
 * @brief Ends the main function
 */
#define LCPP_MAIN_END \
        LCPP_PRINT_SEPARATOR(); \
        std::cout << "Program completed successfully." << std::endl; \
        return 0; \
    }

/** @} */

#endif // LCPP_FRAMEWORK_HPP
