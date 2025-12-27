/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 08: Basic Decorators
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates the decorator pattern for adding behavior to functions
 * /// @dev Shows logging, timing, and validation decorators
 */

#include "lcpp/lcpp.hpp"

/// @notice A simple calculation procedure
/// @dev No decorators applied - baseline for comparison
/// @param x The input value
/// @return The result of calculation
procedure(int, calculateBasic, int x)
begin_code
    int result = x * x + x * 2 + 1;
    std::cout << "    [calculateBasic] Computed: " << result << std::endl;
    return result;
end_code

/// @notice Creates a logged version of a function
/// @dev Uses make_logged factory function
/// @param func The function to decorate
/// @param name The name for logging
/// @return Logged function wrapper
template<typename T>
std::function<T()> createLoggedFunction(std::function<T()> func, const std::string& name)
begin_code
    return Lotus::make_logged(func, name);
end_code

/// @notice Demonstrates basic logging decorator
procedure(void, demonstrateLoggingDecorator)
begin_code
    LCPP_SECTION("Logging Decorator")
    
    // Create a simple computation
    std::function<int()> computeTask = []() {
        std::cout << "      [Task] Performing computation..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return 42;
    };
    
    // Apply logging decorator
    auto loggedTask = Lotus::make_logged(computeTask, "ComputationTask");
    
    std::cout << "Calling logged task:" << std::endl;
    int result = loggedTask();
    std::cout << "Result: " << result << std::endl;
    
    // Another example with parameters (wrapped in lambda)
    std::function<int(int)> multiplyTask = [](int x) {
        std::cout << "      [Multiply] " << x << " * 10 = " << (x * 10) << std::endl;
        return x * 10;
    };
    
    auto loggedMultiply = Lotus::make_logged(
        [multiplyTask]() { return multiplyTask(5); },
        "MultiplyTask"
    );
    
    std::cout << "\nCalling logged multiplication:" << std::endl;
    loggedMultiply();
end_code

/// @notice Demonstrates timing decorator
procedure(void, demonstrateTimingDecorator)
begin_code
    LCPP_SECTION("Timing Decorator")
    
    // Create a slow task
    std::function<void()> slowTask = []() {
        std::cout << "      [SlowTask] Starting long operation..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::cout << "      [SlowTask] Operation complete." << std::endl;
    };
    
    // Apply timing decorator
    auto timedTask = Lotus::make_timed(slowTask, "SlowOperation");
    
    std::cout << "Executing timed task:" << std::endl;
    timedTask();
    
    // Fast task for comparison
    std::function<void()> fastTask = []() {
        std::cout << "      [FastTask] Quick operation." << std::endl;
    };
    
    auto timedFast = Lotus::make_timed(fastTask, "FastOperation");
    std::cout << "\nExecuting fast task:" << std::endl;
    timedFast();
end_code

/// @notice Demonstrates validation decorator
procedure(void, demonstrateValidationDecorator)
begin_code
    LCPP_SECTION("Validation Decorator")
    
    // Create a division function
    std::function<double()> riskyOperation = []() {
        std::cout << "      [Division] Computing: 100 / 4 = " << (100.0 / 4.0) << std::endl;
        return 100.0 / 4.0;
    };
    
    // Add validation (always passes)
    auto safeOperation = Lotus::make_validated(
        riskyOperation,
        "SafeDivision",
        []() { return true; },
        "Validation failed"
    );
    
    std::cout << "Calling validated operation:" << std::endl;
    double result = safeOperation();
    std::cout << "Result: " << result << std::endl;
    
    // Validation that fails
    std::function<double()> failingValidation = Lotus::make_validated(
        riskyOperation,
        "FailingOperation",
        []() { return false; },
        "Custom validation failed: operation not allowed"
    );
    
    std::cout << "\nCalling operation with failing validation:" << std::endl;
    try {
        failingValidation();
    } catch (const std::exception& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
end_code

/// @notice Demonstrates class-based decorators
procedure(void, demonstrateClassDecorators)
begin_code
    LCPP_SECTION("Class-Based Decorators")
    
    // Using LoggingDecorator class directly
    std::function<int()> classBasedTask = Lotus::Decorators::LoggingDecorator<int>(
        []() {
            std::cout << "      [ClassTask] Executing class-based decorator." << std::endl;
            return 123;
        },
        "ClassBasedTask",
        true  // enabled
    );
    
    std::cout << "Calling class-based logged function:" << std::endl;
    int classResult = classBasedTask();
    std::cout << "Result: " << classResult << std::endl;
    
    // Using TimingDecorator class
    std::function<void()> timingTask = Lotus::Decorators::TimingDecorator<void>(
        []() {
            std::cout << "      [TimedClass] Class-based timing." << std::endl;
        },
        "TimingClassTask",
        true
    );
    
    std::cout << "\nCalling class-based timed function:" << std::endl;
    timingTask();
end_code

/// @notice Demonstrates combining decorators
procedure(void, demonstrateCombinedDecorators)
begin_code
    LCPP_SECTION("Combined Decorators")
    
    std::cout << "Chaining logging and timing decorators:" << std::endl;
    
    // Base task
    std::function<int()> baseTask = []() {
        std::cout << "        [BaseTask] Performing actual work..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        return 99;
    };
    
    // Apply timing first, then logging
    auto timedTask = Lotus::make_timed(baseTask, "InnerTask");
    auto loggedTimedTask = Lotus::make_logged(timedTask, "OuterTask");
    
    int combinedResult = loggedTimedTask();
    std::cout << "Result: " << combinedResult << std::endl;
    
    std::cout << "\nOrder matters - try reversing:" << std::endl;
    
    // Apply logging first, then timing
    auto loggedTask = Lotus::make_logged(baseTask, "InnerTask2");
    auto timedLoggedTask = Lotus::make_timed(loggedTask, "OuterTask2");
    
    int reverseResult = timedLoggedTask();
    std::cout << "Result: " << reverseResult << std::endl;
end_code

LCPP_MAIN("BasicDecoratorsDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Basic Decorators Example");
    
    demonstrateLoggingDecorator();
    demonstrateTimingDecorator();
    demonstrateValidationDecorator();
    demonstrateClassDecorators();
    demonstrateCombinedDecorators();
    
    Lotus::Procedures::printGoodbye("Basic Decorators Example");
    
LCPP_MAIN_END
