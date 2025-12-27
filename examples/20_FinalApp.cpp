/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 20: Final Application - Contact Management System
 * /// @author Lotus Framework Team
 * /// @notice A complete CRUD application demonstrating all LC++ concepts
 * /// @dev Combines procedures, decorators, variables, namespaces, and error handling
 */

#include "lcpp/lcpp.hpp"
#include <filesystem>

/// @title Contact Data Structure
/// @author Lotus Framework Team
/// @notice Represents a contact in the address book
struct Contact {
    std::string id;
    std::string name;
    std::string email;
    std::string phone;
    std::string category;
    
    /// @notice Default constructor
    Contact() : id(""), name(""), email(""), phone(""), category("") {}
    
    /// @notice Parameterized constructor
    Contact(const std::string& i, const std::string& n, const std::string& e, 
            const std::string& p, const std::string& c)
        : id(i), name(n), email(e), phone(p), category(c) {}
    
    /// @notice Displays contact information
    procedure(void, display)
    begin_code
        std::cout << "  ID: " << id << std::endl;
        std::cout << "  Name: " << name << std::endl;
        std::cout << "  Email: " << email << std::endl;
        std::cout << "  Phone: " << phone << std::endl;
        std::cout << "  Category: " << category << std::endl;
    end_code
};

/// @title Contact Storage (Namespace Library)
/// @author Lotus Framework Team
/// @notice Non-global library for contact persistence
namespace ContactStorage {

/// @notice Global storage for contacts
Lotus::Variable::Global<std::vector<Contact>> contacts;

/// @notice File path for persistence
Lotus::Variable::Global<std::string> filePath("contacts.dat");

/// @notice Initializes the storage
procedure(void, initialize)
begin_code
    if (!contacts.get().empty()) {
        std::cout << "  Storage already initialized." << std::endl;
        return;
    }
    std::cout << "  Initializing contact storage..." << std::endl;
    loadFromFile();
end_code

/// @notice Generates a unique ID
/// @return A unique identifier
procedure(std::string, generateId)
begin_code
    static int counter = 0;
    counter++;
    return "C" + std::to_string(1000 + counter);
end_code

/// @notice Validates email format
/// @param email The email to validate
/// @return True if valid
procedure(bool, isValidEmail, const std::string& email)
begin_code
    size_t atPos = email.find('@');
    if (atPos == std::string::npos || atPos == 0 || atPos == email.length() - 1) {
        return false;
    }
    size_t dotPos = email.find('.', atPos + 1);
    return dotPos != std::string::npos && dotPos < email.length() - 1;
end_code

/// @notice Validates phone format
/// @param phone The phone number to validate
/// @return True if valid
procedure(bool, isValidPhone, const std::string& phone)
begin_code
    if (phone.length() < 10) return false;
    for (char c : phone) {
        if (!std::isdigit(c) && c != '-' && c != ' ' && c != '(' && c != ')') {
            return false;
        }
    }
    return true;
end_code

/// @notice Validates a contact
/// @param contact The contact to validate
/// @throws InvalidInputException if validation fails
procedure(void, validateContact, const Contact& contact)
begin_code
    if (contact.name.empty()) {
        throw std::invalid_argument("Contact name is required");
    }
    if (!isValidEmail(contact.email)) {
        throw std::invalid_argument("Invalid email format: " + contact.email);
    }
    if (!isValidPhone(contact.phone)) {
        throw std::invalid_argument("Invalid phone format: " + contact.phone);
    }
end_code

/// @notice Adds a new contact
/// @param contact The contact to add
/// @return True if successful
procedure(bool, addContact, const Contact& contact)
begin_code
    try {
        validateContact(contact);
    } catch (const std::exception& e) {
        std::cout << "  Validation error: " << e.what() << std::endl;
        return false;
    }
    
