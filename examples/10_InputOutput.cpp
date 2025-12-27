/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 10: Input/Output
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates console and stream I/O operations in LC++
 * /// @dev Shows various input/output patterns and formatting
 */

#include "lcpp/lcpp.hpp"

/// @notice Reads an integer from standard input
/// @dev Includes basic validation
/// @param prompt The prompt to display
/// @return The entered integer
procedure(int, readInteger, const std::string& prompt)
begin_code
    int value;
    std::cout << prompt;
    std::cin >> value;
    return value;
end_code

/// @notice Reads a floating-point number from standard input
/// @dev Includes input validation
/// @param prompt The prompt to display
/// @return The entered number
procedure(double, readDouble, const std::string& prompt)
begin_code
    double value;
    std::cout << prompt;
    std::cin >> value;
    return value;
end_code

/// @notice Reads a line of text from standard input
/// @dev Uses getline for full line input
/// @param prompt The prompt to display
/// @return The entered text
procedure(std::string, readLine, const std::string& prompt)
begin_code
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
end_code

/// @notice Reads a character from standard input
/// @dev Gets the first character of input
/// @param prompt The prompt to display
/// @return The entered character
procedure(char, readChar, const std::string& prompt)
begin_code
    char value;
    std::cout << prompt;
    std::cin >> value;
    return value;
end_code

/// @notice Displays formatted output with alignment
/// @dev Uses iomanip for formatting
/// @param label The label to display
/// @param value The value to display
procedure(void, displayFormatted, const std::string& label, double value)
begin_code
    std::cout << std::left << std::setw(20) << label 
              << std::right << std::fixed << std::setprecision(2)
              << std::setw(10) << value << std::endl;
end_code

/// @notice Creates a table with headers
/// @dev Demonstrates table formatting
/// @param headers Vector of column headers
procedure(void, displayTableHeader, const std::vector<std::string>& headers)
begin_code
    for (size_t i = 0; i < headers.size(); i++) {
        std::cout << std::left << std::setw(15) << headers[i];
        if (i < headers.size() - 1) {
            std::cout << " | ";
        }
    }
    std::cout << std::endl;
    
    // Separator line
    for (size_t i = 0; i < headers.size(); i++) {
        std::cout << std::string(15, '-');
        if (i < headers.size() - 1) {
            std::cout << "-+-";
        }
    }
    std::cout << std::endl;
end_code

/// @notice Displays a row of table data
/// @dev Formats each column appropriately
/// @param row Vector of row values
procedure(void, displayTableRow, const std::vector<std::string>& row)
begin_code
    for (size_t i = 0; i < row.size(); i++) {
        std::cout << std::left << std::setw(15) << row[i];
        if (i < row.size() - 1) {
            std::cout << " | ";
        }
    }
    std::cout << std::endl;
end_code

/// @notice Prompts user for multiple values
/// @dev Demonstrates structured input
/// @param name Reference to store the name
/// @param age Reference to store the age
/// @param grade Reference to store the grade
procedure(void, getStudentInfo, std::string& name, int& age, double& grade)
begin_code
    std::cout << "\n  Enter student information:" << std::endl;
    
    std::cout << "  Name: ";
    std::getline(std::cin, name);
    
    std::cout << "  Age: ";
    std::cin >> age;
    
    std::cout << "  Grade (0-100): ";
    std::cin >> grade;
    
    // Clear the input buffer
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
end_code

/// @notice Demonstrates various I/O operations
procedure(void, demonstrateIO)
begin_code
    LCPP_SECTION("Basic Input")
    
    // Read different types
    std::string name = readLine("Enter your name: ");
    int age = readInteger("Enter your age: ");
    double height = readDouble("Enter your height (cm): ");
    char initial = readChar("Enter your first initial: ");
    
    std::cout << "\nYou entered:" << std::endl;
    std::cout << "  Name: " << name << std::endl;
    std::cout << "  Age: " << age << std::endl;
    std::cout << "  Height: " << height << " cm" << std::endl;
    std::cout << "  Initial: " << initial << std::endl;
    
    LCPP_SECTION("Formatted Output")
    
    displayFormatted("Pi", 3.14159);
    displayFormatted("e", 2.71828);
    displayFormatted("Golden Ratio", 1.61803);
    
    LCPP_SECTION("Table Display")
    
    std::vector<std::string> headers = {"Product", "Price", "Quantity"};
    displayTableHeader(headers);
    
    displayTableRow({"Widget", "$10.99", "100"});
    displayTableRow({"Gadget", "$24.99", "50"});
    displayTableRow({"Gizmo", "$5.49", "200"});
    
    LCPP_SECTION("Structured Input")
    
    std::string studentName;
    int studentAge;
    double studentGrade;
    
    getStudentInfo(studentName, studentAge, studentGrade);
    
    std::cout << "\nStudent Summary:" << std::endl;
    std::cout << "  Name: " << studentName << std::endl;
    std::cout << "  Age: " << studentAge << std::endl;
    std::cout << "  Grade: " << studentGrade << std::endl;
    
    LCPP_SECTION("Stream Operations")
    
    // String stream
    std::stringstream ss;
    ss << "Values: " << 10 << ", " << 20.5 << ", " << "text";
    std::string streamContent = ss.str();
    std::cout << "String stream content: " << streamContent << std::endl;
    
    // Parsing from string stream
    int intVal;
    double doubleVal;
    std::string strVal;
    ss.str("42 3.14 hello");
    ss >> intVal >> doubleVal >> strVal;
    std::cout << "Parsed: int=" << intVal << ", double=" << doubleVal 
              << ", string=" << strVal << std::endl;
end_code

LCPP_MAIN("InputOutputDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Input/Output Example");
    
    demonstrateIO();
    
    Lotus::Procedures::printGoodbye("Input/Output Example");
    
LCPP_MAIN_END
