/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 17: Timing Decorator
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates performance measurement with decorators
 * /// @dev Shows how to measure execution time of procedures
 */

#include "lcpp/lcpp.hpp"

/// @notice A simple sorting procedure
/// @dev Uses std::sort for efficiency
/// @param data The vector to sort
/// @return Reference to sorted vector
procedure(std::vector<int>&, quickSort, std::vector<int>& data)
begin_code
    std::sort(data.begin(), data.end());
    return data;
end_code

/// @notice Generates random numbers
/// @dev Uses random number generation
/// @param count Number of values to generate
/// @param maxValue Maximum value
/// @return Vector of random numbers
procedure(std::vector<int>, generateRandom, int count, int maxValue)
begin_code
    std::vector<int> result;
    result.reserve(count);
    
    // Simple pseudo-random generator
    unsigned int seed = 12345;
    for (int i = 0; i < count; i++) {
        seed = seed * 1103515245 + 12345;
        int value = static_cast<int>((seed / 65536) % maxValue);
        result.push_back(value);
    }
    
    return result;
end_code

/// @notice Performs a linear search
/// @dev O(n) search algorithm
/// @param data The data to search
/// @param target The value to find
/// @return Index of target or -1 if not found
procedure(int, linearSearch, const std::vector<int>& data, int target)
begin_code
    for (size_t i = 0; i < data.size(); i++) {
        if (data[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
end_code

/// @notice Performs a binary search
/// @dev O(log n) search algorithm (data must be sorted)
/// @param data The sorted data to search
/// @param target The value to find
/// @return Index of target or -1 if not found
procedure(int, binarySearch, const std::vector<int>& data, int target)
begin_code
    int left = 0;
    int right = static_cast<int>(data.size()) - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (data[mid] == target) {
            return mid;
        } else if (data[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;
end_code

/// @notice Calculates Fibonacci number iteratively
/// @dev O(n) time complexity
/// @param n The position
/// @return The nth Fibonacci number
procedure(long long, fibonacciIterative, int n)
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

/// @notice Calculates Fibonacci number recursively (slow)
/// @dev O(2^n) time complexity
/// @param n The position
/// @return The nth Fibonacci number
function(long long, fibonacciRecursive, int n)
begin_code
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
end_code

/// @notice Simulates a computationally intensive task
/// @dev Busy work simulation
/// @param iterations Number of iterations
/// @return The number of operations performed
procedure(long long, intensiveTask, int iterations)
begin_code
    long long result = 0;
    for (int i = 0; i < iterations; i++) {
        result += std::sqrt(static_cast<double>(i + 1));
        result -= std::log(static_cast<double>(i + 1));
    }
    return result;
end_code

/// @notice Creates a timed version of a task
/// @dev Wraps the task with timing decorator
/// @param name The task name
/// @param task The task to time
/// @return The timed task function
std::function<void()> createTimedTask(const std::string& name, 
                                       std::function<void()> task)
begin_code
    return Lotus::make_timed(task, name);
end_code

/// @notice Creates a timed version of a function that returns a value
/// @dev Wraps the function with timing decorator
/// @tparam T The return type
/// @param name The task name
/// @param task The task to time
/// @return The timed task function
template<typename T>
std::function<T()> createTimedFunction(const std::string& name,
                                        std::function<T()> task)
begin_code
    return Lotus::make_timed(task, name);
end_code

/// @notice Demonstrates timing decorators
procedure(void, demonstrateTiming)
begin_code
    LCPP_SECTION("Sorting Performance")
    
    auto generateTask = [&]() {
        std::vector<int> data = generateRandom(10000, 1000000);
        quickSort(data);
    };
    
    auto timedGenerate = createTimedTask("Generate and Sort 10000 items", generateTask);
    timedGenerate();
    
    LCPP_SECTION("Search Comparison")
    
    std::vector<int> sortedData = generateRandom(10000, 100000);
    quickSort(sortedData);
    
    // Time linear search
    int target = sortedData[5000];
    auto linearSearchTask = [&]() {
        return linearSearch(sortedData, target);
    };
    
    auto timedLinear = createTimedFunction<int>("Linear Search", linearSearchTask);
    int linearResult = timedLinear();
    std::cout << "  Found at index: " << linearResult << std::endl;
    
    // Time binary search
    auto binarySearchTask = [&]() {
        return binarySearch(sortedData, target);
    };
    
    auto timedBinary = createTimedFunction<int>("Binary Search", binarySearchTask);
    int binaryResult = timedBinary();
    std::cout << "  Found at index: " << binaryResult << std::endl;
    
    LCPP_SECTION("Fibonacci Comparison")
    
    // Iterative (fast)
    auto fibIterTask = [&]() {
        return fibonacciIterative(30);
    };
    
    auto timedFibIter = createTimedFunction<long long>("Fibonacci Iterative (n=30)", fibIterTask);
    long long fibIterResult = timedFibIter();
    std::cout << "  F(30) = " << fibIterResult << std::endl;
    
    // Recursive (slow)
    auto fibRecTask = [&]() {
        return fibonacciRecursive(30);
    };
    
    auto timedFibRec = createTimedFunction<long long>("Fibonacci Recursive (n=30)", fibRecTask);
    long long fibRecResult = timedFibRec();
    std::cout << "  F(30) = " << fibRecResult << std::endl;
    
    LCPP_SECTION("Intensive Task")
    
    auto intensiveTask1 = createTimedFunction<long long>("Intensive Task (100000 iter)", 
        [&]() { return intensiveTask(100000); });
    intensiveTask1();
    
    auto intensiveTask2 = createTimedFunction<long long>("Intensive Task (500000 iter)",
        [&]() { return intensiveTask(500000); });
    intensiveTask2();
    
    LCPP_SECTION("Combined Timing")
    
    auto combinedTask = [&]() {
        std::cout << "    [Combined] Phase 1: Generating data..." << std::endl;
        std::vector<int> data = generateRandom(5000, 100000);
        
        std::cout << "    [Combined] Phase 2: Sorting..." << std::endl;
        quickSort(data);
        
        std::cout << "    [Combined] Phase 3: Searching..." << std::endl;
        if (!data.empty()) {
            linearSearch(data, data[0]);
        }
        
        std::cout << "    [Combined] Phase 4: Complete!" << std::endl;
    };
    
    auto timedCombined = createTimedTask("Combined Multi-phase Task", combinedTask);
    timedCombined();
end_code

LCPP_MAIN("TimingDecoratorDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Timing Decorator Example");
    
    demonstrateTiming();
    
    Lotus::Procedures::printGoodbye("Timing Decorator Example");
    
LCPP_MAIN_END
