/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 15: Structs
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates data structures in the LC++ framework
 * /// @dev Shows struct definition, initialization, and usage
 */

#include "lcpp/lcpp.hpp"

/// @title Person Data Structure
/// @author Lotus Framework Team
/// @notice Represents a person with basic information
struct Person {
    std::string name;
    int age;
    double height;  // in centimeters
    std::string email;
    
    /// @notice Default constructor
    Person() : name(""), age(0), height(0.0), email("") {}
    
    /// @notice Parameterized constructor
    Person(const std::string& n, int a, double h, const std::string& e)
        : name(n), age(a), height(h), email(e) {}
    
    /// @notice Displays person information
    procedure(void, display)
    begin_code
        std::cout << "  Name: " << name << std::endl;
        std::cout << "  Age: " << age << " years" << std::endl;
        std::cout << "  Height: " << height << " cm" << std::endl;
        std::cout << "  Email: " << email << std::endl;
    end_code
};

/// @title Point Data Structure
/// @author Lotus Framework Team
/// @notice Represents a 2D point
struct Point {
    int x;
    int y;
    
    /// @notice Default constructor
    Point() : x(0), y(0) {}
    
    /// @notice Parameterized constructor
    Point(int px, int py) : x(px), y(py) {}
    
    /// @notice Calculates distance from origin
    /// @return Euclidean distance
    procedure(double, distanceFromOrigin)
    begin_code
        return std::sqrt(static_cast<double>(x * x + y * y));
    end_code
    
    /// @notice Calculates distance to another point
    /// @param other The other point
    /// @return Euclidean distance
    procedure(double, distanceTo, const Point& other)
    begin_code
        int dx = x - other.x;
        int dy = y - other.y;
        return std::sqrt(static_cast<double>(dx * dx + dy * dy));
    end_code
};

/// @title Rectangle Data Structure
/// @author Lotus Framework Team
/// @notice Represents a rectangle with position and dimensions
struct Rectangle {
    Point topLeft;
    int width;
    int height;
    
    /// @notice Default constructor
    Rectangle() : topLeft(Point()), width(0), height(0) {}
    
    /// @notice Parameterized constructor
    Rectangle(Point tl, int w, int h) : topLeft(tl), width(w), height(h) {}
    
    /// @notice Calculates the area
    /// @return The area
    procedure(int, area)
    begin_code
        return width * height;
    end_code
    
    /// @notice Calculates the perimeter
    /// @return The perimeter
    procedure(int, perimeter)
    begin_code
        return 2 * (width + height);
    end_code
    
    /// @notice Checks if a point is inside the rectangle
    /// @param p The point to check
    /// @return True if inside
    procedure(bool, containsPoint, const Point& p)
    begin_code
        return p.x >= topLeft.x && 
               p.x <= topLeft.x + width &&
               p.y >= topLeft.y &&
               p.y <= topLeft.y + height;
    end_code
    
    /// @notice Displays rectangle information
    procedure(void, display)
    begin_code
        std::cout << "  Rectangle at (" << topLeft.x << ", " << topLeft.y << ")" << std::endl;
        std::cout << "  Dimensions: " << width << " x " << height << std::endl;
        std::cout << "  Area: " << area() << std::endl;
        std::cout << "  Perimeter: " << perimeter() << std::endl;
    end_code
};

/// @title Student Data Structure (extends Person concept)
/// @author Lotus Framework Team
/// @notice Represents a student with educational information
struct Student {
    std::string name;
    int age;
    std::string studentId;
    std::vector<std::string> courses;
    double gpa;
    
    /// @notice Default constructor
    Student() : name(""), age(0), studentId(""), courses(), gpa(0.0) {}
    
    /// @notice Parameterized constructor
    Student(const std::string& n, int a, const std::string& id, double g)
        : name(n), age(a), studentId(id), gpa(g) {}
    
    /// @notice Adds a course
    /// @param course The course name
    procedure(void, addCourse, const std::string& course)
    begin_code
        courses.push_back(course);
    end_code
    
    /// @notice Calculates the number of courses
    /// @return Course count
    procedure(int, courseCount)
    begin_code
        return static_cast<int>(courses.size());
    end_code
    
    /// @notice Checks if enrolled in a course
    /// @param course The course name
    /// @return True if enrolled
    procedure(bool, isEnrolledIn, const std::string& course)
    begin_code
        for (const auto& c : courses) {
            if (c == course) return true;
        }
        return false;
    end_code
    
