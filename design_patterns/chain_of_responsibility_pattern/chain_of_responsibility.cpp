/*
 * C++20 责任链模式（Chain of Responsibility Pattern）演示程序
 * 
 * 责任链模式讲解：
 * 责任链模式是一种行为型设计模式，它允许多个对象都有机会处理请求，从而避免请求的发送者和接收者之间的耦合关系。
 * 将这些对象连接成一条链，并沿着这条链传递该请求，直到有一个对象处理它为止。
 * 
 * 责任链模式的主要角色：
 * - Handler（抽象处理者）：定义了处理请求的接口，通常包含一个指向下一个处理者的引用。
 * - ConcreteHandler（具体处理者）：实现了抽象处理者接口，判断自己是否能够处理请求，如果能够处理就处理它，
 *   否则将请求传递给链中的下一个处理者。
 * - Client（客户端）：创建请求并将其发送到链上的第一个处理者，不关心请求的具体处理过程。
 * 
 * 责任链模式的工作原理：
 * 1. 客户端创建一个请求对象，并将其发送给链中的第一个处理者。
 * 2. 每个处理者依次检查自己是否能够处理该请求。
 * 3. 如果处理者能够处理请求，则处理它并返回结果；否则将请求传递给链中的下一个处理者。
 * 4. 如果链中的所有处理者都不能处理请求，则请求可能会被忽略或返回一个默认响应。
 * 
 * 责任链模式的应用场景：
 * - 当有多个对象可以处理同一请求，且具体哪个对象处理请求在运行时决定。
 * - 当希望在不明确指定接收者的情况下，向多个对象中的一个提交请求。
 * - 当需要动态指定处理请求的对象集合。
 * 
 * 责任链模式的优点：
 * - 降低了请求的发送者和接收者之间的耦合关系。
 * - 提高了系统的灵活性，可以动态地调整链中的处理者顺序或增减处理者。
 * - 增强了系统的可扩展性，可以方便地添加新的处理者。
 * 
 * 责任链模式的缺点：
 * - 请求可能会被链中的所有处理者都忽略，导致请求无法得到处理。
 * - 系统性能可能会受到影响，因为请求需要在链中传递，直到找到合适的处理者。
 * - 调试和维护可能比较困难，因为请求的处理过程分散在多个处理者中。
 * 
 * 以下程序演示了一个采购审批系统，不同级别的管理者有不同的审批权限。
 */

#include <iostream>
#include <string>
#include <memory>
#include <vector>

// 设置控制台输出为UTF-8编码，确保中文正常显示
#ifdef _WIN32
#include <windows.h>
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}
#else
void setupConsole() {
    // 在非Windows系统上，通常默认支持UTF-8
}
#endif

// 采购请求类
class PurchaseRequest {
private:
    double amount;     // 采购金额
    std::string purpose; // 采购目的
    int id;            // 请求ID

public:
    // 构造函数
    PurchaseRequest(double amount, std::string purpose, int id) 
        : amount(amount), purpose(std::move(purpose)), id(id) {}

    // 获取采购金额
    double getAmount() const { return amount; }

    // 获取采购目的
    const std::string& getPurpose() const { return purpose; }

    // 获取请求ID
    int getId() const { return id; }
};

// 抽象处理者类
class Approver {
protected:
    std::string name;               // 处理者名称
    std::shared_ptr<Approver> nextApprover; // 下一个处理者

public:
    // 构造函数
    explicit Approver(std::string name) : name(std::move(name)), nextApprover(nullptr) {}

    // 虚析构函数
    virtual ~Approver() = default;

    // 设置下一个处理者
    void setNextApprover(std::shared_ptr<Approver> approver) {
        nextApprover = std::move(approver);
    }

    // 处理请求的抽象方法
    virtual void processRequest(const PurchaseRequest& request) = 0;

    // 获取处理者名称
    const std::string& getName() const { return name; }
};

