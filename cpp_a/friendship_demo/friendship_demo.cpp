#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <mutex>

// 前向声明
class BankAccount;

// 1. 审计日志类，演示友元函数
class AuditLog {
private:
    std::vector<std::string> logs;
    mutable std::mutex mtx;  // mutable允许在const方法中修改

public:
    void log_transaction(const BankAccount& account, const std::string& action);
    
    void display_logs() const {
        std::lock_guard<std::mutex> lock(mtx);
        std::cout << "\n=== Audit Logs ===" << std::endl;
        for (const auto& log : logs) {
            std::cout << log << std::endl;
        }
        std::cout << "==================\n" << std::endl;
    }
};

// 前向声明
class BankManager;

// 2. 演示友元类和友元函数的银行账户类
class BankAccount {
private:
    std::string account_number;
    double balance;
    std::string owner;
    mutable std::mutex mtx;  // 用于线程安全

    // 私有成员函数，只有友元可以访问
    void deduct_fee(double fee) {
        balance -= fee;
    }

public:
    BankAccount(std::string acc_num, std::string acc_owner, double initial_balance)
        : account_number(std::move(acc_num)), 
          owner(std::move(acc_owner)), 
          balance(initial_balance) {}

    // 公共接口
    void deposit(double amount) {
        std::lock_guard<std::mutex> lock(mtx);
        if (amount > 0) {
            balance += amount;
            std::cout << "Deposited: $" << amount << ", New balance: $" << balance << std::endl;
        }
    }

    bool withdraw(double amount) {
        std::lock_guard<std::mutex> lock(mtx);
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            std::cout << "Withdrew: $" << amount << ", New balance: $" << balance << std::endl;
            return true;
        }
        std::cout << "Insufficient funds for withdrawal of $" << amount << std::endl;
        return false;
    }

    // 只允许查看余额，不允许修改
    double get_balance() const {
        std::lock_guard<std::mutex> lock(mtx);
        return balance;
    }

    // 声明友元类 - BankManager可以访问所有私有成员
    friend class BankManager;
    
    // 声明友元函数 - AuditLog::log_transaction可以访问私有成员
    friend void AuditLog::log_transaction(const BankAccount& account, const std::string& action);
    
    // 声明友元函数 - 全局函数可以访问私有成员
    friend std::ostream& operator<<(std::ostream& os, const BankAccount& account);
};

// 友元函数实现 - 可以访问BankAccount的私有成员
void AuditLog::log_transaction(const BankAccount& account, const std::string& action) {
    std::lock_guard<std::mutex> lock(mtx);
    // 直接访问BankAccount的私有成员
    logs.push_back(action + ": Account " + account.account_number + ", Owner: " + account.owner + ", Balance: $" + std::to_string(account.balance));
}

// 3. 银行经理类，演示友元类
class BankManager {
private:
    std::string manager_id;
    AuditLog& audit_log;

public:
    BankManager(std::string id, AuditLog& log)
        : manager_id(std::move(id)), audit_log(log) {}

    // 友元类可以访问BankAccount的所有私有成员
    void apply_annual_fee(BankAccount& account, double fee) {
        std::lock_guard<std::mutex> lock(account.mtx);  // 可以访问私有mutex
        account.deduct_fee(fee);  // 可以调用私有成员函数
        std::cout << "Manager " << manager_id << " applied annual fee of $" << fee 
                  << " to account " << account.account_number << std::endl;
        
        // 记录审计日志
        audit_log.log_transaction(account, "Annual Fee Applied");
    }

    void update_account_owner(BankAccount& account, std::string new_owner) {
        std::lock_guard<std::mutex> lock(account.mtx);
        account.owner = std::move(new_owner);  // 直接修改私有成员
        std::cout << "Manager " << manager_id << " updated owner for account " << account.account_number << std::endl;
        
        audit_log.log_transaction(account, "Owner Updated");
    }

    // 查看完整账户信息（包括私有成员）
    void view_full_account_info(const BankAccount& account) const {
        std::lock_guard<std::mutex> lock(account.mtx);
        std::cout << "\n=== Full Account Info (Manager Access) ===" << std::endl;
        std::cout << "Account Number: " << account.account_number << std::endl;
        std::cout << "Owner: " << account.owner << std::endl;
        std::cout << "Balance: $" << account.balance << std::endl;
        std::cout << "=========================================\n" << std::endl;
    }
};