    /// @notice Displays student information
    procedure(void, display)
    begin_code
        std::cout << "  Name: " << name << std::endl;
        std::cout << "  Age: " << age << std::endl;
        std::cout << "  Student ID: " << studentId << std::endl;
        std::cout << "  GPA: " << gpa << std::endl;
        std::cout << "  Courses (" << courseCount() << "): ";
        for (size_t i = 0; i < courses.size(); i++) {
            std::cout << courses[i];
            if (i < courses.size() - 1) std::cout << ", ";
        }
        std::cout << std::endl;
    end_code
};

/// @title Product Data Structure
/// @author Lotus Framework Team
/// @notice Represents a product in an inventory system
struct Product {
    std::string name;
    std::string sku;
    double price;
    int quantity;
    
    /// @notice Default constructor
    Product() : name(""), sku(""), price(0.0), quantity(0) {}
    
    /// @notice Parameterized constructor
    Product(const std::string& n, const std::string& s, double p, int q)
        : name(n), sku(s), price(p), quantity(q) {}
    
    /// @notice Calculates inventory value
    /// @return Total value
    procedure(double, inventoryValue)
    begin_code
        return price * quantity;
    end_code
    
    /// @notice Applies a discount
    /// @param percent The discount percentage
    procedure(void, applyDiscount, double percent)
    begin_code
        price = price * (1.0 - percent / 100.0);
    end_code
    
    /// @notice Adds stock
    /// @param amount The amount to add
    procedure(void, addStock, int amount)
    begin_code
        quantity += amount;
    end_code
    
    /// @notice Removes stock
    /// @param amount The amount to remove
    /// @return True if successful
    procedure(bool, removeStock, int amount)
    begin_code
        if (amount > quantity) return false;
        quantity -= amount;
        return true;
    end_code
    
    /// @notice Displays product information
    procedure(void, display)
    begin_code
        std::cout << "  Product: " << name << std::endl;
        std::cout << "  SKU: " << sku << std::endl;
        std::cout << "  Price: $" << std::fixed << std::setprecision(2) << price << std::endl;
        std::cout << "  Quantity: " << quantity << std::endl;
        std::cout << "  Inventory Value: $" << inventoryValue() << std::endl;
    end_code
};

/// @notice Demonstrates struct operations
procedure(void, demonstrateStructs)
begin_code
    LCPP_SECTION("Person Struct")
    
    Person person1("Alice Smith", 30, 165.0, "alice@email.com");
    std::cout << "  Person 1:" << std::endl;
    person1.display();
    
    std::cout << "\n  Person 2 (default):" << std::endl;
    Person person2;
    person2.display();
    
    LCPP_SECTION("Point Struct")
    
    Point p1(3, 4);
    Point p2(7, 1);
    
    std::cout << "  Point 1: (" << p1.x << ", " << p1.y << ")" << std::endl;
    std::cout << "  Point 2: (" << p2.x << ", " << p2.y << ")" << std::endl;
    std::cout << "  Distance from origin (3,4): " << p1.distanceFromOrigin() << std::endl;
    std::cout << "  Distance between points: " << p1.distanceTo(p2) << std::endl;
    
    LCPP_SECTION("Rectangle Struct")
    
    Rectangle rect(Point(0, 0), 10, 5);
    std::cout << "  Rectangle:" << std::endl;
    rect.display();
    
    Point inside(5, 2);
    Point outside(15, 10);
    std::cout << "  Point (5,2) inside: " << (rect.containsPoint(inside) ? "yes" : "no") << std::endl;
    std::cout << "  Point (15,10) inside: " << (rect.containsPoint(outside) ? "yes" : "no") << std::endl;
    
    LCPP_SECTION("Student Struct")
    
    Student student1("Bob Johnson", 20, "S12345", 3.75);
    student1.addCourse("Introduction to Programming");
    student1.addCourse("Data Structures");
    student1.addCourse("Algorithms");
    
    std::cout << "  Student 1:" << std::endl;
    student1.display();
    std::cout << "  Enrolled in 'Data Structures': " 
              << (student1.isEnrolledIn("Data Structures") ? "yes" : "no") << std::endl;
    
    LCPP_SECTION("Product Struct")
    
    Product product1("Laptop", "ELEC-001", 999.99, 10);
    std::cout << "  Initial:" << std::endl;
    product1.display();
    
    product1.applyDiscount(10.0);
    std::cout << "\n  After 10% discount:" << std::endl;
    product1.display();
    
    product1.addStock(5);
    product1.removeStock(3);
    std::cout << "\n  After adding 5 and removing 3:" << std::endl;
    product1.display();
end_code

LCPP_MAIN("StructsDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Structs Example");
    
    demonstrateStructs();
    
    Lotus::Procedures::printGoodbye("Structs Example");
    
LCPP_MAIN_END
