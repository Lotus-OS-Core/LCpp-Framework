/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 02: Variable Platform
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates the LC++ variable platform with Mutable, Immutable, and Constant types
 * /// @dev Shows the different variable semantics and when to use each type
 */

#include "lcpp/lcpp.hpp"

/// @notice Demonstrates Mutable variable usage
/// @dev Mutable variables can be freely modified after initialization
procedure(void, demonstrateMutable)
begin_code
    LCPP_SECTION("Mutable Variables")
    
    // Mutable: Can be changed freely
    Lotus::Variable::Mutable<int> counter(0);
    std::cout << "Initial counter: " << counter.get() << std::endl;
    
    counter.set(10);
    std::cout << "After set(10): " << counter.get() << std::endl;
    
    counter += 5;
    std::cout << "After += 5: " << counter.get() << std::endl;
    
    // Using modify to apply transformations
    counter.modify([](int& val) { val *= 2; });
    std::cout << "After modify(*=2): " << counter.get() << std::endl;
    
    // Accessing reference for advanced manipulation
    counter.ref() = 100;
    std::cout << "After ref() = 100: " << counter.get() << std::endl;
end_code

/// @notice Demonstrates Immutable variable usage
/// @dev Immutable variables cannot be modified after initialization
procedure(void, demonstrateImmutable)
begin_code
    LCPP_SECTION("Immutable Variables")
    
    // Immutable: Set once, read many times
    Lotus::Variable::Immutable<double> pi(3.14159);
    std::cout << "PI value: " << pi.get() << std::endl;
    
    // Type conversion
    float piFloat = pi.as<float>();
    std::cout << "PI as float: " << piFloat << std::endl;
    
    // Comparison
    Lotus::Variable::Immutable<int> fortyTwo(42);
    Lotus::Variable::Immutable<int> alsoFortyTwo(42);
    std::cout << "fortyTwo == alsoFortyTwo: " 
              << (fortyTwo == alsoFortyTwo ? "true" : "false") << std::endl;
    
    // fortyTwo.set(10);  // This would be a compile error!
    std::cout << "Immutable variables cannot be modified after initialization." << std::endl;
end_code

/// @notice Demonstrates Constant variable usage
/// @dev Constants are compile-time constants with known values
procedure(void, demonstrateConstant)
begin_code
    LCPP_SECTION("Constant Variables")
    
    // Constant: Compile-time constant
    Lotus::Variable::Constant<int, 100> HUNDRED;
    std::cout << "Constant value: " << HUNDRED.value << std::endl;
    std::cout << "Constant get(): " << HUNDRED.get() << std::endl;
    
    // Use in template contexts
    int array[HUNDRED.value];
    std::cout << "Array size (from constant): " << LCPP_ARRAY_SIZE(array) << std::endl;
    
    // Constants are constexpr
    constexpr int sum = HUNDRED.value + 50;
    std::cout << "Compile-time sum: " << sum << std::endl;
    
    // HUNDRED.value = 50;  // This would be a compile error!
    std::cout << "Constants cannot be modified at compile time." << std::endl;
end_code

/// @notice Demonstrates type aliases
/// @dev Shows convenient type aliases for the variable platform
procedure(void, demonstrateTypeAliases)
begin_code
    LCPP_SECTION("Type Aliases")
    
    // Using convenient aliases
    Var<int> quickMutable(42);
    std::cout << "Var<int> (alias for Mutable): " << quickMutable.get() << std::endl;
    
    // Constants with aliases
    Const<int> MAX_SIZE(1000);
    std::cout << "Const<int> (alias for Constant): " << MAX_SIZE.get() << std::endl;
    
    std::cout << "Type aliases make code more concise." << std::endl;
end_code

LCPP_MAIN("VariablesDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Variables Example");
    
    demonstrateMutable();
    demonstrateImmutable();
    demonstrateConstant();
    demonstrateTypeAliases();
    
    Lotus::Procedures::printGoodbye("Variables Example");
    
LCPP_MAIN_END
