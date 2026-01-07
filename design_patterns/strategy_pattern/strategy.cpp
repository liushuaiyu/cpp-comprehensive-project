#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <string_view>
#include <chrono>
#include <random>

// Windows 环境下设置控制台为UTF-8编码
#ifdef _WIN32
#include <windows.h>
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
void setupConsole() {}
#endif

/**
 * @brief 策略模式（Strategy Pattern）
 * 
 * 策略模式是一种行为设计模式，它定义了一系列算法，把它们一个个封装起来，并使它们可以相互替换。
 * 策略模式让算法独立于使用它的客户而变化。
 * 
 * 主要角色：
 * 1. Context（上下文）：持有一个策略对象的引用，负责与策略对象交互，
 *    通常会提供一个接口来设置和切换策略。
 * 2. Strategy（策略接口）：定义了所有支持的算法的公共接口，
 *    上下文使用这个接口来调用具体策略实现的算法。
 * 3. ConcreteStrategy（具体策略）：实现了策略接口的具体算法。
 * 
 * 优点：
 * - 提供了管理相关算法族的办法
 * - 策略模式支持切换算法，使得算法可以独立于使用它的客户而变化
 * - 避免使用多重条件判断语句
 * - 提高了代码的可扩展性，新增策略只需实现接口
 * - 符合开闭原则
 * 
 * 缺点：
 * - 客户端必须了解所有策略，以便选择合适的策略
 * - 策略类会增多，增加系统的复杂度
 * - 客户端需要负责策略对象的创建和管理
 * 
 * 适用场景：
 * - 当一个系统需要动态地在几种算法中选择一种时
 * - 当一个对象有很多行为，而这些行为如果不用策略模式，
 *   就会使用多重条件选择语句来实现
 * - 当系统需要避免客户端和算法之间的耦合，算法应该独立于客户端变化时
 */

// 前向声明
class SortContext;

/**
 * @brief 排序策略接口（Strategy）
 * 定义了所有排序算法的公共接口
 */
class SortStrategy {
public:
    /**
     * @brief 排序方法
     * @param data 要排序的数据
     */
    virtual void sort(std::vector<int>& data) = 0;
    
    /**
     * @brief 获取策略名称
     * @return 策略名称
     */
    [[nodiscard]] virtual std::string getStrategyName() const = 0;
    
    /**
     * @brief 虚析构函数
     */
    virtual ~SortStrategy() = default;
};

/**
 * @brief 冒泡排序策略（ConcreteStrategy）
 */
class BubbleSortStrategy : public SortStrategy {
public:
    /**
     * @brief 冒泡排序实现
     * @param data 要排序的数据
     */
    void sort(std::vector<int>& data) override {
        int n = data.size();
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - i - 1; ++j) {
                if (data[j] > data[j + 1]) {
                    std::swap(data[j], data[j + 1]);
                }
            }
        }
    }
    
    /**
     * @brief 获取策略名称
     * @return 策略名称
     */
    [[nodiscard]] std::string getStrategyName() const override {
        return "冒泡排序";
    }
};

/**
 * @brief 快速排序策略（ConcreteStrategy）
 */
class QuickSortStrategy : public SortStrategy {
private:
    /**
     * @brief 快速排序递归实现
     * @param data 要排序的数据
     * @param low 起始索引
     * @param high 结束索引
     */
    void quickSort(std::vector<int>& data, int low, int high) {
        if (low < high) {
            int pivot = partition(data, low, high);
            quickSort(data, low, pivot - 1);
            quickSort(data, pivot + 1, high);
        }
    }
    
    /**
     * @brief 分区函数
     * @param data 要排序的数据
     * @param low 起始索引
     * @param high 结束索引
     * @return 分区点
     */
    int partition(std::vector<int>& data, int low, int high) {
        int pivot = data[high];
        int i = low - 1;
        
        for (int j = low; j < high; ++j) {
            if (data[j] <= pivot) {
                ++i;
                std::swap(data[i], data[j]);
            }
        }
        
        std::swap(data[i + 1], data[high]);
        return i + 1;
    }
    
public:
    /**
     * @brief 快速排序实现
     * @param data 要排序的数据
     */
    void sort(std::vector<int>& data) override {
        quickSort(data, 0, data.size() - 1);
    }
    
    /**
     * @brief 获取策略名称
     * @return 策略名称
     */
    [[nodiscard]] std::string getStrategyName() const override {
        return "快速排序";
    }
};

/**
 * @brief 归并排序策略（ConcreteStrategy）
 */
class MergeSortStrategy : public SortStrategy {
private:
    /**
     * @brief 归并两个有序数组
     * @param data 要排序的数据
     * @param left 左半部分起始索引
     * @param mid 中间索引
     * @param right 右半部分结束索引
     */
    void merge(std::vector<int>& data, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        
        std::vector<int> L(n1), R(n2);
        
        for (int i = 0; i < n1; ++i) {
            L[i] = data[left + i];
        }
        for (int j = 0; j < n2; ++j) {
            R[j] = data[mid + 1 + j];
        }
        
        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (L[i] <= R[j]) {
                data[k] = L[i];
                ++i;
            } else {
                data[k] = R[j];
                ++j;
            }
            ++k;
        }
        
        while (i < n1) {
            data[k] = L[i];
            ++i;
            ++k;
        }
        
        while (j < n2) {
            data[k] = R[j];
            ++j;
            ++k;
        }
    }
    
    /**
     * @brief 归并排序递归实现
     * @param data 要排序的数据
     * @param left 起始索引
     * @param right 结束索引
     */
    void mergeSort(std::vector<int>& data, int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            mergeSort(data, left, mid);
            mergeSort(data, mid + 1, right);
            merge(data, left, mid, right);
        }
    }
    
