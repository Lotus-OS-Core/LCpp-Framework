/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 18: Exception Handling
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates try/catch blocks within procedures
 * /// @dev Shows exception throwing and catching in LC++
 */

#include "lcpp/lcpp.hpp"

/// @title Custom Exception Types
/// @author Lotus Framework Team
/// @notice Application-specific exception classes
namespace Exceptions {

/// @notice Base exception for validation errors
class ValidationException : public std::runtime_error {
public:
    explicit ValidationException(const std::string& msg) 
        : std::runtime_error(msg) {}
};

/// @notice Exception for invalid input
class InvalidInputException : public ValidationException {
public:
    explicit InvalidInputException(const std::string& msg)
        : ValidationException(msg) {}
};

/// @notice Exception for out-of-range errors
class OutOfRangeException : public ValidationException {
public:
    explicit OutOfRangeException(const std::string& msg)
        : ValidationException(msg) {}
};

/// @notice Exception for arithmetic errors
class ArithmeticException : public ValidationException {
public:
    explicit ArithmeticException(const std::string& msg)
        : ValidationException(msg) {}
};

} // namespace Exceptions

/// @notice Validates that a number is positive
/// @dev Throws exception if invalid
/// @param value The value to validate
/// @throws InvalidInputException if value <= 0
procedure(void, validatePositive, double value)
begin_code
    if (value <= 0) {
        throw Exceptions::InvalidInputException(
            "Value must be positive, got: " + std::to_string(value));
    }
end_code

/// @notice Validates that a number is within range
/// @dev Throws exception if out of range
/// @param value The value to validate
/// @param min The minimum allowed value
/// @param max The maximum allowed value
/// @throws OutOfRangeException if value is out of range
procedure(void, validateRange, double value, double min, double max)
begin_code
    if (value < min || value > max) {
        throw Exceptions::OutOfRangeException(
            "Value " + std::to_string(value) + " is not in range [" + 
            std::to_string(min) + ", " + std::to_string(max) + "]");
    }
end_code

/// @notice Performs division with validation
/// @dev Throws exception on division by zero
/// @param numerator The numerator
/// @param denominator The denominator
/// @return The quotient
/// @throws ArithmeticException if denominator is zero
procedure(double, safeDivide, double numerator, double denominator)
begin_code
    if (denominator == 0.0) {
        throw Exceptions::ArithmeticException("Division by zero");
    }
    return numerator / denominator;
end_code

/// @notice Calculates square root with validation
/// @dev Throws exception on negative input
/// @param value The value
/// @return The square root
/// @throws InvalidInputException if value is negative
procedure(double, safeSqrt, double value)
begin_code
    validatePositive(value);
    return std::sqrt(value);
end_code

/// @notice Calculates logarithm with validation
/// @dev Throws exception on non-positive input
/// @param value The value
/// @return The natural logarithm
/// @throws InvalidInputException if value <= 0
procedure(double, safeLog, double value)
begin_code
    if (value <= 0) {
        throw Exceptions::InvalidInputException(
            "Logarithm requires positive value, got: " + std::to_string(value));
    }
    return std::log(value);
end_code

/// @notice Computes power with validation
/// @dev Handles special cases
/// @param base The base
/// @param exponent The exponent
/// @return The result
procedure(double, safePower, double base, int exponent)
begin_code
    if (base == 0.0 && exponent <= 0) {
        throw Exceptions::ArithmeticException(
            "Cannot raise 0 to a non-positive power");
    }
    return std::pow(base, exponent);
end_code

/// @notice Reads an integer from input with validation
/// @dev Handles conversion errors
/// @param prompt The prompt to display
/// @param min Minimum allowed value
/// @param max Maximum allowed value
/// @return The validated integer
procedure(int, readValidatedInt, const std::string& prompt, int min, int max)
begin_code
    while (true) {
        std::cout << prompt;
        try {
            std::string input;
            std::getline(std::cin, input);
            
            // Try to parse the input
            size_t pos;
            int value = std::stoi(input, &pos);
            
            // Check if entire string was parsed
            if (pos != input.length()) {
                throw Exceptions::InvalidInputException(
                    "Invalid integer format: '" + input + "'");
            }
            
            // Check range
            validateRange(value, min, max);
            
            return value;
        } catch (const std::invalid_argument& e) {
            std::cout << "  Error: Please enter a valid integer." << std::endl;
        } catch (const Exceptions::ValidationException& e) {
            std::cout << "  Error: " << e.what() << std::endl;
        }
    }
