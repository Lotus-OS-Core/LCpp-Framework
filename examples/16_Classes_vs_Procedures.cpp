/*
 * SPDX-License-Identifier: MIT
 * pragma lcpp ^0.7.43
 *
 * /// @title Example 16: Classes vs Procedures
 * /// @author Lotus Framework Team
 * /// @notice Demonstrates mixing OOP with procedural style in LC++
 * /// @dev Shows when to use classes vs procedures
 */

#include "lcpp/lcpp.hpp"

/// @title Bank Account (Procedural Approach)
/// @author Lotus Framework Team
/// @notice Demonstrates procedural bank account management
namespace BankAccountProc {

/// @notice Account data structure
struct AccountData {
    std::string accountNumber;
    std::string holderName;
    double balance;
};

/// @notice Creates a new account
/// @param accNumber The account number
/// @param holder The holder name
/// @param initialBalance The initial balance
/// @return The account data
procedure(AccountData, createAccount, const std::string& accNumber, 
          const std::string& holder, double initialBalance)
begin_code
    AccountData account;
    account.accountNumber = accNumber;
    account.holderName = holder;
    account.balance = initialBalance;
    return account;
end_code

/// @notice Deposits money into an account
/// @param account The account reference
/// @param amount The amount to deposit
procedure(void, deposit, AccountData& account, double amount)
begin_code
    if (amount > 0) {
        account.balance += amount;
    }
end_code

/// @notice Withdraws money from an account
/// @param account The account reference
/// @param amount The amount to withdraw
/// @return True if successful
procedure(bool, withdraw, AccountData& account, double amount)
begin_code
    if (amount > 0 && amount <= account.balance) {
        account.balance -= amount;
        return true;
    }
    return false;
end_code

/// @notice Gets the account balance
/// @param account The account
/// @return The balance
procedure(double, getBalance, const AccountData& account)
begin_code
    return account.balance;
end_code

/// @notice Displays account information
/// @param account The account
procedure(void, display, const AccountData& account)
begin_code
    std::cout << "  Account: " << account.accountNumber << std::endl;
    std::cout << "  Holder: " << account.holderName << std::endl;
    std::cout << "  Balance: $" << std::fixed << std::setprecision(2) 
              << account.balance << std::endl;
end_code

} // namespace BankAccountProc

/// @title Bank Account (OOP Approach)
/// @author Lotus Framework Team
/// @notice Demonstrates class-based bank account management
class BankAccount {
private:
    std::string m_accountNumber;
    std::string m_holderName;
    double m_balance;
    
public:
    /// @notice Constructor
    BankAccount(const std::string& accNumber, const std::string& holder, double initialBalance)
        : m_accountNumber(accNumber), m_holderName(holder), m_balance(initialBalance) {}
    
    /// @notice Gets the account number
    /// @return The account number
    std::string getAccountNumber() const { return m_accountNumber; }
    
    /// @notice Gets the holder name
    /// @return The holder name
    std::string getHolderName() const { return m_holderName; }
    
    /// @notice Gets the balance
    /// @return The balance
    double getBalance() const { return m_balance; }
    
    /// @notice Deposits money
    /// @param amount The amount to deposit
    void deposit(double amount) {
        if (amount > 0) {
            m_balance += amount;
        }
    }
    
    /// @notice Withdraws money
    /// @param amount The amount to withdraw
    /// @return True if successful
    bool withdraw(double amount) {
        if (amount > 0 && amount <= m_balance) {
            m_balance -= amount;
            return true;
        }
        return false;
    }
    
    /// @notice Displays account information
    void display() const {
        std::cout << "  Account: " << m_accountNumber << std::endl;
        std::cout << "  Holder: " << m_holderName << std::endl;
        std::cout << "  Balance: $" << std::fixed << std::setprecision(2) << m_balance << std::endl;
    }
};

/// @title Counter (Procedural Approach)
/// @author Lotus Framework Team
/// @notice Demonstrates procedural counter management
namespace CounterProc {

/// @notice Creates a new counter
/// @param initialValue The starting value
/// @return The counter value
procedure(int, createCounter, int initialValue)
begin_code
    return initialValue;
end_code

/// @notice Increments a counter
/// @param counter Reference to the counter
procedure(void, increment, int& counter)
begin_code
    counter++;
end_code

/// @notice Decrements a counter
/// @param counter Reference to the counter
procedure(void, decrement, int& counter)
begin_code
    counter--;
end_code

/// @notice Resets a counter
/// @param counter Reference to the counter
/// @param value The new value
procedure(void, reset, int& counter, int value)
begin_code
    counter = value;
end_code

} // namespace CounterProc

