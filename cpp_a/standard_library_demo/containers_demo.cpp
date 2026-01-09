#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <array>
#include <forward_list>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <span>
#include <string>
#include <algorithm>
#include <iterator>
#include <utility>

// 容器库演示 - C++20标准
void containersDemo() {
    std::cout << "\n========== C++20 容器库演示 ==========" << std::endl;
    
    // ========== 1. 顺序容器 ==========
    std::cout << "\n1. 顺序容器演示：" << std::endl;
    
    // 1.1 vector - 动态数组
    std::vector<int> vec = {1, 2, 3, 4, 5};
    vec.push_back(6);
    vec.push_back(7);
    
    std::cout << "vector内容: ";
    for (const auto& num : vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 1.2 list - 双向链表
    std::list<std::string> lst = {"apple", "banana", "cherry"};
    lst.push_front("orange");
    lst.push_back("grape");
    
    std::cout << "list内容: ";
    for (const auto& fruit : lst) {
        std::cout << fruit << " ";
    }
    std::cout << std::endl;
    
    // 1.3 deque - 双端队列
    std::deque<double> deq = {1.1, 2.2, 3.3};
    deq.push_front(0.0);
    deq.push_back(4.4);
    
    std::cout << "deque内容: ";
    for (const auto& num : deq) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 1.4 array - 固定大小数组
    std::array<char, 5> arr = {'a', 'b', 'c', 'd', 'e'};
    
    std::cout << "array内容: ";
    for (const auto& c : arr) {
        std::cout << c << " ";
    }
    std::cout << std::endl;
    std::cout << "array大小: " << arr.size() << std::endl;
    
    // 1.5 forward_list - 单向链表
    std::forward_list<int> flist = {10, 20, 30};
    flist.push_front(5);
    
    std::cout << "forward_list内容: ";
    for (const auto& num : flist) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // ========== 2. 关联容器 ==========
    std::cout << "\n2. 关联容器演示：" << std::endl;
    
    // 2.1 map - 有序键值对
    std::map<std::string, int> m = { {"Alice", 25}, {"Bob", 30}, {"Charlie", 35} };
    m["David"] = 40;
    
    std::cout << "map内容: " << std::endl;
    for (const auto& [name, age] : m) {
        std::cout << "  " << name << ": " << age << std::endl;
    }
    
    // 2.2 set - 有序集合
    std::set<int> s = {5, 1, 3, 2, 4};
    s.insert(6);
    s.insert(3); // 重复元素，不会插入
    
    std::cout << "set内容: ";
    for (const auto& num : s) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 2.3 unordered_map - 无序键值对
    std::unordered_map<std::string, double> um = { {"pi", 3.14}, {"e", 2.718}, {"phi", 1.618} };
    um["sqrt2"] = 1.414;
    
    std::cout << "unordered_map内容: " << std::endl;
    for (const auto& [key, value] : um) {
        std::cout << "  " << key << ": " << value << std::endl;
    }
    
    // 2.4 unordered_set - 无序集合
    std::unordered_set<std::string> us = {"red", "green", "blue"};
    us.insert("yellow");
    
    std::cout << "unordered_set内容: ";
    for (const auto& color : us) {
        std::cout << color << " ";
    }
    std::cout << std::endl;
    
    // ========== 3. 容器适配器 ==========
    std::cout << "\n3. 容器适配器演示：" << std::endl;
    
    // 3.1 stack - 栈
    std::stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);
    
    std::cout << "stack弹出顺序: ";
    while (!st.empty()) {
        std::cout << st.top() << " ";
        st.pop();
    }
    std::cout << std::endl;
    
    // 3.2 queue - 队列
    std::queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);
    
    std::cout << "queue弹出顺序: ";
    while (!q.empty()) {
        std::cout << q.front() << " ";
        q.pop();
    }
    std::cout << std::endl;
    
    // 3.3 priority_queue - 优先队列
    std::priority_queue<int> pq;
    pq.push(3);
    pq.push(1);
    pq.push(4);
    pq.push(1);
    pq.push(5);
    
    std::cout << "priority_queue弹出顺序: ";
    while (!pq.empty()) {
        std::cout << pq.top() << " ";
        pq.pop();
    }
    std::cout << std::endl;
    
    // ========== 4. C++20 新特性 ==========
    std::cout << "\n4. C++20 新特性演示：" << std::endl;
    
    // 4.1 span - 非拥有的序列视图
    int raw_array[] = {1, 2, 3, 4, 5};
    std::span<int> sp(raw_array);
    
    std::cout << "span内容: ";
    for (const auto& num : sp) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 4.2 更方便的容器初始化
    std::vector<int> vec2 = {1, 2, 3, 4, 5};
    std::cout << "vector初始化大小: " << vec2.size() << std::endl;
    
    // 4.3 容器的emplace方法
    std::vector<std::pair<std::string, int>> vec_pairs;
    vec_pairs.emplace_back("Alice", 25);
    vec_pairs.emplace_back("Bob", 30);
    
    std::cout << "vec_pairs内容: " << std::endl;
    for (const auto& [name, age] : vec_pairs) {
        std::cout << "  " << name << ": " << age << std::endl;
    }
    
    std::cout << "\n========== 容器库演示结束 ==========" << std::endl;
}

int main() {
    containersDemo();
    return 0;
}