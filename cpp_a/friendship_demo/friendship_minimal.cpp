// =============================================================================
// C++20 友元关系最小化演示程序
// 演示友元函数、友元类的基本概念
// =============================================================================

#include <iostream>
#include <string>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// 简单的友元演示类
class SimpleClass {
private:
    int privateData;
    std::string privateName;

public:
    SimpleClass(int data, const std::string& name) : privateData(data), privateName(name) {}

    // 声明友元函数
    friend void accessPrivateData(const SimpleClass& obj);
    
    // 声明友元类
    friend class FriendClass;
};

// 友元函数定义
void accessPrivateData(const SimpleClass& obj) {
    std::cout << "友元函数访问私有成员: data=" << obj.privateData 
              << ", name='" << obj.privateName << "'" << std::endl;
}

// 友元类定义
class FriendClass {
private:
    std::string className;

public:
    FriendClass(const std::string& name) : className(name) {}

    // 访问SimpleClass的私有成员
    void accessSimpleClass(const SimpleClass& obj) {
        std::cout << className << " 访问SimpleClass私有成员: data=" << obj.privateData 
                  << ", name='" << obj.privateName << "'" << std::endl;
    }

    // 修改SimpleClass的私有成员
    void modifySimpleClass(SimpleClass& obj, int newData, const std::string& newName) {
        obj.privateData = newData;
        obj.privateName = newName;
        std::cout << className << " 修改SimpleClass私有成员为: data=" << obj.privateData 
                  << ", name='" << obj.privateName << "'" << std::endl;
    }
};

int main() {
    // 配置Windows控制台为UTF-8编码
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=======================================================" << std::endl;
    std::cout << "            C++20 友元关系最小化演示程序" << std::endl;
    std::cout << "=======================================================" << std::endl;

    // 创建SimpleClass对象
    SimpleClass simpleObj(42, "TestObject");
    
    // 创建FriendClass对象
    FriendClass friendObj("FriendClass");
    
    // 使用友元函数访问私有成员
    accessPrivateData(simpleObj);
    
    // 使用友元类访问私有成员
    friendObj.accessSimpleClass(simpleObj);
    
    // 使用友元类修改私有成员
    friendObj.modifySimpleClass(simpleObj, 99, "ModifiedObject");
    
    // 再次访问，验证修改结果
    accessPrivateData(simpleObj);
    
    std::cout << "\n=======================================================" << std::endl;
    std::cout << "              友元关系演示程序结束" << std::endl;
    std::cout << "=======================================================" << std::endl;
    
    return 0;
}
