/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 12: String Manipulation
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates text processing and string operations
 * /// @dev Shows common string manipulation patterns
 */

#include "lcpp/lcpp.hpp"

/// @notice Reverses a string
/// @dev Uses standard algorithm
/// @param str The string to reverse
/// @return The reversed string
procedure(std::string, reverseString, const std::string& str)
begin_code
    std::string result = str;
    std::reverse(result.begin(), result.end());
    return result;
end_code

/// @notice Converts a string to uppercase
/// @dev Uses std::transform with toupper
/// @param str The string to convert
/// @return The uppercase string
procedure(std::string, toUpperCase, const std::string& str)
begin_code
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return result;
end_code

/// @notice Converts a string to lowercase
/// @dev Uses std::transform with tolower
/// @param str The string to convert
/// @return The lowercase string
procedure(std::string, toLowerCase, const std::string& str)
begin_code
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
end_code

/// @notice Capitalizes the first letter of each word
/// @dev Title case conversion
/// @param str The string to capitalize
/// @return The capitalized string
procedure(std::string, capitalizeWords, const std::string& str)
begin_code
    if (str.empty()) return str;
    
    std::string result = str;
    bool newWord = true;
    
    for (char& c : result) {
        if (std::isspace(c)) {
            newWord = true;
        } else if (newWord) {
            c = std::toupper(c);
            newWord = false;
        }
    }
    
    return result;
end_code

/// @notice Counts occurrences of a character
/// @dev Simple character counting
/// @param str The string to search
/// @param ch The character to count
/// @return The number of occurrences
procedure(int, countChar, const std::string& str, char ch)
begin_code
    int count = 0;
    for (char c : str) {
        if (c == ch) count++;
    }
    return count;
end_code

/// @notice Checks if a string contains a substring
/// @dev Uses find method
/// @param str The string to search
/// @param substr The substring to find
/// @return True if found
procedure(bool, containsSubstring, const std::string& str, const std::string& substr)
begin_code
    return str.find(substr) != std::string::npos;
end_code

/// @notice Splits a string by a delimiter
/// @dev Returns vector of parts
/// @param str The string to split
/// @param delim The delimiter character
/// @return Vector of string parts
procedure(std::vector<std::string>, splitString, const std::string& str, char delim)
begin_code
    std::vector<std::string> parts;
    std::stringstream ss(str);
    std::string part;
    
    while (std::getline(ss, part, delim)) {
        parts.push_back(part);
    }
    
    return parts;
end_code

/// @notice Joins a vector of strings with a delimiter
/// @dev Concatenates with separator
/// @param parts The strings to join
/// @param delim The delimiter
/// @return The joined string
procedure(std::string, joinStrings, const std::vector<std::string>& parts, const std::string& delim)
begin_code
    std::string result;
    for (size_t i = 0; i < parts.size(); i++) {
        result += parts[i];
        if (i < parts.size() - 1) {
            result += delim;
        }
    }
    return result;
end_code

/// @notice Removes all whitespace from a string
/// @dev Filters out all space characters
/// @param str The string to process
/// @return The string without spaces
procedure(std::string, removeWhitespace, const std::string& str)
begin_code
    std::string result;
    for (char c : str) {
        if (!std::isspace(c)) {
            result += c;
        }
    }
    return result;
end_code

/// @notice Replaces all occurrences of a substring
/// @dev String replacement
/// @param str The original string
/// @param from The substring to replace
/// @param to The replacement string
/// @return The modified string
procedure(std::string, replaceAll, const std::string& str, const std::string& from, 
          const std::string& to)
begin_code
    std::string result = str;
    size_t pos = 0;
    
    while ((pos = result.find(from, pos)) != std::string::npos) {
        result.replace(pos, from.length(), to);
        pos += to.length();
    }
    
    return result;
end_code

/// @notice Checks if a string is a palindrome
/// @dev Reads the same forwards and backwards
/// @param str The string to check
/// @return True if palindrome
procedure(bool, isPalindrome, const std::string& str)
begin_code
    std::string cleaned;
    for (char c : str) {
        if (!std::isspace(c) && !std::ispunct(c)) {
            cleaned += std::tolower(c);
        }
    }
    
    return cleaned == reverseString(cleaned);
end_code

