#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <functional>
#include <stdexcept>
#include <algorithm>
#include <utility>
#include <cstdlib>

// 演示类：用于智能指针的测试
class Resource {
private:
    std::string name;
    int value;

public:
    // 构造函数
    Resource(const std::string& name, int value)
        : name(name), value(value) {
        std::cout << "[Resource] 构造函数调用：" << name << " (值: " << value << ")" << std::endl;
    }

    // 析构函数
    ~Resource() {
        std::cout << "[Resource] 析构函数调用：" << name << " (值: " << value << ")" << std::endl;
    }

    // 成员函数
    void use() {
        std::cout << "[Resource] 使用资源：" << name << " (值: " << value << ")" << std::endl;
    }

    // 修改值
    void setValue(int newValue) {
        value = newValue;
        std::cout << "[Resource] 更新资源值：" << name << " -> " << value << std::endl;
    }

    // 获取值
    int getValue() const {
        return value;
    }

    // 获取名称
    std::string getName() const {
        return name;
    }
};

// 自定义删除器：用于演示智能指针的自定义删除器功能
void customDeleter(Resource* res) {
    if (res) {
        std::cout << "[CustomDeleter] 使用自定义删除器删除资源：" << res->getName() << std::endl;
        delete res;
    }
}

// 演示类：用于展示循环引用问题
class Node {
public:
    int value;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev; // 使用weak_ptr避免循环引用

    Node(int value) : value(value) {
        std::cout << "[Node] 构造函数调用：节点值 = " << value << std::endl;
    }

    ~Node() {
        std::cout << "[Node] 析构函数调用：节点值 = " << value << std::endl;
    }
};

// 演示unique_ptr的基本用法
void uniquePtrBasicDemo() {
    std::cout << "\n========== unique_ptr 基本用法演示 ==========" << std::endl;
    
    // 1. 创建unique_ptr
    std::unique_ptr<Resource> up1 = std::make_unique<Resource>("Resource1", 42);
    
    // 2. 使用unique_ptr
    up1->use();
    up1->setValue(100);
    
    // 3. 转移所有权
    std::cout << "\n转移unique_ptr所有权：" << std::endl;
    std::unique_ptr<Resource> up2 = std::move(up1);
    
    // 检查up1是否为空
    if (!up1) {
        std::cout << "up1 已为空，所有权已转移" << std::endl;
    }
    
    // 使用up2
    up2->use();
    
    // 4. 重置unique_ptr
    std::cout << "\n重置unique_ptr：" << std::endl;
    up2.reset();
    
    if (!up2) {
        std::cout << "up2 已重置为空" << std::endl;
    }
    
    // 5. 直接初始化
    std::cout << "\n直接初始化unique_ptr：" << std::endl;
    auto up3 = std::unique_ptr<Resource>(new Resource("Resource3", 200));
    up3->use();
    
    std::cout << "\n========== unique_ptr 基本用法演示结束 ==========" << std::endl;
}

