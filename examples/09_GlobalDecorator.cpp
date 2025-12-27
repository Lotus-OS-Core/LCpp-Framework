/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 09: Global Decorators
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates applying decorators to the main execution flow
 * /// @dev Shows how to wrap the entire application with decorator behavior
 */

#include "lcpp/lcpp.hpp"

/// @notice Represents the application state
/// @dev Singleton-like structure for global state management
namespace AppState {

/// @notice Global flag for application initialization
Lotus::Variable::Global<bool> initialized(false);

/// @notice Global counter for operation tracking
Lotus::Variable::Global<int> operationCount(0);

/// @notice Initializes the application
procedure(void, initialize)
begin_code
    if (initialized.get()) {
        std::cout << "  [AppState] Already initialized." << std::endl;
        return;
    }
    std::cout << "  [AppState] Initializing application..." << std::endl;
    initialized.set(true);
    operationCount.set(0);
    std::cout << "  [AppState] Initialization complete." << std::endl;
end_code

/// @notice Increments the operation counter
procedure(void, recordOperation)
begin_code
    operationCount += 1;
end_code

/// @notice Gets the current operation count
/// @return The number of operations performed
procedure(int, getOperationCount)
begin_code
    return operationCount.get();
end_code

} // namespace AppState

/// @notice A sample task procedure
/// @dev Demonstrates decorated procedures in main flow
/// @param taskName The name of the task
/// @param durationMs The simulated duration in milliseconds
procedure(void, sampleTask, const std::string& taskName, int durationMs)
begin_code
    std::cout << "    [Task] Starting: " << taskName << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(durationMs));
    std::cout << "    [Task] Completed: " << taskName << std::endl;
    AppState::recordOperation();
end_code

/// @notice Creates a decorated task with logging
/// @dev Wraps the task procedure with decorator behavior
/// @param taskName The name of the task
/// @param durationMs The simulated duration
procedure(void, decoratedTask, const std::string& taskName, int durationMs)
begin_code
    auto task = [&taskName, durationMs]() {
        sampleTask(taskName, durationMs);
    };
    
    auto loggedTask = Lotus::make_logged(task, "Decorated_" + taskName);
    auto timedTask = Lotus::make_timed(loggedTask, "Timed_" + taskName);
    
    timedTask();
end_code

/// @notice Decorator for authentication check
/// @dev Validates that operations are authorized
/// @param operation The operation name
/// @return True if authorized
function(bool, checkAuthorization, const std::string& operation)
begin_code
    std::cout << "      [Auth] Checking authorization for: " << operation << std::endl;
    // Simulated authorization check
    return true;
end_code

/// @notice Creates an authorized version of a task
/// @dev Combines authorization with task execution
/// @param task The task to authorize
/// @param operationName The operation name for authorization
/// @return The authorized task function
std::function<void()> makeAuthorizedTask(std::function<void()> task, 
                                         const std::string& operationName)
begin_code
    auto authorizedTask = Lotus::make_validated(
        task,
        "Authorized_" + operationName,
        [&operationName]() { return checkAuthorization(operationName); },
        "Authorization failed for: " + operationName
    );
    return authorizedTask;
end_code

/// @notice Demonstrates global decorator application
procedure(void, demonstrateGlobalDecorators)
begin_code
    LCPP_SECTION("Global State with Decorators")
    
    // Initialize application state
    AppState::initialize();
    
    std::cout << "\nInitial operation count: " << AppState::getOperationCount() << std::endl;
    
    LCPP_SECTION("Decorated Task Execution")
    
    // Execute decorated tasks
    decoratedTask("DataProcessing", 100);
    decoratedTask("ReportGeneration", 150);
    decoratedTask("CacheUpdate", 50);
    
    std::cout << "\nFinal operation count: " << AppState::getOperationCount() << std::endl;
    
    LCPP_SECTION("Authorization Decorator")
    
    // Create authorized task
    auto adminTask = []() {
        std::cout << "      [AdminTask] Performing administrative operation." << std::endl;
    };
    
    auto authorizedAdmin = makeAuthorizedTask(adminTask, "AdminOperation");
    authorizedAdmin();
    
    std::cout << "\nOperation count: " << AppState::getOperationCount() << std::endl;
end_code

/// @notice Main application procedure with decorators
/// @dev The main function is decorated with logging and timing
procedure(void, mainApplication)
begin_code
    std::cout << "[MainApplication] Starting application..." << std::endl;
    
    // Initialize
    AppState::initialize();
    
    // Run main logic
    demonstrateGlobalDecorators();
    
    // Cleanup
    std::cout << "\n[MainApplication] Cleaning up..." << std::endl;
    std::cout << "Total operations: " << AppState::getOperationCount() << std::endl;
    std::cout << "[MainApplication] Application finished." << std::endl;
end_code

LCPP_MAIN("GlobalDecoratorsDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Global Decorators Example");
    
    LCPP_SECTION("Decorator Application")
    
    // Wrap the entire main application with decorators
    auto appWithLogging = Lotus::make_logged(
        []() { mainApplication(); },
        "MainApplication"
    );
    
    auto appWithTiming = Lotus::make_timed(appWithLogging, "FullApplication");
    
    // Execute the decorated application
    appWithTiming();
    
    Lotus::Procedures::printGoodbye("Global Decorators Example");
    
LCPP_MAIN_END
