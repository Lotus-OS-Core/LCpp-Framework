/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 04: Procedures with Parameters
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates passing arguments to procedures by value, reference, and pointer
 * /// @dev Shows different parameter passing mechanisms and their effects
 */

#include "lcpp/lcpp.hpp"

/// @notice Demonstrates pass-by-value parameters
/// @dev The original variable is not modified
/// @param value A copy of the value is passed
procedure(void, passByValue, int value)
begin_code
    value = 999;  // This only modifies the local copy
    std::cout << "  Inside passByValue: value = " << value << std::endl;
end_code

/// @notice Demonstrates pass-by-reference parameters
/// @dev The original variable IS modified
/// @param value Reference to the original variable
procedure(void, passByReference, int& value)
begin_code
    value = 999;  // This modifies the original
    std::cout << "  Inside passByReference: value = " << value << std::endl;
end_code

/// @notice Demonstrates const reference parameters
/// @dev Read-only access to the original
/// @param value Const reference to the original
procedure(void, passByConstRef, const int& value)
begin_code
    // value = 999;  // This would be a compile error!
    std::cout << "  Inside passByConstRef: value = " << value << std::endl;
end_code

/// @notice Demonstrates pass-by-pointer parameters
/// @dev Pointer to the original variable
/// @param ptr Pointer to the original variable
procedure(void, passByPointer, int* ptr)
begin_code
    if (ptr) {
        *ptr = 888;  // Modifies the original
        std::cout << "  Inside passByPointer: *ptr = " << *ptr << std::endl;
    }
end_code

/// @notice Demonstrates template procedures with generic parameters
/// @dev Works with any type that supports comparison
/// @tparam T The type of the values
/// @param a First value
/// @param b Second value
/// @return The maximum of a and b
template<typename T>
procedure(T, findMaximum, const T& a, const T& b)
begin_code
    return (a > b) ? a : b;
end_code

/// @notice Demonstrates procedures with multiple parameters
/// @dev Shows various parameter combinations
/// @param name The person's name
/// @param age The person's age
/// @param isStudent Whether the person is a student
/// @param gpa The person's GPA (optional, defaults to 0.0)
procedure(void, printPersonInfo, const std::string& name, int age, 
          bool isStudent, double gpa = 0.0)
begin_code
    std::cout << "  Name: " << name << std::endl;
    std::cout << "  Age: " << age << std::endl;
    std::cout << "  Student: " << (isStudent ? "Yes" : "No") << std::endl;
    std::cout << "  GPA: " << gpa << std::endl;
end_code

/// @notice Demonstrates procedures returning multiple values via references
/// @dev Uses reference parameters to return multiple results
/// @param a First number
/// @param b Second number
/// @param sum Reference to store the sum
/// @param product Reference to store the product
procedure(void, calculateSumAndProduct, double a, double b, 
          double& sum, double& product)
begin_code
    sum = a + b;
    product = a * b;
end_code

/// @notice Main demonstration procedure
procedure(void, demonstrateParameterPassing)
begin_code
    LCPP_SECTION("Parameter Passing Demonstration")
    
    int value = 42;
    
    std::cout << "Original value: " << value << std::endl;
    
    std::cout << "\nPass by value:" << std::endl;
    passByValue(value);
    std::cout << "After call: " << value << std::endl;
    
    std::cout << "\nPass by reference:" << std::endl;
    passByReference(value);
    std::cout << "After call: " << value << std::endl;
    
    std::cout << "\nPass by const reference:" << std::endl;
    passByConstRef(value);
    std::cout << "After call: " << value << std::endl;
    
    std::cout << "\nPass by pointer:" << std::endl;
    passByPointer(&value);
    std::cout << "After call: " << value << std::endl;
    
    LCPP_SECTION("Template Procedure")
    std::cout << "findMaximum(10, 20): " << findMaximum(10, 20) << std::endl;
    std::cout << "findMaximum(3.14, 2.71): " << findMaximum(3.14, 2.71) << std::endl;
    std::cout << "findMaximum('apple', 'banana'): " 
              << findMaximum(std::string("apple"), std::string("banana")) << std::endl;
    
    LCPP_SECTION("Multiple Parameters")
    printPersonInfo("Alice", 25, true, 3.75);
    
    LCPP_SECTION("Multiple Return Values")
    double sum, product;
    calculateSumAndProduct(5.0, 3.0, sum, product);
    std::cout << "For 5.0 and 3.0: sum = " << sum << ", product = " << product << std::endl;
end_code

LCPP_MAIN("ProceduresDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Procedures with Parameters Example");
    
    demonstrateParameterPassing();
    
    Lotus::Procedures::printGoodbye("Procedures Example");
    
LCPP_MAIN_END
