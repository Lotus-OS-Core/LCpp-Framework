/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 07: Loops
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates various loop constructs in the LC++ framework
 * /// @dev Shows for, while, do-while, and range-based loops
 */

#include "lcpp/lcpp.hpp"

/// @notice Generates a sequence of numbers using a for loop
/// @dev Demonstrates classic for loop syntax
/// @param start The starting number
/// @param count Number of elements to generate
/// @return Vector containing the sequence
procedure(std::vector<int>, generateSequence, int start, int count)
begin_code
    std::vector<int> result;
    for (int i = 0; i < count; i++) {
        result.push_back(start + i);
    }
    return result;
end_code

/// @notice Calculates factorial using a loop
/// @dev Uses iterative approach instead of recursion
/// @param n The number to calculate factorial for
/// @return The factorial result
procedure(long long, calculateFactorial, int n)
begin_code
    if (n < 0) return 0;
    if (n <= 1) return 1;
    
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
end_code

/// @notice Reads input until a sentinel value is entered
/// @dev Demonstrates while loop with input validation
/// @param sentinel The value that stops the loop
/// @return Vector of all entered values
procedure(std::vector<int>, readUntilSentinel, int sentinel)
begin_code
    std::vector<int> values;
    std::cout << "  Enter numbers (enter " << sentinel << " to stop):" << std::endl;
    
    while (true) {
        int input;
        std::cout << "  > ";
        std::cin >> input;
        
        if (input == sentinel) {
            break;
        }
        values.push_back(input);
    }
    
    return values;
end_code

/// @notice Demonstrates do-while loop (runs at least once)
/// @dev Prompts user until a valid response is given
/// @return The valid response (1-3)
procedure(int, getValidChoice)
begin_code
    int choice;
    do {
        std::cout << "  Enter your choice (1-3): ";
        std::cin >> choice;
        if (choice < 1 || choice > 3) {
            std::cout << "  Invalid choice. Please try again." << std::endl;
        }
    } while (choice < 1 || choice > 3);
    
    return choice;
end_code

/// @notice Processes a collection using range-based for loop
/// @dev Demonstrates modern C++ iteration
/// @param items The vector of strings to process
/// @return The processed string
procedure(std::string, processItems, const std::vector<std::string>& items)
begin_code
    std::string result;
    int index = 0;
    
    for (const auto& item : items) {
        result += std::to_string(index) + ": " + item;
        index++;
        if (index < static_cast<int>(items.size())) {
            result += ", ";
        }
    }
    
    return result;
end_code

/// @notice Finds all prime numbers up to a limit
/// @dev Demonstrates nested loops
/// @param limit The upper bound (inclusive)
/// @return Vector of prime numbers
procedure(std::vector<int>, findPrimesUpTo, int limit)
begin_code
    std::vector<int> primes;
    
    if (limit < 2) return primes;
    
    for (int num = 2; num <= limit; num++) {
        bool isPrime = true;
        for (int i = 2; i * i <= num; i++) {
            if (num % i == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) {
            primes.push_back(num);
        }
    }
    
    return primes;
end_code

/// @notice Multiplies matrices using nested loops
/// @dev Demonstrates complex loop nesting
/// @param a First matrix
/// @param b Second matrix
/// @return Result matrix (a * b)
procedure(std::vector<std::vector<int>>, multiplyMatrices, 
          const std::vector<std::vector<int>>& a,
          const std::vector<std::vector<int>>& b)
begin_code
    int rowsA = a.size();
    int colsA = a[0].size();
    int colsB = b[0].size();
    
    std::vector<std::vector<int>> result(rowsA, std::vector<int>(colsB, 0));
    
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            for (int k = 0; k < colsA; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    
    return result;
end_code

/// @notice Demonstrates break and continue statements
/// @dev Shows loop control mechanisms
/// @param count Number of iterations
/// @return Sum of valid values (skips multiples of 3)
procedure(int, sumWithSkip, int count)
begin_code
    int sum = 0;
    for (int i = 1; i <= count; i++) {
        if (i % 3 == 0) {
            continue;  // Skip multiples of 3
        }
        if (i > 20) {
            break;  // Stop at 21
        }
        sum += i;
    }
    return sum;
end_code

/// @notice Main demonstration procedure
procedure(void, demonstrateLoops)
begin_code
    LCPP_SECTION("For Loop")
    auto seq = generateSequence(10, 5);
    std::cout << "Sequence(10, 5): ";
    for (int val : seq) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
    
    LCPP_SECTION("While Loop")
    std::cout << "5! = " << calculateFactorial(5) << std::endl;
    std::cout << "10! = " << calculateFactorial(10) << std::endl;
    
    LCPP_SECTION("Do-While Loop")
    std::cout << "Loop demonstration (simulated): ";
    int counter = 0;
    do {
        std::cout << "*";
        counter++;
    } while (counter < 10);
    std::cout << std::endl;
    
    LCPP_SECTION("Range-Based For Loop")
    std::vector<std::string> fruits = {"apple", "banana", "cherry", "date"};
    std::cout << "Fruits: " << processItems(fruits) << std::endl;
    
    LCPP_SECTION("Nested Loops (Prime Numbers)")
    auto primes = findPrimesUpTo(30);
    std::cout << "Primes up to 30: ";
    for (int p : primes) {
        std::cout << p << " ";
    }
    std::cout << std::endl;
    
    LCPP_SECTION("Matrix Multiplication")
    std::vector<std::vector<int>> A = {{1, 2}, {3, 4}};
    std::vector<std::vector<int>> B = {{5, 6}, {7, 8}};
    auto C = multiplyMatrices(A, B);
    std::cout << "Matrix A * B = {{" << C[0][0] << ", " << C[0][1] << "}, {" 
              << C[1][0] << ", " << C[1][1] << "}}" << std::endl;
    
    LCPP_SECTION("Break and Continue")
    std::cout << "sumWithSkip(25) = " << sumWithSkip(25) << std::endl;
    std::cout << "(Skips multiples of 3, stops at 21)" << std::endl;
end_code

LCPP_MAIN("LoopsDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Loops Example");
    
    demonstrateLoops();
    
    Lotus::Procedures::printGoodbye("Loops Example");
    
LCPP_MAIN_END