/// @notice Wraps text to a specified line length
/// @dev Simple word wrapping
/// @param text The text to wrap
/// @param lineLength Maximum line length
/// @return Vector of lines
procedure(std::vector<std::string>, wrapText, const std::string& text, size_t lineLength)
begin_code
    std::vector<std::string> lines;
    if (text.empty()) return lines;
    
    std::vector<std::string> words = splitString(text, ' ');
    std::string currentLine;
    
    for (const std::string& word : words) {
        if (currentLine.length() + word.length() + 1 <= lineLength) {
            if (!currentLine.empty()) {
                currentLine += " ";
            }
            currentLine += word;
        } else {
            if (!currentLine.empty()) {
                lines.push_back(currentLine);
            }
            currentLine = word;
        }
    }
    
    if (!currentLine.empty()) {
        lines.push_back(currentLine);
    }
    
    return lines;
end_code

/// @notice Demonstrates string manipulation operations
procedure(void, demonstrateStringManipulation)
begin_code
    LCPP_SECTION("Basic Transformations")
    std::string test = "Hello, World!";
    std::cout << "Original: " << test << std::endl;
    std::cout << "Uppercase: " << toUpperCase(test) << std::endl;
    std::cout << "Lowercase: " << toLowerCase(test) << std::endl;
    std::cout << "Reversed: " << reverseString(test) << std::endl;
    
    LCPP_SECTION("Word Processing")
    std::string title = "the quick brown fox jumps over the lazy dog";
    std::cout << "Original: " << title << std::endl;
    std::cout << "Title Case: " << capitalizeWords(title) << std::endl;
    
    LCPP_SECTION("Character Operations")
    std::string alphabet = "abracadabra";
    std::cout << "String: " << alphabet << std::endl;
    std::cout << "Count of 'a': " << countChar(alphabet, 'a') << std::endl;
    std::cout << "Count of 'b': " << countChar(alphabet, 'b') << std::endl;
    
    LCPP_SECTION("Substring Operations")
    std::string sentence = "The quick brown fox";
    std::cout << "Sentence: " << sentence << std::endl;
    std::cout << "Contains 'fox': " << (containsSubstring(sentence, "fox") ? "true" : "false") << std::endl;
    std::cout << "Contains 'cat': " << (containsSubstring(sentence, "cat") ? "true" : "false") << std::endl;
    
    LCPP_SECTION("Split and Join")
    std::string csv = "apple,banana,cherry,date";
    std::cout << "CSV: " << csv << std::endl;
    auto parts = splitString(csv, ',');
    std::cout << "Split: { ";
    for (size_t i = 0; i < parts.size(); i++) {
        std::cout << "'" << parts[i] << "'";
        if (i < parts.size() - 1) std::cout << ", ";
    }
    std::cout << " }" << std::endl;
    
    std::string rejoined = joinStrings(parts, " | ");
    std::cout << "Rejoined: " << rejoined << std::endl;
    
    LCPP_SECTION("Replacement")
    std::string numbers = "one two three two one";
    std::cout << "Original: " << numbers << std::endl;
    std::cout << "Replace 'two' with '2': " << replaceAll(numbers, "two", "2") << std::endl;
    
    LCPP_SECTION("Whitespace Handling")
    std::string spaced = "  hello   world  ";
    std::cout << "Original (with spaces): '" << spaced << "'" << std::endl;
    std::cout << "No whitespace: '" << removeWhitespace(spaced) << "'" << std::endl;
    
    LCPP_SECTION("Palindrome Check")
    std::string pal1 = "A man, a plan, a canal: Panama";
    std::string pal2 = "Hello World";
    std::cout << "'" << pal1 << "'" << std::endl;
    std::cout << "  Is palindrome: " << (isPalindrome(pal1) ? "true" : "false") << std::endl;
    std::cout << "'" << pal2 << "'" << std::endl;
    std::cout << "  Is palindrome: " << (isPalindrome(pal2) ? "true" : "false") << std::endl;
    
    LCPP_SECTION("Text Wrapping")
    std::string longText = "The quick brown fox jumps over the lazy dog. This is a longer sentence that needs to be wrapped to multiple lines.";
    std::cout << "Original:" << std::endl;
    std::cout << "  " << longText << std::endl;
    std::cout << "Wrapped at 40 characters:" << std::endl;
    auto wrapped = wrapText(longText, 40);
    for (const auto& line : wrapped) {
        std::cout << "  " << line << std::endl;
    }
end_code

LCPP_MAIN("StringManipulationDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("String Manipulation Example");
    
    demonstrateStringManipulation();
    
    Lotus::Procedures::printGoodbye("String Manipulation Example");
    
LCPP_MAIN_END