    contacts.get().push_back(contact);
    std::cout << "  Contact added successfully: " << contact.name << std::endl;
    return true;
end_code

/// @notice Finds a contact by ID
/// @param id The contact ID
/// @return Pointer to contact or nullptr
procedure(Contact*, findById, const std::string& id)
begin_code
    for (auto& c : contacts.get()) {
        if (c.id == id) {
            return &c;
        }
    }
    return nullptr;
end_code

/// @notice Finds contacts by name (partial match)
/// @param name The name to search
/// @return Vector of matching contacts
procedure(std::vector<Contact>, findByName, const std::string& name)
begin_code
    std::vector<Contact> results;
    std::string searchLower = Lotus::Procedures::toLowerCase(name);
    
    for (const auto& c : contacts.get()) {
        std::string nameLower = Lotus::Procedures::toLowerCase(c.name);
        if (nameLower.find(searchLower) != std::string::npos) {
            results.push_back(c);
        }
    }
    
    return results;
end_code

/// @notice Finds contacts by category
/// @param category The category to search
/// @return Vector of matching contacts
procedure(std::vector<Contact>, findByCategory, const std::string& category)
begin_code
    std::vector<Contact> results;
    for (const auto& c : contacts.get()) {
        if (c.category == category) {
            results.push_back(c);
        }
    }
    return results;
end_code

/// @notice Updates an existing contact
/// @param id The contact ID
/// @param updated The updated contact data
/// @return True if successful
procedure(bool, updateContact, const std::string& id, const Contact& updated)
begin_code
    for (auto& c : contacts.get()) {
        if (c.id == id) {
            try {
                validateContact(updated);
            } catch (const std::exception& e) {
                std::cout << "  Validation error: " << e.what() << std::endl;
                return false;
            }
            
            c = updated;
            c.id = id;  // Preserve original ID
            std::cout << "  Contact updated: " << c.name << std::endl;
            return true;
        }
    }
    
    std::cout << "  Contact not found: " << id << std::endl;
    return false;
end_code

/// @notice Deletes a contact
/// @param id The contact ID
/// @return True if successful
procedure(bool, deleteContact, const std::string& id)
begin_code
    auto& vec = contacts.get();
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        if (it->id == id) {
            std::cout << "  Contact deleted: " << it->name << std::endl;
            vec.erase(it);
            return true;
        }
    }
    
    std::cout << "  Contact not found: " << id << std::endl;
    return false;
end_code

/// @notice Lists all contacts
procedure(void, listAll)
begin_code
    const auto& vec = contacts.get();
    if (vec.empty()) {
        std::cout << "  No contacts found." << std::endl;
        return;
    }
    
    std::cout << "  Total contacts: " << vec.size() << std::endl;
    for (const auto& c : vec) {
        std::cout << "  ---" << std::endl;
        c.display();
    }
end_code

/// @notice Gets contact count
/// @return The number of contacts
procedure(size_t, count)
begin_code
    return contacts.get().size();
end_code

/// @notice Saves contacts to file
/// @return True if successful
procedure(bool, saveToFile)
begin_code
    const auto& vec = contacts.get();
    std::ofstream file(filePath.get());
    
    if (!file.is_open()) {
        std::cout << "  Failed to open file for writing." << std::endl;
        return false;
    }
    
    file << vec.size() << "\n";
    for (const auto& c : vec) {
        file << c.id << "|" << c.name << "|" << c.email << "|" 
             << c.phone << "|" << c.category << "\n";
    }
    
    std::cout << "  Saved " << vec.size() << " contacts to " << filePath.get() << std::endl;
    return file.good();
end_code

/// @notice Loads contacts from file
/// @return True if successful
procedure(bool, loadFromFile)
begin_code
    std::ifstream file(filePath.get());
    
    if (!file.is_open()) {
        std::cout << "  No existing data file found. Starting fresh." << std::endl;
        return true;
    }
    
    size_t count;
    file >> count;
    file.ignore();  // Skip newline
    
    contacts.get().clear();
    
    for (size_t i = 0; i < count; i++) {
        std::string line;
        std::getline(file, line);
        
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        size_t pos4 = line.find('|', pos3 + 1);
        
        if (pos1 != std::string::npos && pos2 != std::string::npos && 
            pos3 != std::string::npos && pos4 != std::string::npos) {
            
            Contact c;
            c.id = line.substr(0, pos1);
            c.name = line.substr(pos1 + 1, pos2 - pos1 - 1);
            c.email = line.substr(pos2 + 1, pos3 - pos2 - 1);
            c.phone = line.substr(pos3 + 1, pos4 - pos3 - 1);
            c.category = line.substr(pos4 + 1);
            
            contacts.get().push_back(c);
        }
    }
    
    std::cout << "  Loaded " << contacts.get().size() << " contacts." << std::endl;
    return true;
