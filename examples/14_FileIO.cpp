/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 14: File I/O
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates reading and writing files
 * /// @dev Shows various file operations and error handling
 */

#include "lcpp/lcpp.hpp"
#include <fstream>
#include <filesystem>

/// @title File Operations Library
/// @author Lotus Framework Team
/// @notice Utilities for file reading and writing
namespace FileOps {

/// @notice Reads the entire contents of a file
/// @dev Returns empty string on error
/// @param filename The path to the file
/// @return The file contents
procedure(std::string, readFile, const std::string& filename)
begin_code
    std::ifstream file(filename);
    if (!file.is_open()) {
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
end_code

/// @notice Writes text to a file (overwrites)
/// @dev Creates file if it doesn't exist
/// @param filename The path to the file
/// @param content The content to write
/// @return True if successful
procedure(bool, writeFile, const std::string& filename, const std::string& content)
begin_code
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << content;
    return file.good();
end_code

/// @notice Appends text to a file
/// @dev Adds to end of existing file
/// @param filename The path to the file
/// @param content The content to append
/// @return True if successful
procedure(bool, appendFile, const std::string& filename, const std::string& content)
begin_code
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        return false;
    }
    
    file << content;
    return file.good();
end_code

/// @notice Reads a file line by line
/// @dev Returns vector of lines
/// @param filename The path to the file
/// @return Vector of lines
procedure(std::vector<std::string>, readLines, const std::string& filename)
begin_code
    std::vector<std::string> lines;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        return lines;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    
    return lines;
end_code

/// @notice Writes lines to a file
/// @dev Each element on its own line
/// @param filename The path to the file
/// @param lines The lines to write
/// @return True if successful
procedure(bool, writeLines, const std::string& filename, const std::vector<std::string>& lines)
begin_code
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    for (size_t i = 0; i < lines.size(); i++) {
        file << lines[i];
        if (i < lines.size() - 1) {
            file << "\n";
        }
    }
    
    return file.good();
end_code

/// @notice Counts lines in a file
/// @dev Counts newline characters
/// @param filename The path to the file
/// @return Number of lines
procedure(size_t, countLines, const std::string& filename)
begin_code
    auto lines = readLines(filename);
    return lines.size();
end_code

/// @notice Counts words in a file
/// @dev Splits by whitespace
/// @param filename The path to the file
/// @return Number of words
procedure(size_t, countWords, const std::string& filename)
begin_code
    std::string content = readFile(filename);
    if (content.empty()) return 0;
    
    std::stringstream ss(content);
    std::string word;
    size_t count = 0;
    
    while (ss >> word) {
        count++;
    }
    
    return count;
end_code

/// @notice Checks if a file exists
/// @dev Uses filesystem API
/// @param filename The path to check
/// @return True if exists
procedure(bool, fileExists, const std::string& filename)
begin_code
    return std::filesystem::exists(filename);
end_code

/// @notice Gets the file size in bytes
/// @dev Returns 0 for non-existent files
/// @param filename The path to the file
/// @return File size in bytes
procedure(size_t, fileSize, const std::string& filename)
begin_code
    if (!fileExists(filename)) return 0;
    return std::filesystem::file_size(filename);
end_code

/// @notice Creates a backup of a file
/// @dev Adds .bak extension
/// @param filename The file to backup
/// @return True if successful
procedure(bool, backupFile, const std::string& filename)
begin_code
    if (!fileExists(filename)) return false;
    
    std::string backupName = filename + ".bak";
    std::string content = readFile(filename);
    
    return writeFile(backupName, content);
end_code

} // namespace FileOps

/// @notice Demonstrates file I/O operations
procedure(void, demonstrateFileIO)
begin_code
    LCPP_SECTION("File Writing")
    
    std::string testFile = "test_file.txt";
    
    // Write simple content
    std::string content = "This is a test file.\n";
    content += "Line 2 of the file.\n";
    content += "Line 3 of the file.\n";
    
    if (FileOps::writeFile(testFile, content)) {
        std::cout << "  Successfully wrote to " << testFile << std::endl;
    } else {
        std::cout << "  Failed to write to " << testFile << std::endl;
    }
    
    LCPP_SECTION("File Appending")
    
    std::string appendContent = "This line was appended.\n";
    if (FileOps::appendFile(testFile, appendContent)) {
        std::cout << "  Successfully appended to " << testFile << std::endl;
    }
    
    LCPP_SECTION("File Reading")
    
    std::string readContent = FileOps::readFile(testFile);
    std::cout << "  File contents:" << std::endl;
    std::cout << "  " << std::string(40, '-') << std::endl;
    std::cout << readContent;
    std::cout << "  " << std::string(40, '-') << std::endl;
    
    LCPP_SECTION("Line-based Reading")
    
    auto lines = FileOps::readLines(testFile);
    std::cout << "  Number of lines: " << lines.size() << std::endl;
    for (size_t i = 0; i < lines.size(); i++) {
        std::cout << "  Line " << (i + 1) << ": " << lines[i] << std::endl;
    }
    
    LCPP_SECTION("File Statistics")
    
    std::cout << "  File exists: " << (FileOps::fileExists(testFile) ? "true" : "false") << std::endl;
    std::cout << "  File size: " << FileOps::fileSize(testFile) << " bytes" << std::endl;
    std::cout << "  Line count: " << FileOps::countLines(testFile) << std::endl;
    std::cout << "  Word count: " << FileOps::countWords(testFile) << std::endl;
    
    LCPP_SECTION("Line Writing")
    
    std::string lineFile = "lines_file.txt";
    std::vector<std::string> dataLines = {
        "First line of data",
        "Second line of data",
        "Third line of data",
        "Fourth line of data",
        "Fifth line of data"
    };
    
    if (FileOps::writeLines(lineFile, dataLines)) {
        std::cout << "  Successfully wrote " << dataLines.size() << " lines" << std::endl;
    }
    
    // Read back and display
    auto readLines = FileOps::readLines(lineFile);
    std::cout << "  Read back " << readLines.size() << " lines" << std::endl;
    
    LCPP_SECTION("File Backup")
    
    std::string backupFile = testFile + ".bak";
    if (FileOps::backupFile(testFile)) {
        std::cout << "  Backup created: " << backupFile << std::endl;
        std::cout << "  Backup size: " << FileOps::fileSize(backupFile) << " bytes" << std::endl;
    }
    
    LCPP_SECTION("JSON-like Data Writing")
    
    std::string jsonFile = "data.json";
    std::stringstream jsonContent;
    jsonContent << "{\n";
    jsonContent << "  \"name\": \"Example\",\n";
    jsonContent << "  \"version\": \"1.0.0\",\n";
    jsonContent << "  \"values\": [1, 2, 3, 4, 5]\n";
    jsonContent << "}\n";
    
    if (FileOps::writeFile(jsonFile, jsonContent.str())) {
        std::cout << "  JSON file created: " << jsonFile << std::endl;
    }
    
    // Read and display
    std::string jsonRead = FileOps::readFile(jsonFile);
    std::cout << jsonRead << std::endl;
    
    // Cleanup (optional - in real code, handle this more carefully)
    std::cout << "\n  [Note] Created files:" << std::endl;
    std::cout << "    - " << testFile << std::endl;
    std::cout << "    - " << backupFile << std::endl;
    std::cout << "    - " << lineFile << std::endl;
    std::cout << "    - " << jsonFile << std::endl;
end_code

LCPP_MAIN("FileIODemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("File I/O Example");
    
    demonstrateFileIO();
    
    Lotus::Procedures::printGoodbye("File I/O Example");
    
LCPP_MAIN_END
