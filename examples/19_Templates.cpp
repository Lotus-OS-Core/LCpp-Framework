/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 19: Templates
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates generic programming with templates
 * /// @dev Shows template procedures and type-independent algorithms
 */

#include "lcpp/lcpp.hpp"

/// @title Generic Algorithms Library
/// @author Lotus Framework Team
/// @notice Template-based generic algorithms
namespace GenericAlgorithms {

/// @notice Swaps two values
/// @dev Works with any type
/// @tparam T The type of the values
/// @param a Reference to first value
/// @param b Reference to second value
template<typename T>
procedure(void, swap, T& a, T& b)
begin_code
    T temp = a;
    a = b;
    b = temp;
end_code

/// @notice Finds the maximum of two values
/// @dev Uses comparison operator
/// @tparam T The type of the values
/// @param a First value
/// @param b Second value
/// @return The maximum value
template<typename T>
procedure(T, max, const T& a, const T& b)
begin_code
    return (a > b) ? a : b;
end_code

/// @notice Finds the minimum of two values
/// @dev Uses comparison operator
/// @tparam T The type of the values
/// @param a First value
/// @param b Second value
/// @return The minimum value
template<typename T>
procedure(T, min, const T& a, const T& b)
begin_code
    return (a < b) ? a : b;
end_code

/// @notice Clamps a value between min and max
/// @dev Returns the bounded value
/// @tparam T The type of the values
/// @param value The value to clamp
/// @param minValue The minimum bound
/// @param maxValue The maximum bound
/// @return The clamped value
template<typename T>
procedure(T, clamp, T value, T minValue, T maxValue)
begin_code
    if (value < minValue) return minValue;
    if (value > maxValue) return maxValue;
    return value;
end_code

/// @notice Counts occurrences of a value in a container
/// @dev Uses equality operator
/// @tparam Container The container type
/// @tparam T The value type
/// @param container The container to search
/// @param value The value to count
/// @return The count of occurrences
template<typename Container, typename T>
procedure(size_t, count, const Container& container, const T& value)
begin_code
    size_t count_val = 0;
    for (const auto& item : container) {
        if (item == value) {
            count_val++;
        }
    }
    return count_val;
end_code

/// @notice Finds the index of a value in a container
/// @dev Returns size_type::npos if not found
/// @tparam Container The container type
/// @tparam T The value type
/// @param container The container to search
/// @param value The value to find
/// @return The index or npos
template<typename Container, typename T>
procedure(size_t, findIndex, const Container& container, const T& value)
begin_code
    for (size_t i = 0; i < container.size(); i++) {
        if (container[i] == value) {
            return i;
        }
    }
    return Container::npos;
end_code

/// @notice Checks if all elements satisfy a predicate
/// @dev Uses the predicate function
/// @tparam Container The container type
/// @tparam Predicate The predicate type
/// @param container The container to check
/// @param predicate The condition function
/// @return True if all satisfy the predicate
template<typename Container, typename Predicate>
procedure(bool, allOf, const Container& container, Predicate predicate)
begin_code
    for (const auto& item : container) {
        if (!predicate(item)) {
            return false;
        }
    }
    return true;
end_code

/// @notice Checks if any element satisfies a predicate
/// @dev Uses the predicate function
/// @tparam Container The container type
/// @tparam Predicate The predicate type
/// @param container The container to check
/// @param predicate The condition function
/// @return True if any satisfy the predicate
template<typename Container, typename Predicate>
procedure(bool, anyOf, const Container& container, Predicate predicate)
begin_code
    for (const auto& item : container) {
        if (predicate(item)) {
            return true;
        }
    }
    return false;
end_code

/// @notice Transforms all elements
/// @dev Applies the transformation function
/// @tparam Container The container type
/// @tparam Transformer The transformer type
/// @param container The source container
/// @param transformer The transformation function
/// @return Vector of transformed values
template<typename T, typename Transformer>
procedure(std::vector<T>, transform, const std::vector<T>& container, Transformer transformer)
begin_code
    std::vector<T> result;
    result.reserve(container.size());
    for (const auto& item : container) {
        result.push_back(transformer(item));
    }
    return result;
end_code

/// @notice Filters elements by a predicate
/// @dev Creates a new container with matching elements
/// @tparam T The element type
/// @tparam Predicate The predicate type
/// @param container The source container
/// @param predicate The filter function
/// @return Vector of filtered elements
template<typename T, typename Predicate>
procedure(std::vector<T>, filter, const std::vector<T>& container, Predicate predicate)
begin_code
    std::vector<T> result;
    for (const auto& item : container) {
        if (predicate(item)) {
            result.push_back(item);
        }
    }
    return result;
end_code

/// @notice Accumulates values using a binary operation
/// @dev Fold/reduce operation
/// @tparam T The element type
/// @tparam BinaryOp The operation type
/// @param container The container to accumulate
/// @param initial The initial value
/// @param op The binary operation
/// @return The accumulated result
template<typename T, typename BinaryOp>
procedure(T, accumulate, const std::vector<T>& container, T initial, BinaryOp op)
begin_code
    for (const auto& item : container) {
        initial = op(initial, item);
    }
    return initial;
end_code

/// @notice Zips two containers into pairs
/// @dev Creates pairs from corresponding elements
/// @tparam T1 First element type
/// @tparam T2 Second element type
/// @param container1 First container
/// @param container2 Second container
/// @return Vector of pairs
template<typename T1, typename T2>
procedure(std::vector<std::pair<T1, T2>>, zip, 
          const std::vector<T1>& container1, 
          const std::vector<T2>& container2)
begin_code
    std::vector<std::pair<T1, T2>> result;
    size_t minSize = std::min(container1.size(), container2.size());
    result.reserve(minSize);
    