end_code

/// @notice Clears all contacts
procedure(void, clearAll)
begin_code
    contacts.get().clear();
    std::cout << "  All contacts cleared." << std::endl;
end_code

} // namespace ContactStorage

/// @title Contact Manager Application
/// @author Lotus Framework Team
/// @notice Main application procedures
namespace ContactManagerApp {

/// @notice Displays the main menu
procedure(void, displayMenu)
begin_code
    std::cout << "\n";
    std::cout << "  ╔════════════════════════════════════╗" << std::endl;
    std::cout << "  ║     CONTACT MANAGEMENT SYSTEM      ║" << std::endl;
    std::cout << "  ╠════════════════════════════════════╣" << std::endl;
    std::cout << "  ║  1. Add Contact                    ║" << std::endl;
    std::cout << "  ║  2. List All Contacts              ║" << std::endl;
    std::cout << "  ║  3. Search by Name                 ║" << std::endl;
    std::cout << "  ║  4. Search by Category             ║" << std::endl;
    std::cout << "  ║  5. Update Contact                 ║" << std::endl;
    std::cout << "  ║  6. Delete Contact                 ║" << std::endl;
    std::cout << "  ║  7. Save to File                   ║" << std::endl;
    std::cout << "  ║  8. Load from File                 ║" << std::endl;
    std::cout << "  ║  9. Clear All Contacts             ║" << std::endl;
    std::cout << "  ║  0. Exit                           ║" << std::endl;
    std::cout << "  ╚════════════════════════════════════╝" << std::endl;
    std::cout << "\n  Enter choice: ";
end_code

/// @notice Gets user input for a contact
/// @return The new contact
procedure(Contact, getContactInput)
begin_code
    Contact c;
    c.id = ContactStorage::generateId();
    
    std::cout << "  Name: ";
    std::getline(std::cin, c.name);
    
    std::cout << "  Email: ";
    std::getline(std::cin, c.email);
    
    std::cout << "  Phone: ";
    std::getline(std::cin, c.phone);
    
    std::cout << "  Category (Family/Friend/Work/Other): ";
    std::getline(std::cin, c.category);
    
    if (c.category.empty()) {
        c.category = "Other";
    }
    
    return c;
end_code

/// @notice Gets a contact ID from user
/// @return The contact ID
procedure(std::string, getContactId)
begin_code
    std::string id;
    std::cout << "  Enter Contact ID: ";
    std::getline(std::cin, id);
    return id;
end_code

/// @notice Gets a search term from user
/// @return The search term
procedure(std::string, getSearchTerm)
begin_code
    std::string term;
    std::cout << "  Enter search term: ";
    std::getline(std::cin, term);
    return term;
end_code

/// @notice Displays search results
/// @param results The contacts to display
procedure(void, displayResults, const std::vector<Contact>& results)
begin_code
    if (results.empty()) {
        std::cout << "  No matches found." << std::endl;
        return;
    }
    
    std::cout << "  Found " << results.size() << " contact(s):" << std::endl;
    for (const auto& c : results) {
        std::cout << "  ---" << std::endl;
        c.display();
    }
end_code

/// @notice Main application loop
procedure(void, run)
begin_code
    ContactStorage::initialize();
    