// 模板化的具体处理者，支持不同角色和审批限额
template <typename RoleType>
class ApproverImpl : public Approver {
private:
    static constexpr double APPROVAL_LIMIT = RoleType::APPROVAL_LIMIT;
    static constexpr auto ROLE_NAME = RoleType::ROLE_NAME;
    static constexpr auto NEXT_ROLE_NAME = RoleType::NEXT_ROLE_NAME;

public:
    // 构造函数
    explicit ApproverImpl(std::string name) : Approver(std::move(name)) {}

    // 处理请求
    void processRequest(const PurchaseRequest& request) override {
        if (request.getAmount() <= APPROVAL_LIMIT) {
            // 当前处理者可以审批
            std::cout << "[" << ROLE_NAME << "] " << getName() 
                      << " 批准了请求ID: " << request.getId() 
                      << "，采购目的: " << request.getPurpose() 
                      << "，金额: " << request.getAmount() << "元\n";
        } else if (nextApprover) {
            // 超过审批限额，传递给下一个处理者
            std::cout << "[" << ROLE_NAME << "] " << getName() 
                      << " 无法批准请求ID: " << request.getId() 
                      << "，金额: " << request.getAmount() << "元，传递给" << NEXT_ROLE_NAME << "\n";
            nextApprover->processRequest(request);
        } else {
            // 没有下一个处理者，请求无法处理
            std::cout << "[" << ROLE_NAME << "] " << getName() 
                      << " 无法批准请求ID: " << request.getId() 
                      << "，金额: " << request.getAmount() << "元，且没有更高权限的处理者\n";
        }
    }
};

// 团队领导角色配置
struct TeamLeaderRole {
    static constexpr double APPROVAL_LIMIT = 1000.0; // 审批限额：1000元
    static constexpr auto ROLE_NAME = "团队领导";
    static constexpr auto NEXT_ROLE_NAME = "部门经理";
};

// 部门经理角色配置
struct DepartmentManagerRole {
    static constexpr double APPROVAL_LIMIT = 5000.0; // 审批限额：5000元
    static constexpr auto ROLE_NAME = "部门经理";
    static constexpr auto NEXT_ROLE_NAME = "总经理";
};

// 总经理角色配置
struct GeneralManagerRole {
    static constexpr double APPROVAL_LIMIT = 10000.0; // 审批限额：10000元
    static constexpr auto ROLE_NAME = "总经理";
    static constexpr auto NEXT_ROLE_NAME = "";
};

// 类型别名，提高代码可读性
typedef ApproverImpl<TeamLeaderRole> TeamLeader;
typedef ApproverImpl<DepartmentManagerRole> DepartmentManager;
typedef ApproverImpl<GeneralManagerRole> GeneralManager;

int main() {
    setupConsole();

    std::cout << "=== C++20 责任链模式演示（采购审批系统）===\n" << std::endl;

    // 创建处理者
    auto teamLeader = std::make_shared<TeamLeader>("张三");
    auto deptManager = std::make_shared<DepartmentManager>("李四");
    auto generalManager = std::make_shared<GeneralManager>("王五");

    // 设置责任链
    teamLeader->setNextApprover(deptManager);
    deptManager->setNextApprover(generalManager);

    // 创建采购请求
    std::vector<PurchaseRequest> requests = {
        PurchaseRequest(500.0, "购买办公用品", 1),
        PurchaseRequest(2500.0, "购买新电脑", 2),
        PurchaseRequest(8000.0, "购买服务器", 3),
        PurchaseRequest(15000.0, "购买办公设备", 4)
    };

    // 处理请求
    for (const auto& request : requests) {
        std::cout << "\n新的采购请求：" << std::endl;
        std::cout << "请求ID: " << request.getId() << "，目的: " << request.getPurpose() << "，金额: " << request.getAmount() << "元\n";
        std::cout << "审批流程：" << std::endl;
        teamLeader->processRequest(request);
    }

    std::cout << "\n=== 演示结束 ===\n";

    return 0;
}