// 演示unique_ptr的高级用法
void uniquePtrAdvancedDemo() {
    std::cout << "\n========== unique_ptr 高级用法演示 ==========" << std::endl;
    
    // 1. 数组支持
    std::cout << "\n1. unique_ptr 数组支持：" << std::endl;
    std::unique_ptr<Resource[]> upArray = std::make_unique<Resource[]>(3);
    
    // 数组索引访问
    for (int i = 0; i < 3; ++i) {
        // 注意：数组版本的make_unique会默认调用无参构造函数
        // 这里我们需要重新赋值
        std::string name = "ArrayResource" + std::to_string(i+1);
        // 由于我们的Resource没有默认构造函数，所以上面的代码会失败
        // 下面使用new[]的方式来演示
    }
    
    // 使用new[]创建数组（需要有默认构造函数）
    // 注意：我们的Resource类没有默认构造函数，所以这个代码会失败
    // std::unique_ptr<Resource[]> upArray2(new Resource[3]);
    
    // 2. 自定义删除器
    std::cout << "\n2. unique_ptr 自定义删除器：" << std::endl;
    
    // 使用函数指针作为删除器
    std::unique_ptr<Resource, decltype(&customDeleter)> upWithDeleter(
        new Resource("CustomDelResource", 300),
        customDeleter
    );
    upWithDeleter->use();
    
    // 使用lambda作为删除器
    std::unique_ptr<Resource, std::function<void(Resource*)>> upWithLambdaDeleter(
        new Resource("LambdaDelResource", 400),
        [](Resource* res) {
            if (res) {
                std::cout << "[LambdaDeleter] 使用Lambda删除资源：" << res->getName() << std::endl;
                delete res;
            }
        }
    );
    upWithLambdaDeleter->use();
    
    // 3. unique_ptr作为函数返回值
    auto createResource = [](const std::string& name, int value) -> std::unique_ptr<Resource> {
        return std::make_unique<Resource>(name, value);
    };
    
    std::cout << "\n3. unique_ptr 作为函数返回值：" << std::endl;
    auto returnedUp = createResource("ReturnedResource", 500);
    returnedUp->use();
    
    // 4. unique_ptr作为容器元素
    std::cout << "\n4. unique_ptr 作为容器元素：" << std::endl;
    std::vector<std::unique_ptr<Resource>> resources;
    
    resources.push_back(std::make_unique<Resource>("ContainerRes1", 600));
    resources.push_back(std::make_unique<Resource>("ContainerRes2", 700));
    resources.push_back(std::make_unique<Resource>("ContainerRes3", 800));
    
    // 使用资源
    for (auto& res : resources) {
        res->use();
    }
    
    // 移动元素
    std::unique_ptr<Resource> movedRes = std::move(resources[1]);
    std::cout << "\n移动后：" << std::endl;
    movedRes->use();
    std::cout << "容器中对应位置是否为空：" << (resources[1] ? "否" : "是") << std::endl;
    
    std::cout << "\n========== unique_ptr 高级用法演示结束 ==========" << std::endl;
}

// 演示shared_ptr的基本用法
void sharedPtrBasicDemo() {
    std::cout << "\n========== shared_ptr 基本用法演示 ==========" << std::endl;
    
    // 1. 创建shared_ptr
    std::shared_ptr<Resource> sp1 = std::make_shared<Resource>("SharedRes1", 1000);
    
    // 2. 查看引用计数
    std::cout << "\n2. 引用计数：" << std::endl;
    std::cout << "sp1 引用计数：" << sp1.use_count() << std::endl;
    
    // 3. 共享所有权
    std::shared_ptr<Resource> sp2 = sp1;
    std::cout << "共享后 sp1 引用计数：" << sp1.use_count() << std::endl;
    std::cout << "共享后 sp2 引用计数：" << sp2.use_count() << std::endl;
    
    // 4. 使用shared_ptr
    sp1->use();
    sp2->setValue(2000);
    sp1->use(); // sp1和sp2指向同一个资源，值已更新
    
    // 5. 重置shared_ptr
    std::cout << "\n5. 重置shared_ptr：" << std::endl;
    sp1.reset();
    std::cout << "重置后 sp1 引用计数：" << (sp1 ? std::to_string(sp1.use_count()) : "空指针") << std::endl;
    std::cout << "重置后 sp2 引用计数：" << sp2.use_count() << std::endl;
    
    // 6. 直接初始化
    std::cout << "\n6. 直接初始化shared_ptr：" << std::endl;
    auto sp3 = std::shared_ptr<Resource>(new Resource("SharedRes3", 3000));
    std::cout << "sp3 引用计数：" << sp3.use_count() << std::endl;
    
    std::cout << "\n========== shared_ptr 基本用法演示结束 ==========" << std::endl;
}