end_code

/// @notice A procedure that may throw multiple exception types
/// @dev Demonstrates catch handling for different types
/// @param operation The operation type (1-4)
/// @param a First argument
/// @param b Second argument
/// @return The result
procedure(double, performOperation, int operation, double a, double b)
begin_code
    switch (operation) {
        case 1:  // Division
            return safeDivide(a, b);
        case 2:  // Square root
            return safeSqrt(a);
        case 3:  // Logarithm
            return safeLog(a);
        case 4:  // Power
            return safePower(a, static_cast<int>(b));
        default:
            throw Exceptions::InvalidInputException(
                "Unknown operation: " + std::to_string(operation));
    }
end_code

/// @notice Demonstrates exception handling in procedures
procedure(void, demonstrateExceptionHandling)
begin_code
    LCPP_SECTION("Division with Exception Handling")
    
    std::vector<std::pair<double, double>> divisions = {
        {10.0, 2.0},
        {10.0, 0.0},  // This will throw
        {7.5, 3.0}
    };
    
    for (const auto& div : divisions) {
        try {
            double result = safeDivide(div.first, div.second);
            std::cout << "  " << div.first << " / " << div.second 
                      << " = " << result << std::endl;
        } catch (const Exceptions::ArithmeticException& e) {
            std::cout << "  Arithmetic error: " << e.what() << std::endl;
        }
    }
    
    LCPP_SECTION("Square Root with Exception Handling")
    
    std::vector<double> values = {16.0, 0.0, -4.0};
    
    for (double val : values) {
        try {
            double result = safeSqrt(val);
            std::cout << "  sqrt(" << val << ") = " << result << std::endl;
        } catch (const Exceptions::InvalidInputException& e) {
            std::cout << "  Input error for sqrt(" << val << "): " << e.what() << std::endl;
        }
    }
    
    LCPP_SECTION("Range Validation")
    
    try {
        validateRange(150, 0, 100);
    } catch (const Exceptions::OutOfRangeException& e) {
        std::cout << "  Range error: " << e.what() << std::endl;
    }
    
    LCPP_SECTION("Multiple Exception Types")
    
    std::vector<std::tuple<int, double, double>> operations = {
        {1, 10.0, 2.0},   // Division
        {1, 10.0, 0.0},   // Division by zero
        {2, 25.0, 0.0},   // Square root
        {3, 0.5, 0.0},    // Logarithm
        {5, 1.0, 1.0}     // Unknown operation
    };
    
    for (const auto& op : operations) {
        try {
            double result = performOperation(std::get<0>(op), 
                                              std::get<1>(op), 
                                              std::get<2>(op));
            std::cout << "  Operation " << std::get<0>(op) << "(" 
                      << std::get<1>(op) << ", " << std::get<2>(op) 
                      << ") = " << result << std::endl;
        } catch (const Exceptions::ValidationException& e) {
            std::cout << "  Validation error: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cout << "  Unexpected error: " << e.what() << std::endl;
        }
    }
    
    LCPP_SECTION("Input Validation")
    
    std::cout << "  Note: Input validation demonstration (commented out to avoid blocking):" << std::endl;
    std::cout << "  int age = readValidatedInt(\"Enter age (0-150): \", 0, 150);" << std::endl;
    // Uncomment the line below to test interactive input:
    // int age = readValidatedInt("Enter age (0-150): ", 0, 150);
    
    LCPP_SECTION("Nested Try-Catch")
    
    try {
        try {
            safeDivide(10.0, 0.0);
        } catch (const Exceptions::ArithmeticException& e) {
            std::cout << "  Inner catch: " << e.what() << std::endl;
            std::cout << "  Rethrowing with additional context..." << std::endl;
            throw Exceptions::ValidationException(
                std::string("Outer context: ") + e.what());
        }
    } catch (const Exceptions::ValidationException& e) {
        std::cout << "  Outer catch: " << e.what() << std::endl;
    }
end_code

LCPP_MAIN("ExceptionHandlingDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Exception Handling Example");
    
    demonstrateExceptionHandling();
    
    Lotus::Procedures::printGoodbye("Exception Handling Example");
    
LCPP_MAIN_END