public:
    /**
     * @brief 归并排序实现
     * @param data 要排序的数据
     */
    void sort(std::vector<int>& data) override {
        mergeSort(data, 0, data.size() - 1);
    }
    
    /**
     * @brief 获取策略名称
     * @return 策略名称
     */
    [[nodiscard]] std::string getStrategyName() const override {
        return "归并排序";
    }
};

/**
 * @brief 选择排序策略（ConcreteStrategy）
 */
class SelectionSortStrategy : public SortStrategy {
public:
    /**
     * @brief 选择排序实现
     * @param data 要排序的数据
     */
    void sort(std::vector<int>& data) override {
        int n = data.size();
        for (int i = 0; i < n - 1; ++i) {
            int min_idx = i;
            for (int j = i + 1; j < n; ++j) {
                if (data[j] < data[min_idx]) {
                    min_idx = j;
                }
            }
            std::swap(data[i], data[min_idx]);
        }
    }
    
    /**
     * @brief 获取策略名称
     * @return 策略名称
     */
    [[nodiscard]] std::string getStrategyName() const override {
        return "选择排序";
    }
};

/**
 * @brief 排序上下文类（Context）
 */
class SortContext {
private:
    std::shared_ptr<SortStrategy> strategy_;  // 当前排序策略
    
public:
    /**
     * @brief 构造函数
     * @param strategy 初始排序策略
     */
    explicit SortContext(std::shared_ptr<SortStrategy> strategy)
        : strategy_(std::move(strategy)) {}
    
    /**
     * @brief 设置排序策略
     * @param strategy 新的排序策略
     */
    void setStrategy(std::shared_ptr<SortStrategy> strategy) {
        strategy_ = std::move(strategy);
    }
    
    /**
     * @brief 执行排序
     * @param data 要排序的数据
     * @return 排序耗时（毫秒）
     */
    double executeSort(std::vector<int>& data) {
        auto start = std::chrono::high_resolution_clock::now();
        
        // 使用当前策略进行排序
        strategy_->sort(data);
        
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        
        return elapsed.count();
    }
    
    /**
     * @brief 获取当前策略名称
     * @return 策略名称
     */
    [[nodiscard]] std::string getCurrentStrategyName() const {
        return strategy_->getStrategyName();
    }
};

/**
 * @brief 生成随机数据
 * @param size 数据大小
 * @return 随机数据向量
 */
std::vector<int> generateRandomData(int size) {
    std::vector<int> data(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 10000);
    
    for (int i = 0; i < size; ++i) {
        data[i] = dis(gen);
    }
    
    return data;
}

/**
 * @brief 打印数据的前几个元素和后几个元素
 * @param data 要打印的数据
 * @param count 要打印的元素数量
 */
void printData(const std::vector<int>& data, int count = 10) {
    int n = data.size();
    std::cout << "数据前" << count << "个元素: [";
    for (int i = 0; i < std::min(count, n); ++i) {
        std::cout << data[i];
        if (i < std::min(count, n) - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
    
    if (n > count) {
        std::cout << "... 省略中间 " << n - 2 * count << " 个元素 ...\n";
        std::cout << "数据后" << count << "个元素: [";
        for (int i = n - std::min(count, n); i < n; ++i) {
            std::cout << data[i];
            if (i < n - 1) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
    }
}

/**
 * @brief 检查数据是否已排序
 * @param data 要检查的数据
 * @return 是否已排序
 */
bool isSorted(const std::vector<int>& data) {
    for (size_t i = 1; i < data.size(); ++i) {
        if (data[i] < data[i - 1]) {
            return false;
        }
    }
    return true;
}

/**
 * @brief 主函数
 * 演示策略模式的使用
 */
int main() {
    // 设置控制台为UTF-8编码
    setupConsole();
    
    std::cout << "策略模式演示 - 排序算法系统\n";
    std::cout << "====================================\n\n";
    
    // 生成随机数据
    const int DATA_SIZE = 10000;
    std::vector<int> originalData = generateRandomData(DATA_SIZE);
    
    std::cout << "原始数据 (" << DATA_SIZE << "个元素):\n";
    printData(originalData);
    std::cout << std::endl;
    
    // 创建排序上下文和各种排序策略
    auto bubbleSort = std::make_shared<BubbleSortStrategy>();
    auto quickSort = std::make_shared<QuickSortStrategy>();
    auto mergeSort = std::make_shared<MergeSortStrategy>();
    auto selectionSort = std::make_shared<SelectionSortStrategy>();
    
    SortContext sortContext(bubbleSort);
    
    // 测试不同的排序策略
    std::vector<std::shared_ptr<SortStrategy>> strategies = {
        bubbleSort,
        quickSort,
        mergeSort,
        selectionSort
    };
    
    for (const auto& strategy : strategies) {
        // 每次测试使用原始数据的副本
        std::vector<int> dataCopy = originalData;
        
        // 设置当前策略
        sortContext.setStrategy(strategy);
        
        std::cout << "使用" << sortContext.getCurrentStrategyName() << "进行排序...\n";
        
        // 执行排序并计时
        double elapsed = sortContext.executeSort(dataCopy);
        
        // 验证排序结果
        bool sorted = isSorted(dataCopy);
        
        std::cout << "排序完成！耗时: " << elapsed << " 毫秒\n";
        std::cout << "排序结果: " << (sorted ? "正确" : "错误") << "\n";
        
        if (sorted) {
            printData(dataCopy);
        }
        
        std::cout << "\n";
    }
    
    std::cout << "策略模式演示结束\n";
    return 0;
}
