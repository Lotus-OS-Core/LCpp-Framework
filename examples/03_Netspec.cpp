/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 03: Netspec Documentation Style
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates the Solidity-like Netspec documentation system
 * /// @dev Shows all Netspec tags and proper documentation placement
 */

#include "lcpp/lcpp.hpp"

/// @title Calculator Library
/// @author Lotus Documentation Team
/// @notice A collection of mathematical procedures for demonstration
/// @dev All procedures in this namespace demonstrate Netspec tags
namespace CalculatorDemo {

/// @notice Adds two integers and returns the result
/// @dev Uses standard addition operator, no overflow handling
/// @param a The first integer to add
/// @param b The second integer to add
/// @return The sum of a and b
procedure(int, add, int a, int b)
begin_code
    return a + b;
end_code

/// @notice Subtracts the second integer from the first
/// @dev Simple subtraction, may produce negative results
/// @param a The integer to subtract from
/// @param b The integer to subtract
/// @return The difference between a and b
procedure(int, subtract, int a, int b)
begin_code
    return a - b;
end_code

/// @notice Multiplies two floating-point numbers
/// @dev Returns double precision result
/// @param a The first factor
/// @param b The second factor
/// @return The product of a and b
procedure(double, multiply, double a, double b)
begin_code
    return a * b;
end_code

/// @notice Divides the first number by the second
/// @dev Throws exception if divisor is zero
/// @param numerator The dividend
/// @param denominator The divisor (must not be zero)
/// @return The quotient of numerator divided by denominator
/// @throws runtime_error if denominator is zero
procedure(double, divide, double numerator, double denominator)
begin_code
    if (denominator == 0.0) {
        throw std::runtime_error("Division by zero error");
    }
    return numerator / denominator;
end_code

} // namespace CalculatorDemo

/// @title String Processor
/// @author Lotus Documentation Team
/// @notice Demonstrates Netspec with template procedures
namespace StringDemo {

/// @notice Converts a string to uppercase
/// @dev Uses standard library transform with toupper
/// @param input The string to convert
/// @return A new string in uppercase
nreturn uppercase version of input
procedure(std::string, toUpper, const std::string& input)
begin_code
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return result;
end_code

/// @notice Counts the number of vowels in a string
/// @dev Checks for a, e, i, o, u (case insensitive)
/// @param text The text to analyze
/// @return The count of vowels found
/// @dev Time complexity is O(n) where n is string length
procedure(int, countVowels, const std::string& text)
begin_code
    int count = 0;
    std::string vowels = "aeiouAEIOU";
    for (char c : text) {
        if (vowels.find(c) != std::string::npos) {
            count++;
        }
    }
    return count;
end_code

} // namespace StringDemo

/// @title Data Validator
/// @author Lotus Documentation Team
/// @notice Demonstrates Netspec for validation procedures
namespace ValidatorDemo {

/// @notice Validates that an email address is properly formatted
/// @dev Simple check: must contain @ and at least one character before and after
/// @param email The email address to validate
/// @return True if valid format, false otherwise
/// @dev This is a basic validation, not RFC compliant
procedure(bool, isValidEmail, const std::string& email)
begin_code
    size_t atPos = email.find('@');
    if (atPos == std::string::npos || atPos == 0 || atPos == email.length() - 1) {
        return false;
    }
    size_t dotPos = email.find('.', atPos + 1);
    return dotPos != std::string::npos && dotPos < email.length() - 1;
end_code

/// @notice Validates that a number is within a specified range
/// @dev Inclusive bounds (min and max are valid values)
/// @param value The value to validate
/// @param min The minimum allowed value
/// @param max The maximum allowed value
/// @return True if value is within range, false otherwise
/// @tparam T Must support comparison operators
template<typename T>
procedure(bool, isInRange, T value, T min, T max)
begin_code
    return value >= min && value <= max;
end_code

} // namespace ValidatorDemo

LCPP_MAIN("NetspecDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Netspec Documentation Example");
    
    LCPP_SECTION("Calculator Procedures")
    std::cout << "Add: " << CalculatorDemo::add(10, 5) << std::endl;
    std::cout << "Subtract: " << CalculatorDemo::subtract(10, 5) << std::endl;
    std::cout << "Multiply: " << CalculatorDemo::multiply(10.5, 2) << std::endl;
    std::cout << "Divide: " << CalculatorDemo::divide(10.0, 2.0) << std::endl;
    
    LCPP_SECTION("String Procedures")
    std::cout << "Uppercase: " << StringDemo::toUpper("hello world") << std::endl;
    std::cout << "Vowel count in 'hello': " << StringDemo::countVowels("hello") << std::endl;
    
    LCPP_SECTION("Validator Procedures")
    std::cout << "Valid email 'test@example.com': " 
              << (ValidatorDemo::isValidEmail("test@example.com") ? "true" : "false") << std::endl;
    std::cout << "Valid email 'invalid': " 
              << (ValidatorDemo::isValidEmail("invalid") ? "true" : "false") << std::endl;
    std::cout << "15 in range [0, 20]: " 
              << (ValidatorDemo::isInRange(15, 0, 20) ? "true" : "false") << std::endl;
    
    Lotus::Procedures::printGoodbye("Netspec Documentation Example");
    
LCPP_MAIN_END
