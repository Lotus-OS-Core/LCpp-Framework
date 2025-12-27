/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 13: Math Library
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates creating a custom math namespace library
 * /// @dev Shows organized mathematical procedures in a non-global namespace
 */

#include "lcpp/lcpp.hpp"
#include <cmath>

/// @title Advanced Math Library
/// @author Lotus Framework Team
/// @notice A comprehensive library of mathematical procedures
/// @dev Organized as a non-global namespace for modularity
namespace MathLib {

/// @notice Calculates the absolute value
/// @dev Works for any comparable type
/// @tparam T Must support comparison operators
/// @param value The input value
/// @return The absolute value
template<typename T>
procedure(T, abs, T value)
begin_code
    return value >= 0 ? value : -value;
end_code

/// @notice Calculates the power of a number
/// @dev Uses exponentiation by squaring
/// @param base The base number
/// @param exponent The exponent
/// @return The result of base^exponent
procedure(double, power, double base, int exponent)
begin_code
    if (exponent == 0) return 1.0;
    if (exponent < 0) {
        return 1.0 / power(base, -exponent);
    }
    
    double result = 1.0;
    double current = base;
    int exp = exponent;
    
    while (exp > 0) {
        if (exp % 2 == 1) {
            result *= current;
        }
        current *= current;
        exp /= 2;
    }
    
    return result;
end_code

/// @notice Calculates the square root using Newton's method
/// @dev Iterative approximation
/// @param value The value to square root
/// @return The square root
procedure(double, sqrt, double value)
begin_code
    if (value < 0) return 0.0;
    if (value == 0) return 0.0;
    
    double guess = value / 2.0;
    for (int i = 0; i < 100; i++) {
        guess = (guess + value / guess) / 2.0;
    }
    return guess;
end_code

/// @notice Calculates the factorial of a number
/// @dev Iterative implementation
/// @param n The input number
/// @return n! (n factorial)
procedure(long long, factorial, int n)
begin_code
    if (n < 0) return 0;
    if (n <= 1) return 1;
    
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
end_code

/// @notice Calculates the nth Fibonacci number
/// @dev Uses iterative approach
/// @param n The position in the sequence (0-indexed)
/// @return The nth Fibonacci number
procedure(long long, fibonacci, int n)
begin_code
    if (n <= 0) return 0;
    if (n == 1) return 1;
    
    long long prev2 = 0;
    long long prev1 = 1;
    long long current = 0;
    
    for (int i = 2; i <= n; i++) {
        current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    
    return current;
end_code

/// @notice Checks if a number is prime
/// @dev Optimized checking up to sqrt(n)
/// @param n The number to check
/// @return True if prime
procedure(bool, isPrime, int n)
begin_code
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
end_code

/// @notice Calculates the greatest common divisor
/// @dev Uses Euclidean algorithm
/// @param a First number
/// @param b Second number
/// @return The GCD of a and b
procedure(int, gcd, int a, int b)
begin_code
    a = MathLib::abs(a);
    b = MathLib::abs(b);
    
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    
    return a;
end_code

/// @notice Calculates the least common multiple
/// @dev Uses GCD relationship
/// @param a First number
/// @param b Second number
/// @return The LCM of a and b
procedure(long long, lcm, int a, int b)
begin_code
    if (a == 0 || b == 0) return 0;
    return MathLib::abs(a) / gcd(a, b) * MathLib::abs(b);
end_code

/// @notice Calculates combinations (n choose k)
/// @dev Uses factorial relationship
/// @param n Total items
/// @param k Items to choose
/// @return The number of combinations
procedure(long long, combinations, int n, int k)
begin_code
    if (k < 0 || k > n) return 0;
    if (k == 0 || k == n) return 1;
    
    // Use the smaller k for efficiency
    k = std::min(k, n - k);
    
    long long result = 1;
    for (int i = 0; i < k; i++) {
        result = result * (n - i) / (i + 1);
    }
    
    return result;
end_code

/// @notice Calculates permutations (n P k)
/// @dev Arrangement counting
/// @param n Total items
/// @param k Items to arrange
/// @return The number of permutations
procedure(long long, permutations, int n, int k)
begin_code
    if (k < 0 || k > n) return 0;
    long long result = 1;
    for (int i = 0; i < k; i++) {
        result *= (n - i);
    }
    return result;
end_code

/// @notice Calculates the sum of first n natural numbers
/// @dev Arithmetic series formula
/// @param n The last number
/// @return The sum 1 + 2 + ... + n
procedure(long long, sumNatural, int n)
begin_code
    return static_cast<long long>(n) * (n + 1) / 2;
end_code

/// @notice Calculates the sum of squares
/// @dev Uses formula: n(n+1)(2n+1)/6
/// @param n The last number
/// @return The sum 1^2 + 2^2 + ... + n^2
procedure(long long, sumSquares, int n)
begin_code
    return static_cast<long long>(n) * (n + 1) * (2 * n + 1) / 6;
end_code

/// @notice Converts degrees to radians
/// @dev Standard conversion
/// @param degrees Angle in degrees
/// @return Angle in radians
procedure(double, degToRad, double degrees)
begin_code
    return degrees * M_PI / 180.0;
end_code

/// @notice Converts radians to degrees
/// @dev Standard conversion
/// @param radians Angle in radians
/// @return Angle in degrees
procedure(double, radToDeg, double radians)
begin_code
    return radians * 180.0 / M_PI;
end_code

} // namespace MathLib

/// @notice Demonstrates the MathLib namespace
procedure(void, demonstrateMathLib)
begin_code
    LCPP_SECTION("Basic Operations")
    std::cout << "abs(-42): " << MathLib::abs(-42) << std::endl;
    std::cout << "abs(3.14): " << MathLib::abs(3.14) << std::endl;
    
