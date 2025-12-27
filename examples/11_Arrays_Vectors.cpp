/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 11: Arrays and Vectors
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates collection handling with arrays and vectors
 * /// @dev Shows initialization, iteration, and manipulation of collections
 */

#include "lcpp/lcpp.hpp"

/// @notice Creates an array of integers
/// @dev C-style array with fixed size
/// @param size The size of the array
/// @return Pointer to the array
procedure(std::vector<int>, createIntArray, int size)
begin_code
    std::vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = i * 10;
    }
    return arr;
end_code

/// @notice Initializes a vector with values
/// @dev Uses initializer list
/// @param values The values to include
/// @return The initialized vector
procedure(std::vector<int>, initVector, std::initializer_list<int> values)
begin_code
    return std::vector<int>(values);
end_code

/// @notice Displays vector contents
/// @dev Uses range-based for loop
/// @param label Label for the output
/// @param vec The vector to display
procedure(void, displayVector, const std::string& label, const std::vector<int>& vec)
begin_code
    std::cout << label << ": { ";
    for (size_t i = 0; i < vec.size(); i++) {
        std::cout << vec[i];
        if (i < vec.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << " }" << std::endl;
end_code

/// @notice Finds the sum of all elements
/// @dev Uses standard algorithm
/// @param vec The vector to sum
/// @return The sum of elements
procedure(int, vectorSum, const std::vector<int>& vec)
begin_code
    int sum = 0;
    for (int val : vec) {
        sum += val;
    }
    return sum;
end_code

/// @notice Finds the average of all elements
/// @dev Handles empty vector case
/// @param vec The vector to average
/// @return The average value
procedure(double, vectorAverage, const std::vector<int>& vec)
begin_code
    if (vec.empty()) return 0.0;
    return static_cast<double>(vectorSum(vec)) / vec.size();
end_code

/// @notice Finds the maximum value in a vector
/// @dev Uses comparison operator
/// @param vec The vector to search
/// @return The maximum value
procedure(int, vectorMax, const std::vector<int>& vec)
begin_code
    if (vec.empty()) return 0;
    int maxVal = vec[0];
    for (int val : vec) {
        if (val > maxVal) {
            maxVal = val;
        }
    }
    return maxVal;
end_code

/// @notice Finds the minimum value in a vector
/// @dev Uses comparison operator
/// @param vec The vector to search
/// @return The minimum value
procedure(int, vectorMin, const std::vector<int>& vec)
begin_code
    if (vec.empty()) return 0;
    int minVal = vec[0];
    for (int val : vec) {
        if (val < minVal) {
            minVal = val;
        }
    }
    return minVal;
end_code

/// @notice Sorts a vector in ascending order
/// @dev Modifies the original vector
/// @param vec The vector to sort
/// @return Reference to the sorted vector
procedure(std::vector<int>&, sortVector, std::vector<int>& vec)
begin_code
    std::sort(vec.begin(), vec.end());
    return vec;
end_code

/// @notice Filters vector based on a predicate
/// @dev Creates a new vector with matching elements
/// @param vec The source vector
/// @param predicate The filter condition
/// @return New vector with filtered elements
template<typename Predicate>
procedure(std::vector<int>, filterVector, const std::vector<int>& vec, Predicate predicate)
begin_code
    std::vector<int> result;
    for (int val : vec) {
        if (predicate(val)) {
            result.push_back(val);
        }
    }
    return result;
end_code

/// @notice Transforms vector elements
/// @dev Applies a function to each element
/// @param vec The source vector
/// @param transform The transformation function
/// @return New vector with transformed elements
template<typename Transform>
procedure(std::vector<int>, transformVector, const std::vector<int>& vec, Transform transform)
begin_code
    std::vector<int> result;
    result.reserve(vec.size());
    for (int val : vec) {
        result.push_back(transform(val));
    }
    return result;
end_code

/// @notice Creates a 2D matrix (vector of vectors)
/// @dev Demonstrates multidimensional collections
/// @param rows Number of rows
/// @param cols Number of columns
/// @param value The value to initialize with
/// @return The 2D matrix
procedure(std::vector<std::vector<int>>, createMatrix, int rows, int cols, int value)
begin_code
    std::vector<std::vector<int>> matrix(rows, std::vector<int>(cols, value));
    return matrix;
end_code

/// @notice Displays a 2D matrix
/// @dev Formats as a grid
/// @param matrix The matrix to display
procedure(void, displayMatrix, const std::vector<std::vector<int>>& matrix)
begin_code
    for (size_t i = 0; i < matrix.size(); i++) {
        std::cout << "  Row " << i << ": { ";
        for (size_t j = 0; j < matrix[i].size(); j++) {
            std::cout << matrix[i][j];
            if (j < matrix[i].size() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << " }" << std::endl;
    }
end_code

/// @notice Demonstrates collection operations
procedure(void, demonstrateCollections)
begin_code
    LCPP_SECTION("Array Creation")
    auto arr = createIntArray(5);
    displayVector("Created array", arr);
    
    LCPP_SECTION("Vector Initialization")
    auto init = initVector({10, 20, 30, 40, 50});
    displayVector("Initialized vector", init);
    
    LCPP_SECTION("Aggregation Operations")
    std::vector<int> data = {5, 15, 25, 35, 45};
    displayVector("Data", data);
    std::cout << "Sum: " << vectorSum(data) << std::endl;
    std::cout << "Average: " << vectorAverage(data) << std::endl;
    std::cout << "Max: " << vectorMax(data) << std::endl;
    std::cout << "Min: " << vectorMin(data) << std::endl;
    
    LCPP_SECTION("Sorting")
    std::vector<int> unsorted = {42, 8, 99, 15, 23};
    displayVector("Before sort", unsorted);
    sortVector(unsorted);
    displayVector("After sort", unsorted);
    
    LCPP_SECTION("Filtering")
    std::vector<int> filterData = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    displayVector("Original", filterData);
    
    auto evens = filterVector(filterData, [](int n) { return n % 2 == 0; });
    displayVector("Evens", evens);
    
    auto greaterThan5 = filterVector(filterData, [](int n) { return n > 5; });
    displayVector("Greater than 5", greaterThan5);
    
    LCPP_SECTION("Transformation")
    displayVector("Original", filterData);
    
    auto doubled = transformVector(filterData, [](int n) { return n * 2; });
    displayVector("Doubled", doubled);
    
    auto squared = transformVector(filterData, [](int n) { return n * n; });
    displayVector("Squared", squared);
    
    LCPP_SECTION("2D Matrix")
    auto matrix = createMatrix(3, 4, 0);
    // Fill with row and column indices
    for (size_t i = 0; i < matrix.size(); i++) {
        for (size_t j = 0; j < matrix[i].size(); j++) {
            matrix[i][j] = static_cast<int>(i * 10 + j);
        }
    }
    displayMatrix(matrix);
end_code

LCPP_MAIN("ArraysVectorsDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Arrays and Vectors Example");
    
    demonstrateCollections();
    
    Lotus::Procedures::printGoodbye("Arrays and Vectors Example");
    
LCPP_MAIN_END