    while (true) {
        displayMenu();
        
        std::string choiceStr;
        std::getline(std::cin, choiceStr);
        
        if (choiceStr.empty()) continue;
        
        char choice = choiceStr[0];
        
        switch (choice) {
            case '1': {  // Add
                std::cout << "\n  === ADD CONTACT ===" << std::endl;
                Contact c = getContactInput();
                ContactStorage::addContact(c);
                break;
            }
            
            case '2': {  // List
                std::cout << "\n  === ALL CONTACTS ===" << std::endl;
                ContactStorage::listAll();
                break;
            }
            
            case '3': {  // Search by name
                std::cout << "\n  === SEARCH BY NAME ===" << std::endl;
                std::string term = getSearchTerm();
                auto results = ContactStorage::findByName(term);
                displayResults(results);
                break;
            }
            
            case '4': {  // Search by category
                std::cout << "\n  === SEARCH BY CATEGORY ===" << std::endl;
                std::string category = getSearchTerm();
                auto results = ContactStorage::findByCategory(category);
                displayResults(results);
                break;
            }
            
            case '5': {  // Update
                std::cout << "\n  === UPDATE CONTACT ===" << std::endl;
                std::string id = getContactId();
                Contact* existing = ContactStorage::findById(id);
                if (existing) {
                    std::cout << "  Current contact:" << std::endl;
                    existing->display();
                    
                    std::cout << "\n  Enter new details (press Enter to keep current value):" << std::endl;
                    Contact c = getContactInput();
                    
                    if (c.name.empty()) c.name = existing->name;
                    if (c.email.empty()) c.email = existing->email;
                    if (c.phone.empty()) c.phone = existing->phone;
                    if (c.category.empty()) c.category = existing->category;
                    
                    ContactStorage::updateContact(id, c);
                } else {
                    std::cout << "  Contact not found." << std::endl;
                }
                break;
            }
            
            case '6': {  // Delete
                std::cout << "\n  === DELETE CONTACT ===" << std::endl;
                std::string id = getContactId();
                ContactStorage::deleteContact(id);
                break;
            }
            
            case '7': {  // Save
                std::cout << "\n  === SAVE TO FILE ===" << std::endl;
                ContactStorage::saveToFile();
                break;
            }
            
            case '8': {  // Load
                std::cout << "\n  === LOAD FROM FILE ===" << std::endl;
                ContactStorage::loadFromFile();
                break;
            }
            
            case '9': {  // Clear
                std::cout << "\n  === CLEAR ALL ===" << std::endl;
                std::cout << "  Are you sure? (y/n): ";
                std::string confirm;
                std::getline(std::cin, confirm);
                if (confirm == "y" || confirm == "Y") {
                    ContactStorage::clearAll();
                }
                break;
            }
            
            case '0':  // Exit
                std::cout << "\n  Saving before exit..." << std::endl;
                ContactStorage::saveToFile();
                std::cout << "  Goodbye!" << std::endl;
                return;
            
            default:
                std::cout << "  Invalid choice. Please try again." << std::endl;
        }
    }
end_code

} // namespace ContactManagerApp

/// @notice Creates sample contacts for demonstration
procedure(void, createSampleData)
begin_code
    std::cout << "  Creating sample contacts..." << std::endl;
    
    ContactStorage::addContact(Contact("C1001", "Alice Johnson", 
                                        "alice@email.com", "555-1234", "Family"));
    ContactStorage::addContact(Contact("C1002", "Bob Smith", 
                                        "bob@company.com", "555-5678", "Work"));
    ContactStorage::addContact(Contact("1003", "Carol Williams", 
                                        "carol@email.com", "555-9012", "Friend"));
    ContactStorage::addContact(Contact("C1004", "David Brown", 
                                        "david@company.com", "555-3456", "Work"));
    ContactStorage::addContact(Contact("C1005", "Eve Davis", 
                                        "eve@email.com", "555-7890", "Family"));
    
    std::cout << "  Created " << ContactStorage::count() << " sample contacts." << std::endl;
end_code

/// @notice Main application entry point with decorators
procedure(void, mainApp)
begin_code
    std::cout << "Starting Contact Management Application..." << std::endl;
    
    // Initialize with sample data
    ContactStorage::initialize();
    createSampleData();
    
    // Run the main application
    ContactManagerApp::run();
end_code

LCPP_MAIN("ContactManager", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Contact Management System");
    
    // Wrap the application with timing decorator
    auto timedApp = Lotus::make_timed(
        []() { mainApp(); },
        "ContactManagerApplication"
    );
    
    timedApp();
    
    Lotus::Procedures::printGoodbye("Contact Management System");
    
LCPP_MAIN_END