    std::cout << "power(2, 10): " << MathLib::power(2, 10) << std::endl;
    std::cout << "power(3, 4): " << MathLib::power(3, 4) << std::endl;
    std::cout << "power(2, -3): " << MathLib::power(2, -3) << std::endl;
    
    LCPP_SECTION("Root and Power")
    std::cout << "sqrt(16): " << MathLib::sqrt(16) << std::endl;
    std::cout << "sqrt(2): " << MathLib::sqrt(2) << std::endl;
    
    LCPP_SECTION("Number Theory")
    std::cout << "factorial(10): " << MathLib::factorial(10) << std::endl;
    std::cout << "factorial(20): " << MathLib::factorial(20) << std::endl;
    
    std::cout << "\nFibonacci sequence:" << std::endl;
    for (int i = 0; i <= 10; i++) {
        std::cout << "  F(" << i << ") = " << MathLib::fibonacci(i) << std::endl;
    }
    
    std::cout << "\nPrime check (1-20):" << std::endl;
    for (int i = 1; i <= 20; i++) {
        std::cout << "  " << i << ": " << (MathLib::isPrime(i) ? "prime" : "composite") << std::endl;
    }
    
    LCPP_SECTION("GCD and LCM")
    std::cout << "gcd(48, 18): " << MathLib::gcd(48, 18) << std::endl;
    std::cout << "gcd(100, 80): " << MathLib::gcd(100, 80) << std::endl;
    std::cout << "lcm(4, 6): " << MathLib::lcm(4, 6) << std::endl;
    std::cout << "lcm(12, 18): " << MathLib::lcm(12, 18) << std::endl;
    
    LCPP_SECTION("Combinations and Permutations")
    std::cout << "C(10, 3): " << MathLib::combinations(10, 3) << std::endl;
    std::cout << "C(10, 7): " << MathLib::combinations(10, 7) << std::endl;
    std::cout << "P(10, 3): " << MathLib::permutations(10, 3) << std::endl;
    std::cout << "P(10, 7): " << MathLib::permutations(10, 7) << std::endl;
    
    LCPP_SECTION("Series Sums")
    std::cout << "Sum of first 100 natural numbers: " << MathLib::sumNatural(100) << std::endl;
    std::cout << "Sum of squares (1^2 to 10^2): " << MathLib::sumSquares(10) << std::endl;
    
    LCPP_SECTION("Angle Conversion")
    std::cout << "180 degrees = " << MathLib::degToRad(180) << " radians" << std::endl;
    std::cout << "PI radians = " << MathLib::radToDeg(M_PI) << " degrees" << std::endl;
end_code

LCPP_MAIN("MathLibDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Math Library Example");
    
    demonstrateMathLib();
    
    Lotus::Procedures::printGoodbye("Math Library Example");
    
LCPP_MAIN_END