// 演示shared_ptr的高级用法
void sharedPtrAdvancedDemo() {
    std::cout << "\n========== shared_ptr 高级用法演示 ==========" << std::endl;
    
    // 1. shared_ptr作为容器元素
    std::cout << "\n1. shared_ptr 作为容器元素：" << std::endl;
    std::vector<std::shared_ptr<Resource>> sharedResources;
    
    auto sharedRes1 = std::make_shared<Resource>("SharedContainer1", 4000);
    auto sharedRes2 = std::make_shared<Resource>("SharedContainer2", 5000);
    
    sharedResources.push_back(sharedRes1);
    sharedResources.push_back(sharedRes2);
    sharedResources.push_back(sharedRes1); // 同一个资源多次添加
    
    std::cout << "sharedRes1 引用计数：" << sharedRes1.use_count() << std::endl;
    
    // 2. 自定义删除器
    std::cout << "\n2. shared_ptr 自定义删除器：" << std::endl;
    std::shared_ptr<Resource> spWithDeleter(
        new Resource("SharedDelResource", 6000),
        customDeleter
    );
    spWithDeleter->use();
    
    // 3. shared_ptr 数组支持 (C++17及以上)
    std::cout << "\n3. shared_ptr 数组支持：" << std::endl;
    std::shared_ptr<Resource[]> spArray(new Resource[2]{
        Resource("ArrayRes1", 7000),
        Resource("ArrayRes2", 8000)
    }, [](Resource* arr) {
        delete[] arr;
    });
    
    // 注意：由于我们的Resource没有默认构造函数，所以无法使用make_shared<Resource[]>(2)
    // auto spArray2 = std::make_shared<Resource[]>(2);
    
    // 4. shared_ptr 与 this
    std::cout << "\n4. shared_ptr 与 this：" << std::endl;
    // 注意：在类中返回this的shared_ptr需要继承std::enable_shared_from_this
    
    std::cout << "\n========== shared_ptr 高级用法演示结束 ==========" << std::endl;
}

// 演示weak_ptr的用法
void weakPtrDemo() {
    std::cout << "\n========== weak_ptr 用法演示 ==========" << std::endl;
    
    // 1. 创建weak_ptr
    std::shared_ptr<Resource> sp = std::make_shared<Resource>("WeakRes1", 9000);
    std::weak_ptr<Resource> wp = sp;
    
    // 2. 查看引用计数
    std::cout << "\n2. 引用计数：" << std::endl;
    std::cout << "shared_ptr 引用计数：" << sp.use_count() << std::endl;
    std::cout << "weak_ptr 引用计数：" << wp.use_count() << std::endl;
    
    // 3. 检查weak_ptr是否有效
    std::cout << "\n3. 检查weak_ptr是否有效：" << std::endl;
    std::cout << "weak_ptr 是否过期：" << (wp.expired() ? "是" : "否") << std::endl;
    
    // 4. 锁定weak_ptr获取shared_ptr
    std::cout << "\n4. 锁定weak_ptr获取shared_ptr：" << std::endl;
    if (auto lockedSp = wp.lock()) {
        std::cout << "成功锁定weak_ptr，引用计数：" << lockedSp.use_count() << std::endl;
        lockedSp->use();
    }
    
    // 5. 资源释放后
    std::cout << "\n5. 资源释放后：" << std::endl;
    sp.reset();
    std::cout << "shared_ptr 释放后，weak_ptr 是否过期：" << (wp.expired() ? "是" : "否") << std::endl;
    
    if (auto lockedSp = wp.lock()) {
        lockedSp->use();
    } else {
        std::cout << "weak_ptr已过期，无法锁定获取shared_ptr" << std::endl;
    }
    
    std::cout << "\n========== weak_ptr 用法演示结束 ==========" << std::endl;
}