/// @title Counter (OOP Approach)
/// @author Lotus Framework Team
/// @notice Demonstrates class-based counter
class Counter {
private:
    int m_value;
    
public:
    /// @notice Constructor
    Counter(int initialValue = 0) : m_value(initialValue) {}
    
    /// @notice Gets the current value
    /// @return The value
    int getValue() const { return m_value; }
    
    /// @notice Increments the counter
    void increment() { m_value++; }
    
    /// @notice Decrements the counter
    void decrement() { m_value--; }
    
    /// @notice Resets the counter
    /// @param value The new value
    void reset(int value = 0) { m_value = value; }
    
    /// @notice Converts to int
    operator int() const { return m_value; }
};

/// @title Data Processor (Hybrid Approach)
/// @author Lotus Framework Team
/// @notice Demonstrates mixing procedures with classes
class DataProcessor {
private:
    std::string m_name;
    std::vector<int> m_data;
    
public:
    /// @notice Constructor
    DataProcessor(const std::string& name) : m_name(name) {}
    
    /// @notice Gets the processor name
    /// @return The name
    std::string getName() const { return m_name; }
    
    /// @notice Adds data using a procedure
    /// @param value The value to add
    procedure(void, addData, int value)
    begin_code
        m_data.push_back(value);
    end_code
    
    /// @notice Calculates sum using procedure
    /// @return The sum
    procedure(int, calculateSum)
    begin_code
        int sum = 0;
        for (int val : m_data) {
            sum += val;
        }
        return sum;
    end_code
    
    /// @notice Calculates average
    /// @return The average
    procedure(double, calculateAverage)
    begin_code
        if (m_data.empty()) return 0.0;
        return static_cast<double>(calculateSum()) / m_data.size();
    end_code
    
    /// @notice Gets the data size
    /// @return The size
    size_t size() const { return m_data.size(); }
    
    /// @notice Clears all data
    void clear() { m_data.clear(); }
    
    /// @notice Displays processor information
    procedure(void, display)
    begin_code
        std::cout << "  Processor: " << m_name << std::endl;
        std::cout << "  Data size: " << size() << std::endl;
        if (!m_data.empty()) {
            std::cout << "  Sum: " << calculateSum() << std::endl;
            std::cout << "  Average: " << std::fixed << std::setprecision(2) 
                      << calculateAverage() << std::endl;
        }
    end_code
};

/// @notice Demonstrates OOP vs procedural comparison
procedure(void, demonstrateComparison)
begin_code
    LCPP_SECTION("Bank Account - Procedural")
    
    auto account1 = BankAccountProc::createAccount("123456", "Alice", 1000.0);
    BankAccountProc::display(account1);
    
    BankAccountProc::deposit(account1, 500.0);
    BankAccountProc::withdraw(account1, 200.0);
    std::cout << "  After deposit and withdrawal:" << std::endl;
    BankAccountProc::display(account1);
    
    LCPP_SECTION("Bank Account - OOP")
    
    BankAccount account2("789012", "Bob", 1000.0);
    account2.display();
    
    account2.deposit(500.0);
    account2.withdraw(200.0);
    std::cout << "  After deposit and withdrawal:" << std::endl;
    account2.display();
    
    LCPP_SECTION("Counter - Procedural")
    
    int counter1 = CounterProc::createCounter(10);
    std::cout << "  Initial: " << counter1 << std::endl;
    CounterProc::increment(counter1);
    CounterProc::increment(counter1);
    std::cout << "  After 2 increments: " << counter1 << std::endl;
    CounterProc::decrement(counter1);
    std::cout << "  After 1 decrement: " << counter1 << std::endl;
    
    LCPP_SECTION("Counter - OOP")
    
    Counter counter2(10);
    std::cout << "  Initial: " << counter2.getValue() << std::endl;
    counter2.increment();
    counter2.increment();
    std::cout << "  After 2 increments: " << counter2.getValue() << std::endl;
    counter2.decrement();
    std::cout << "  After 1 decrement: " << counter2.getValue() << std::endl;
    
    LCPP_SECTION("Hybrid Approach (Procedures in Class)")
    
    DataProcessor processor("TestProcessor");
    processor.addData(10);
    processor.addData(20);
    processor.addData(30);
    processor.addData(40);
    processor.addData(50);
    processor.display();
end_code

LCPP_MAIN("ClassesProceduresDemo", "Lotus Team", "0.7.43")
    
    Lotus::Procedures::printWelcome("Classes vs Procedures Example");
    
    demonstrateComparison();
    
    Lotus::Procedures::printGoodbye("Classes vs Procedures Example");
    
LCPP_MAIN_END