    for (size_t i = 0; i < minSize; i++) {
        result.emplace_back(container1[i], container2[i]);
    }
    
    return result;
end_code

/// @notice Unzits pairs back into separate containers
/// @dev Inverse of zip
/// @tparam T1 First element type
/// @tparam T2 Second element type
/// @param pairs The vector of pairs
/// @param container1 Reference to first output container
/// @param container2 Reference to second output container
template<typename T1, typename T2>
procedure(void, unzip, const std::vector<std::pair<T1, T2>>& pairs,
          std::vector<T1>& container1, std::vector<T2>& container2)
begin_code
    container1.clear();
    container2.clear();
    container1.reserve(pairs.size());
    container2.reserve(pairs.size());
    
    for (const auto& p : pairs) {
        container1.push_back(p.first);
        container2.push_back(p.second);
    }
end_code

} // namespace GenericAlgorithms

/// @notice Demonstrates template usage
procedure(void, demonstrateTemplates)
begin_code
    LCPP_SECTION("Basic Template Operations")
    
    int a = 5, b = 10;
    std::cout << "Before swap: a=" << a << ", b=" << b << std::endl;
    GenericAlgorithms::swap(a, b);
    std::cout << "After swap: a=" << a << ", b=" << b << std::endl;
    
    double x = 3.14, y = 2.71;
    std::cout << "max(3.14, 2.71) = " << GenericAlgorithms::max(x, y) << std::endl;
    std::cout << "min(3.14, 2.71) = " << GenericAlgorithms::min(x, y) << std::endl;
    
    std::cout << "clamp(15, 0, 10) = " << GenericAlgorithms::clamp(15, 0, 10) << std::endl;
    std::cout << "clamp(-5, 0, 10) = " << GenericAlgorithms::clamp(-5, 0, 10) << std::endl;
    std::cout << "clamp(5, 0, 10) = " << GenericAlgorithms::clamp(5, 0, 10) << std::endl;
    
    LCPP_SECTION("Container Operations")
    
    std::vector<int> numbers = {1, 2, 3, 2, 4, 2, 5, 2};
    std::cout << "Count of 2 in {1,2,3,2,4,2,5,2}: " 
              << GenericAlgorithms::count(numbers, 2) << std::endl;
    
    std::cout << "Index of 4: " << GenericAlgorithms::findIndex(numbers, 4) << std::endl;
    std::cout << "Index of 99: " << GenericAlgorithms::findIndex(numbers, 99) << std::endl;
    
    LCPP_SECTION("Predicate Operations")
    
    std::vector<int> values = {1, 3, 5, 7, 9, 2, 4, 6};
    
    bool allOdd = GenericAlgorithms::allOf(values, [](int n) { return n % 2 == 1; });
    std::cout << "All values odd: " << (allOdd ? "true" : "false") << std::endl;
    
    bool anyEven = GenericAlgorithms::anyOf(values, [](int n) { return n % 2 == 0; });
    std::cout << "Any values even: " << (anyEven ? "true" : "false") << std::endl;
    
    LCPP_SECTION("Transform and Filter")
    
    auto doubled = GenericAlgorithms::transform<int>(
        values, [](int n) { return n * 2; });
    std::cout << "Doubled: { ";
    for (int v : doubled) std::cout << v << " ";
    std::cout << "}" << std::endl;
    
    auto evens = GenericAlgorithms::filter<int>(
        values, [](int n) { return n % 2 == 0; });
    std::cout << "Evens: { ";
    for (int v : evens) std::cout << v << " ";
    std::cout << "}" << std::endl;
    
    LCPP_SECTION("Accumulate")
    
    int sum = GenericAlgorithms::accumulate<int>(
        values, 0, [](int a, int b) { return a + b; });
    std::cout << "Sum: " << sum << std::endl;
    
    int product = GenericAlgorithms::accumulate<int>(
        values, 1, [](int a, int b) { return a * b; });
    std::cout << "Product (truncated): " << product << std::endl;
    
    LCPP_SECTION("Zip and Unzip")
    
    std::vector<std::string> names = {"Alice", "Bob", "Charlie"};
    std::vector<int> ages = {25, 30, 35};
    
    auto zipped = GenericAlgorithms::zip(names, ages);
    std::cout << "Zipped pairs:" << std::endl;
    for (const auto& p : zipped) {
        std::cout << "  (" << p.first << ", " << p.second << ")" << std::endl;
    }
    
    std::vector<std::string> unzippedNames;
    std::vector<int> unzippedAges;
    GenericAlgorithms::unzip(zipped, unzippedNames, unzippedAges);
    
    std::cout << "Unzipped names: { ";
    for (const auto& n : unzippedNames) std::cout << n << " ";
    std::cout << "}" << std::endl;
    
    std::cout << "Unzipped ages: { ";
    for (int a : unzippedAges) std::cout << a << " ";
    std::cout << "}" << std::endl;
    
    LCPP_SECTION("Type Flexibility")
    
    // Works with different types
    std::vector<std::string> words = {"hello", "world", "template"};
    
    auto upperWords = GenericAlgorithms::transform<std::string>(
        words, [](const std::string& s) { 
            std::string r = s;
            std::transform(r.begin(), r.end(), r.begin(), ::toupper);
            return r;
        });
    
    std::cout << "Uppercase words: { ";
    for (const auto& w : upperWords) std::cout << w << " ";
    std::cout << "}" << std::endl;
end_code

LCPP_MAIN("TemplatesDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Templates Example");
    
    demonstrateTemplates();
    
    Lotus::Procedures::printGoodbye("Templates Example");
    
LCPP_MAIN_END
