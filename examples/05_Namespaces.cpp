/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 05: Namespaces
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates creating non-global libraries using namespaces
 * /// @dev Shows namespace organization and scope management
 */

#include "lcpp/lcpp.hpp"

/// @title String Utilities Library
/// @author Lotus Framework Team
/// @notice A collection of string manipulation procedures
/// @dev Non-global library for string operations
namespace StringUtils {

/// @notice Removes leading and trailing whitespace
/// @dev Uses standard library find_first_not_of and find_last_not_of
/// @param str The input string
/// @return The trimmed string
procedure(std::string, trim, const std::string& str)
begin_code
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
end_code

/// @notice Checks if a string starts with a prefix
/// @dev Case-sensitive comparison
/// @param str The string to check
/// @param prefix The prefix to look for
/// @return True if str starts with prefix
procedure(bool, startsWith, const std::string& str, const std::string& prefix)
begin_code
    if (prefix.length() > str.length()) return false;
    return str.compare(0, prefix.length(), prefix) == 0;
end_code

/// @notice Checks if a string ends with a suffix
/// @dev Case-sensitive comparison
/// @param str The string to check
/// @param suffix The suffix to look for
/// @return True if str ends with suffix
procedure(bool, endsWith, const std::string& str, const std::string& suffix)
begin_code
    if (suffix.length() > str.length()) return false;
    return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
end_code

/// @notice Repeats a string n times
/// @dev Concatenates the string with itself
/// @param str The string to repeat
/// @param count Number of times to repeat
/// @return The repeated string
procedure(std::string, repeat, const std::string& str, int count)
begin_code
    std::string result;
    for (int i = 0; i < count; i++) {
        result += str;
    }
    return result;
end_code

} // namespace StringUtils

/// @title Number Utilities Library
/// @author Lotus Framework Team
/// @notice A collection of number manipulation procedures
/// @dev Non-global library for numeric operations
namespace NumberUtils {

/// @notice Checks if a number is even
/// @dev Uses modulo operator
/// @param n The number to check
/// @return True if n is even
procedure(bool, isEven, int n)
begin_code
    return n % 2 == 0;
end_code

/// @notice Checks if a number is odd
/// @dev Uses modulo operator
/// @param n The number to check
/// @return True if n is odd
procedure(bool, isOdd, int n)
begin_code
    return n % 2 != 0;
end_code

/// @notice Clamps a value between min and max
/// @dev Returns the bounded value
/// @tparam T Must support comparison operators
/// @param value The value to clamp
/// @param min The minimum allowed value
/// @param max The maximum allowed value
/// @return The clamped value
template<typename T>
procedure(T, clamp, T value, T min, T max)
begin_code
    if (value < min) return min;
    if (value > max) return max;
    return value;
end_code

/// @notice Calculates the sum of a range of numbers
/// @dev Uses arithmetic series formula
/// @param start The starting number (inclusive)
/// @param end The ending number (inclusive)
/// @return The sum of all numbers in the range
procedure(long long, sumRange, int start, int end)
begin_code
    if (start > end) {
        int temp = start;
        start = end;
        end = temp;
    }
    long long count = end - start + 1;
    return count * (start + end) / 2;
end_code

} // namespace NumberUtils

/// @title Data Processing Library
/// @author Lotus Framework Team
/// @notice A collection of data processing procedures
/// @dev Non-global library for data operations
namespace DataProcessing {

/// @notice Calculates the average of a vector of numbers
/// @dev Returns double precision average
/// @param data The vector of numbers
/// @return The average value
procedure(double, calculateAverage, const std::vector<double>& data)
begin_code
    if (data.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& val : data) {
        sum += val;
    }
    return sum / data.size();
end_code

/// @notice Finds the mode (most frequent value) in a vector
/// @dev Uses a map to count occurrences
/// @param data The vector of values
/// @return The most frequent value
procedure(int, findMode, const std::vector<int>& data)
begin_code
    if (data.empty()) return 0;
    std::map<int, int> counts;
    int maxCount = 0;
    int mode = data[0];
    for (int val : data) {
        counts[val]++;
        if (counts[val] > maxCount) {
            maxCount = counts[val];
            mode = val;
        }
    }
    return mode;
end_code

} // namespace DataProcessing

/// @notice Demonstrates using namespace utilities
procedure(void, demonstrateNamespaceScope)
begin_code
    LCPP_SECTION("Using Namespace Scope Guard")
    
    std::cout << "Using begin_namespace and end_namespace macros:" << std::endl;
    
    begin_namespace(DemoScope)
        std::cout << "  Inside DemoScope namespace" << std::endl;
        int localVar = 42;
        std::cout << "  Local variable: " << localVar << std::endl;
    end_namespace
    
    std::cout << "Exited DemoScope namespace" << std::endl;
    
    begin_namespace(AnotherScope)
        std::cout << "  Inside AnotherScope namespace" << std::endl;
        std::cout << "  Different scope, different variables" << std::endl;
    end_namespace
end_code

LCPP_MAIN("NamespacesDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Namespaces Example");
    
    LCPP_SECTION("StringUtils Library")
    std::cout << "trim('  hello world  '): '" << StringUtils::trim("  hello world  ") << "'" << std::endl;
    std::cout << "startsWith('HelloWorld', 'Hello'): " 
              << (StringUtils::startsWith("HelloWorld", "Hello") ? "true" : "false") << std::endl;
    std::cout << "endsWith('HelloWorld', 'World'): " 
              << (StringUtils::endsWith("HelloWorld", "World") ? "true" : "false") << std::endl;
    std::cout << "repeat('abc', 3): '" << StringUtils::repeat("abc", 3) << "'" << std::endl;
    
    LCPP_SECTION("NumberUtils Library")
    std::cout << "isEven(10): " << (NumberUtils::isEven(10) ? "true" : "false") << std::endl;
    std::cout << "isOdd(7): " << (NumberUtils::isOdd(7) ? "true" : "false") << std::endl;
    std::cout << "clamp(15, 0, 10): " << NumberUtils::clamp(15, 0, 10) << std::endl;
    std::cout << "sumRange(1, 100): " << NumberUtils::sumRange(1, 100) << std::endl;
    
    LCPP_SECTION("DataProcessing Library")
    std::vector<double> values = {1.0, 2.0, 3.0, 4.0, 5.0};
    std::cout << "calculateAverage({1,2,3,4,5}): " << DataProcessing::calculateAverage(values) << std::endl;
    
    std::vector<int> data = {1, 2, 2, 3, 3, 3, 4};
    std::cout << "findMode({1,2,2,3,3,3,4}): " << DataProcessing::findMode(data) << std::endl;
    
    demonstrateNamespaceScope();
    
    Lotus::Procedures::printGoodbye("Namespaces Example");
    
LCPP_MAIN_END
