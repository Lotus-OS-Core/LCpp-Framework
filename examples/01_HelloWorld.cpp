/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 01: Hello World
 * /// @author Lotus Framework Team
 * /// @notice Your first LC++ program demonstrating basic structure
 * /// @dev Simple introduction to the LC++ framework structure
 */

#include "lcpp/lcpp.hpp"

/// @notice Prints a personalized greeting
/// @param name The name to greet
procedure(void, greetUser, const std::string& name)
begin_code
    std::cout << "Hello, " << name << "! Welcome to LC++." << std::endl;
end_code

/// @notice Demonstrates basic output
procedure(void, demonstrateOutput)
begin_code
    std::cout << "This is LC++ Framework v0.7.43" << std::endl;
    std::cout << "Procedures make C++ more readable!" << std::endl;
end_code

LCPP_MAIN("HelloWorld", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("HelloWorld Example");
    
    LCPP_SECTION("Basic Output")
    demonstrateOutput();
    
    LCPP_SECTION("Procedure Call")
    greetUser("Developer");
    
    LCPP_SECTION("Framework Procedure")
    Lotus::Procedures::printGoodbye("HelloWorld Example");
    
LCPP_MAIN_END