// 全局友元函数实现 - 重载输出运算符
std::ostream& operator<<(std::ostream& os, const BankAccount& account) {
    // 可以访问私有成员
    return os << "BankAccount{Number: " << account.account_number 
              << ", Owner: " << account.owner 
              << ", Balance: $" << account.balance << "}";
}

// 4. 演示友元函数在运算符重载中的应用
class Point {
private:
    double x, y;

public:
    Point(double x = 0.0, double y = 0.0) : x(x), y(y) {}

    // 友元函数用于重载加法运算符
    friend Point operator+(const Point& p1, const Point& p2);
    
    // 友元函数用于重载减法运算符
    friend Point operator-(const Point& p1, const Point& p2);
    
    // 友元函数用于计算两点之间的距离
    friend double distance(const Point& p1, const Point& p2);
    
    // 友元函数用于重载输出运算符
    friend std::ostream& operator<<(std::ostream& os, const Point& p);

    // 公共方法
    void set_coordinates(double new_x, double new_y) {
        x = new_x;
        y = new_y;
    }
};

// 友元函数实现
Point operator+(const Point& p1, const Point& p2) {
    return Point(p1.x + p2.x, p1.y + p2.y);
}

Point operator-(const Point& p1, const Point& p2) {
    return Point(p1.x - p2.x, p1.y - p2.y);
}

double distance(const Point& p1, const Point& p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return std::sqrt(dx * dx + dy * dy);
}

std::ostream& operator<<(std::ostream& os, const Point& p) {
    return os << "Point(" << p.x << ", " << p.y << ")";
}

// 5. 主函数，演示所有友元特性
int main() {
    std::cout << "=== C++20 Friendship Features Demonstration ===\n\n";

    // 演示1: 友元类和友元函数（银行账户示例）
    std::cout << "1. Bank Account Example (Friend Class & Friend Functions)\n";
    std::cout << "---------------------------------------------------\n";
    
    AuditLog audit_log;
    BankAccount account1("ACC123", "John Doe", 1000.0);
    BankManager manager("MGR001", audit_log);
    
    // 普通用户操作
    account1.deposit(500.0);
    account1.withdraw(200.0);
    
    // 通过友元函数访问
    std::cout << "Account info via friend operator<<: " << account1 << std::endl;
    
    // 银行经理操作（通过友元类）
    manager.view_full_account_info(account1);
    manager.apply_annual_fee(account1, 50.0);
    manager.update_account_owner(account1, "Jane Smith");
    manager.view_full_account_info(account1);
    
    // 显示审计日志
    audit_log.display_logs();

    // 演示2: 友元函数用于运算符重载（Point类）
    std::cout << "\n2. Point Class Example (Friend Functions for Operator Overloading)\n";
    std::cout << "---------------------------------------------------------------\n";
    
    Point p1(1.0, 2.0);
    Point p2(3.0, 4.0);
    
    std::cout << "p1: " << p1 << std::endl;
    std::cout << "p2: " << p2 << std::endl;
    
    // 使用友元函数进行运算
    Point p3 = p1 + p2;
    Point p4 = p1 - p2;
    double dist = distance(p1, p2);
    
    std::cout << "p1 + p2: " << p3 << std::endl;
    std::cout << "p1 - p2: " << p4 << std::endl;
    std::cout << "Distance between p1 and p2: " << dist << std::endl;

    // 演示3: 友元的使用场景总结
    std::cout << "\n3. Friendship Usage Scenarios\n";
    std::cout << "-----------------------------\n";
    std::cout << "1. Operator Overloading: Allows natural syntax for user-defined types\n";
    std::cout << "2. Controlled Access: BankManager has privileged access while maintaining encapsulation\n";
    std::cout << "3. Audit and Logging: AuditLog can access internal state without exposing it publicly\n";
    std::cout << "4. Helper Functions: Distance calculation can access private coordinates\n";
    std::cout << "5. Class Relationships: Friendships can model close relationships between classes\n";

    std::cout << "\n=== Demonstration Complete ===\n";
    return 0;
}