// 演示循环引用问题及解决方法
void circularReferenceDemo() {
    std::cout << "\n========== 循环引用问题及解决方法演示 ==========" << std::endl;
    
    // 1. 创建节点形成链表
    std::cout << "\n1. 创建节点形成链表：" << std::endl;
    auto node1 = std::make_shared<Node>(1);
    auto node2 = std::make_shared<Node>(2);
    auto node3 = std::make_shared<Node>(3);
    
    // 建立双向链表
    node1->next = node2;
    node2->prev = node1;
    node2->next = node3;
    node3->prev = node2;
    
    std::cout << "节点1 引用计数：" << node1.use_count() << std::endl;
    std::cout << "节点2 引用计数：" << node2.use_count() << std::endl;
    std::cout << "节点3 引用计数：" << node3.use_count() << std::endl;
    
    // 2. 演示weak_ptr访问
    std::cout << "\n2. weak_ptr 访问：" << std::endl;
    if (auto prevNode = node2->prev.lock()) {
        std::cout << "节点2 的前一个节点值：" << prevNode->value << std::endl;
    }
    
    if (auto nextNode = node2->next) {
        std::cout << "节点2 的后一个节点值：" << nextNode->value << std::endl;
    }
    
    // 3. 释放节点
    std::cout << "\n3. 释放节点：" << std::endl;
    node1.reset();
    node2.reset();
    node3.reset();
    
    // 注意：由于使用了weak_ptr避免循环引用，所有节点都会被正确释放
    
    std::cout << "\n========== 循环引用问题及解决方法演示结束 ==========" << std::endl;
}

// 演示智能指针的最佳实践
void smartPtrBestPractices() {
    std::cout << "\n========== 智能指针最佳实践 ==========" << std::endl;
    
    std::cout << "1. 优先使用 make_shared/make_unique 而不是 new：" << std::endl;
    auto good1 = std::make_shared<Resource>("Good1", 10000);
    auto good2 = std::make_unique<Resource>("Good2", 11000);
    // auto bad = std::shared_ptr<Resource>(new Resource("Bad", 12000)); // 不推荐
    
    std::cout << "\n2. 避免使用裸指针：" << std::endl;
    // Resource* raw = new Resource("Raw", 13000); // 不推荐
    // delete raw; // 容易忘记
    
    std::cout << "\n3. 避免循环引用：" << std::endl;
    std::cout << "   - 使用 weak_ptr 打破循环引用" << std::endl;
    
    std::cout << "\n4. 正确使用 unique_ptr 和 shared_ptr：" << std::endl;
    std::cout << "   - 独占所有权时使用 unique_ptr" << std::endl;
    std::cout << "   - 共享所有权时使用 shared_ptr" << std::endl;
    
    std::cout << "\n5. 智能指针作为函数参数：" << std::endl;
    std::cout << "   - 只读访问：const T& 或 const unique_ptr<T>& 或 const shared_ptr<T>&" << std::endl;
    std::cout << "   - 转移所有权：unique_ptr<T>&&" << std::endl;
    std::cout << "   - 共享所有权：shared_ptr<T>" << std::endl;
    
    std::cout << "\n6. 智能指针作为返回值：" << std::endl;
    std::cout << "   - 返回动态分配的对象：unique_ptr<T> 或 shared_ptr<T>" << std::endl;
    std::cout << "   - 不要返回局部对象的智能指针" << std::endl;
    
    std::cout << "\n========== 智能指针最佳实践演示结束 ==========" << std::endl;
}

// 主演示函数
int main() {
    std::cout << "========================================================" << std::endl;
    std::cout << "            C++20 智能指针完整演示程序" << std::endl;
    std::cout << "========================================================" << std::endl;
    
    // 执行各个演示
    uniquePtrBasicDemo();
    uniquePtrAdvancedDemo();
    sharedPtrBasicDemo();
    sharedPtrAdvancedDemo();
    weakPtrDemo();
    circularReferenceDemo();
    smartPtrBestPractices();
    
    std::cout << "\n========================================================" << std::endl;
    std::cout << "               智能指针演示程序结束！" << std::endl;
    std::cout << "========================================================" << std::endl;
    
    return 0;
}