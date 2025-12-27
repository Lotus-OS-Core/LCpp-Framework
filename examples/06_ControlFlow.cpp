/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 06: Control Flow
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates conditional logic within the LC++ framework
 * /// @dev Shows if/else, switch, and ternary operators in procedures
 */

#include "lcpp/lcpp.hpp"

/// @notice Determines the grade letter from a numeric score
/// @dev Uses nested if-else statements
/// @param score The numeric score (0-100)
/// @return The letter grade
procedure(char, getGradeLetter, int score)
begin_code
    if (score >= 90) {
        return 'A';
    } else if (score >= 80) {
        return 'B';
    } else if (score >= 70) {
        return 'C';
    } else if (score >= 60) {
        return 'D';
    } else {
        return 'F';
    }
end_code

/// @notice Categorizes age into life stages
/// @dev Uses else-if chain for multiple categories
/// @param age The person's age
/// @return The life stage description
procedure(std::string, getLifeStage, int age)
begin_code
    if (age < 0) {
        return "Invalid age";
    } else if (age <= 2) {
        return "Infant";
    } else if (age <= 12) {
        return "Child";
    } else if (age <= 19) {
        return "Teenager";
    } else if (age <= 39) {
        return "Young Adult";
    } else if (age <= 59) {
        return "Middle-Aged";
    } else {
        return "Senior";
    }
end_code

/// @notice Demonstrates switch statement for menu handling
/// @dev Shows how to handle menu selections
/// @param choice The menu choice (1-4)
/// @return Description of the selected option
procedure(std::string, handleMenuChoice, int choice)
begin_code
    switch (choice) {
        case 1:
            return "Option 1: View Profile";
        case 2:
            return "Option 2: Edit Settings";
        case 3:
            return "Option 3: View Reports";
        case 4:
            return "Option 4: Exit";
        default:
            return "Invalid choice. Please select 1-4.";
    }
end_code

/// @notice Demonstrates ternary operator usage
/// @dev Compact conditional for simple cases
/// @param value The input value
/// @return "Positive" if >= 0, "Negative" otherwise
procedure(std::string, checkSign, int value)
begin_code
    return (value >= 0) ? "Non-Negative" : "Negative";
end_code

/// @notice Determines if a year is a leap year
/// @dev Complex conditional logic
/// @param year The year to check
/// @return True if leap year, false otherwise
procedure(bool, isLeapYear, int year)
begin_code
    if (year % 400 == 0) {
        return true;
    } else if (year % 100 == 0) {
        return false;
    } else if (year % 4 == 0) {
        return true;
    } else {
        return false;
    }
end_code

/// @notice Calculates shipping cost based on weight and distance
/// @dev Multiple conditions affecting price
/// @param weightOz Weight in ounces
/// @param distanceMiles Distance in miles
/// @return The shipping cost in dollars
procedure(double, calculateShipping, double weightOz, double distanceMiles)
begin_code
    double baseRate = 5.00;
    double weightSurcharge = 0.0;
    double distanceSurcharge = 0.0;
    
    // Weight-based surcharge
    if (weightOz > 0 && weightOz <= 8) {
        weightSurcharge = 0.00;
    } else if (weightOz <= 16) {
        weightSurcharge = 2.50;
    } else if (weightOz <= 32) {
        weightSurcharge = 5.00;
    } else {
        weightSurcharge = 10.00;
    }
    
    // Distance-based surcharge
    if (distanceMiles < 100) {
        distanceSurcharge = 0.00;
    } else if (distanceMiles < 500) {
        distanceSurcharge = 3.00;
    } else if (distanceMiles < 1000) {
        distanceSurcharge = 5.00;
    } else {
        distanceSurcharge = 10.00;
    }
    
    return baseRate + weightSurcharge + distanceSurcharge;
end_code

/// @notice Demonstrates nested conditionals
/// @dev Shows how to handle complex validation
/// @param username The username to validate
/// @param password The password to validate
/// @return Validation result message
procedure(std::string, validateCredentials, const std::string& username, 
          const std::string& password)
begin_code
    if (username.empty()) {
        return "Username cannot be empty";
    }
    
    if (username.length() < 3) {
        return "Username must be at least 3 characters";
    }
    
    if (password.empty()) {
        return "Password cannot be empty";
    }
    
    if (password.length() < 8) {
        return "Password must be at least 8 characters";
    }
    
    // Check for at least one digit in password
    bool hasDigit = false;
    for (char c : password) {
        if (std::isdigit(c)) {
            hasDigit = true;
            break;
        }
    }
    
    if (!hasDigit) {
        return "Password must contain at least one digit";
    }
    
    return "Credentials valid";
end_code

/// @notice Main demonstration procedure
procedure(void, demonstrateControlFlow)
begin_code
    LCPP_SECTION("If-Else Statements")
    for (int score : {95, 82, 73, 65, 45}) {
        std::cout << "Score " << score << " = Grade " << getGradeLetter(score) << std::endl;
    }
    
    LCPP_SECTION("Else-If Chains")
    for (int age : {1, 10, 15, 25, 45, 70}) {
        std::cout << "Age " << age << " = " << getLifeStage(age) << std::endl;
    }
    
    LCPP_SECTION("Switch Statement")
    for (int choice : {1, 2, 3, 4, 5}) {
        std::cout << "Choice " << choice << ": " << handleMenuChoice(choice) << std::endl;
    }
    
    LCPP_SECTION("Ternary Operator")
    for (int value : {-5, 0, 5}) {
        std::cout << value << " is " << checkSign(value) << std::endl;
    }
    
    LCPP_SECTION("Complex Conditionals")
    std::cout << "2020 is leap year: " << (isLeapYear(2020) ? "true" : "false") << std::endl;
    std::cout << "2021 is leap year: " << (isLeapYear(2021) ? "true" : "false") << std::endl;
    std::cout << "1900 is leap year: " << (isLeapYear(1900) ? "true" : "false") << std::endl;
    std::cout << "2000 is leap year: " << (isLeapYear(2000) ? "true" : "false") << std::endl;
    
    LCPP_SECTION("Multiple Conditionals")
    std::cout << "Shipping (16oz, 50mi): $" << calculateShipping(16, 50) << std::endl;
    std::cout << "Shipping (32oz, 600mi): $" << calculateShipping(32, 600) << std::endl;
    std::cout << "Shipping (64oz, 1500mi): $" << calculateShipping(64, 1500) << std::endl;
    
    LCPP_SECTION("Nested Conditionals")
    std::cout << validateCredentials("john", "password123") << std::endl;
    std::cout << validateCredentials("jo", "password123") << std::endl;
    std::cout << validateCredentials("johnny", "password") << std::endl;
    std::cout << validateCredentials("johnny", "pass1234") << std::endl;
end_code

LCPP_MAIN("ControlFlowDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Control Flow Example");
    
    demonstrateControlFlow();
    
    Lotus::Procedures::printGoodbye("Control Flow Example");
    
LCPP_MAIN_END
