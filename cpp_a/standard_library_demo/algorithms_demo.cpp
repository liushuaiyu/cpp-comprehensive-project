#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <functional>
#include <iterator>
#include <string>
#include <random>
#include <compare>
#include <utility>
#include <tuple>

// 算法库演示 - C++20标准
void algorithmsDemo() {
    std::cout << "\n========== C++20 算法库演示 ==========" << std::endl;
    
    // 准备演示数据
    std::vector<int> numbers = {5, 2, 9, 1, 5, 6, 3, 8, 7, 4};
    
    std::cout << "原始数据: ";
    for (const auto& num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // ========== 1. 排序和比较算法 ==========
    std::cout << "\n1. 排序和比较算法：" << std::endl;
    
    // 1.1 排序
    std::vector<int> sorted_numbers = numbers;
    std::sort(sorted_numbers.begin(), sorted_numbers.end());
    
    std::cout << "排序后: ";
    for (const auto& num : sorted_numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 1.2 降序排序
    std::vector<int> reverse_sorted = numbers;
    std::sort(reverse_sorted.begin(), reverse_sorted.end(), std::greater<>());
    
    std::cout << "降序排序: ";
    for (const auto& num : reverse_sorted) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 1.3 部分排序
    std::vector<int> partial_sorted = numbers;
    std::partial_sort(partial_sorted.begin(), partial_sorted.begin() + 5, partial_sorted.end());
    
    std::cout << "部分排序(前5个): ";
    for (const auto& num : partial_sorted) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 1.4 查找最大值和最小值
    auto [min_it, max_it] = std::minmax_element(numbers.begin(), numbers.end());
    std::cout << "最小值: " << *min_it << ", 最大值: " << *max_it << std::endl;
    
    // ========== 2. 查找算法 ==========
    std::cout << "\n2. 查找算法：" << std::endl;
    
    // 2.1 线性查找
    auto find_it = std::find(numbers.begin(), numbers.end(), 5);
    if (find_it != numbers.end()) {
        std::cout << "找到元素5，索引: " << std::distance(numbers.begin(), find_it) << std::endl;
    }
    
    // 2.2 查找第一个大于5的元素
    auto upper_it = std::find_if(numbers.begin(), numbers.end(), [](int x) { return x > 5; });
    if (upper_it != numbers.end()) {
        std::cout << "第一个大于5的元素: " << *upper_it << std::endl;
    }
    
    // 2.3 查找所有等于5的元素
    std::vector<int> five_indices;
    std::for_each(numbers.begin(), numbers.end(), [&five_indices, &numbers](int x) {
        if (x == 5) {
            five_indices.push_back(std::distance(numbers.begin(), &x));
        }
    });
    
    std::cout << "所有等于5的元素索引: ";
    for (const auto& idx : five_indices) {
        std::cout << idx << " ";
    }
    std::cout << std::endl;
    
    // ========== 3. 修改算法 ==========
    std::cout << "\n3. 修改算法：" << std::endl;
    
    // 3.1 填充
    std::vector<int> fill_vec(5);
    std::fill(fill_vec.begin(), fill_vec.end(), 42);
    
    std::cout << "填充后: ";
    for (const auto& num : fill_vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 3.2 转换
    std::vector<std::string> string_vec;
    std::transform(numbers.begin(), numbers.end(), std::back_inserter(string_vec),
                   [](int x) { return "num=" + std::to_string(x); });
    
    std::cout << "转换为字符串: ";
    for (const auto& str : string_vec) {
        std::cout << str << " ";
    }
    std::cout << std::endl;
    
    // 3.3 移除元素
    std::vector<int> remove_vec = numbers;
    auto new_end = std::remove(remove_vec.begin(), remove_vec.end(), 5);
    remove_vec.erase(new_end, remove_vec.end());
    
    std::cout << "移除5后: ";
    for (const auto& num : remove_vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // ========== 4. 数值算法 ==========
    std::cout << "\n4. 数值算法：" << std::endl;
    
    // 4.1 求和
    int sum = std::accumulate(numbers.begin(), numbers.end(), 0);
    std::cout << "总和: " << sum << std::endl;
    
    // 4.2 乘积
    int product = std::accumulate(numbers.begin(), numbers.end(), 1, std::multiplies<>());
    std::cout << "乘积: " << product << std::endl;
    
    // 4.3 相邻差值
    std::vector<int> diff_vec(numbers.size());
    std::adjacent_difference(numbers.begin(), numbers.end(), diff_vec.begin());
    
    std::cout << "相邻差值: ";
    for (const auto& num : diff_vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // ========== 5. 集合算法 ==========
    std::cout << "\n5. 集合算法：" << std::endl;
    
    std::vector<int> set1 = {1, 2, 3, 4, 5};
    std::vector<int> set2 = {3, 4, 5, 6, 7};
    
    // 5.1 交集
    std::vector<int> intersection;
    std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                          std::back_inserter(intersection));
    
    std::cout << "交集: ";
    for (const auto& num : intersection) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // 5.2 并集
    std::vector<int> union_set;
    std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                   std::back_inserter(union_set));
    
    std::cout << "并集: ";
    for (const auto& num : union_set) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // ========== 6. C++20 新算法 ==========
    std::cout << "\n6. C++20 新算法：" << std::endl;
    
    // 6.1 ranges::sort (C++20)
    // 注意：某些编译器可能需要额外的头文件 <ranges>
    // std::ranges::sort(numbers);
    
    // 6.2 三路比较 (C++20)
    int a = 5, b = 10;
    auto cmp = a <=> b;
    if (cmp < 0) {
        std::cout << "a < b" << std::endl;
    } else if (cmp > 0) {
        std::cout << "a > b" << std::endl;
    } else {
        std::cout << "a == b" << std::endl;
    }
    
    // 6.3 随机打乱 (使用随机数引擎)
    std::vector<int> shuffle_vec = numbers;
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(shuffle_vec.begin(), shuffle_vec.end(), g);
    
    std::cout << "随机打乱后: ";
    for (const auto& num : shuffle_vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    std::cout << "\n========== 算法库演示结束 ==========" << std::endl;
}

int main() {
    algorithmsDemo();
    return 0;
}