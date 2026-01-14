// C++20 内存管理示例
// 演示内存布局、动态内存分配、mmap、内存池和智能指针

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <stdexcept>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <thread>
#include <iomanip>

// 系统头文件
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>
#include <limits.h>
#include <malloc.h>

// 全局变量（存储在数据段）
int g_global_var = 42;
const int g_const_global_var = 100;

// 未初始化的全局变量（存储在BSS段）
int g_uninit_global_var;
static int g_static_var;

// 函数声明
void demo_memory_layout();
void demo_dynamic_memory_allocation();
void demo_mmap_munmap();
void demo_brk_sbrk();
void demo_memory_pool();
void demo_smart_pointers();

// 辅助函数
void print_address_info(const std::string& name, const void* addr);
void* aligned_malloc(size_t size, size_t alignment);
void aligned_free(void* ptr);

// 内存池类
class MemoryPool {
private:
    struct BlockHeader {
        BlockHeader* next;
        size_t size;
        bool is_free;
    };
    
    void* m_pool_start;
    void* m_pool_end;
    BlockHeader* m_free_list;
    size_t m_total_size;
    size_t m_used_size;
    
    // 禁用拷贝和移动
    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;
    MemoryPool(MemoryPool&&) = delete;
    MemoryPool& operator=(MemoryPool&&) = delete;
    
public:
    MemoryPool(size_t size);
    ~MemoryPool();
    
    void* allocate(size_t size, size_t alignment = 8);
    void deallocate(void* ptr);
    
    size_t get_total_size() const { return m_total_size; }
    size_t get_used_size() const { return m_used_size; }
    size_t get_free_size() const { return m_total_size - m_used_size; }
    
    void print_stats() const;
};

int main() {
    std::cout << "=== C++20 内存管理演示 ===\n\n";
    
    try {
        // 1. 演示内存布局
        demo_memory_layout();
        std::cout << "\n";
        
        // 2. 演示动态内存分配
        demo_dynamic_memory_allocation();
        std::cout << "\n";
        
        // 3. 演示brk和sbrk系统调用
        demo_brk_sbrk();
        std::cout << "\n";
        
        // 4. 演示mmap和munmap
        demo_mmap_munmap();
        std::cout << "\n";
        
        // 5. 演示内存池
        demo_memory_pool();
        std::cout << "\n";
        
        // 6. 演示智能指针
        demo_smart_pointers();
        std::cout << "\n";
        
        std::cout << "=== 内存管理演示完成 ===\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}

// 演示内存布局
void demo_memory_layout() {
    std::cout << "1. 内存布局演示\n";
    std::cout << "-----------------------------------\n";
    
    // 局部变量（存储在栈上）
    int local_var = 10;
    const int const_local_var = 20;
    
    // 动态分配的内存（存储在堆上）
    int* heap_var = new int[10];
    void* malloc_var = malloc(100);
    
    // 函数指针
    void (*func_ptr)() = demo_memory_layout;
    
    // 字符串常量（存储在只读数据段）
    const char* str_literal = "Hello, Memory Layout!";
    
    std::cout << "内存布局信息:\n";
    std::cout << std::left << std::setw(30) << "全局变量 (数据段):";
    print_address_info("g_global_var", &g_global_var);
    
    std::cout << std::left << std::setw(30) << "常量全局变量 (只读数据段):";
    print_address_info("g_const_global_var", &g_const_global_var);
    
    std::cout << std::left << std::setw(30) << "未初始化全局变量 (BSS段):";
    print_address_info("g_uninit_global_var", &g_uninit_global_var);
    
    std::cout << std::left << std::setw(30) << "局部变量 (栈):";
    print_address_info("local_var", &local_var);
    
    std::cout << std::left << std::setw(30) << "常量局部变量 (栈或寄存器):";
    print_address_info("const_local_var", &const_local_var);
    
    std::cout << std::left << std::setw(30) << "new分配的数组 (堆):";
    print_address_info("heap_var", heap_var);
    
    std::cout << std::left << std::setw(30) << "malloc分配的内存 (堆):";
    print_address_info("malloc_var", malloc_var);
    
    std::cout << std::left << std::setw(30) << "函数指针 (代码段):";
    print_address_info("func_ptr", reinterpret_cast<const void*>(func_ptr));
    
    std::cout << std::left << std::setw(30) << "字符串常量 (只读数据段):";
    print_address_info("str_literal", str_literal);
    
    // 打印栈的生长方向
    int stack_var1 = 1;
    int stack_var2 = 2;
    std::cout << "\n栈的生长方向演示:\n";
    std::cout << "stack_var1 地址: " << &stack_var1 << " (值: " << stack_var1 << ")\n";
    std::cout << "stack_var2 地址: " << &stack_var2 << " (值: " << stack_var2 << ")\n";
    
    if (reinterpret_cast<uintptr_t>(&stack_var1) > reinterpret_cast<uintptr_t>(&stack_var2)) {
        std::cout << "栈向低地址方向生长\n";
    } else {
        std::cout << "栈向高地址方向生长\n";
    }
    
    // 打印页面大小
    long page_size = sysconf(_SC_PAGESIZE);
    std::cout << "\n系统页面大小: " << page_size << " 字节 (" << page_size / 1024 << " KB)\n";
    
    // 清理动态分配的内存
    delete[] heap_var;
    free(malloc_var);
}

// 演示动态内存分配
void demo_dynamic_memory_allocation() {
    std::cout << "2. 动态内存分配演示\n";
    std::cout << "-----------------------------------\n";
    
    // 使用new/delete
    std::cout << "使用new/delete:\n";
    int* new_int = new int(42);
    std::cout << "new int: " << new_int << ", 值: " << *new_int << std::endl;
    delete new_int;
    
    // 使用new[]/delete[]
    int* new_array = new int[5]{1, 2, 3, 4, 5};
    std::cout << "new int[5]: " << new_array << ", 值: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << new_array[i] << " ";
    }
    std::cout << std::endl;
    delete[] new_array;
    
    // 使用malloc/free
    std::cout << "\n使用malloc/free:\n";
    void* malloc_ptr = malloc(100);
    std::cout << "malloc(100): " << malloc_ptr << std::endl;
    
    // 使用calloc
    void* calloc_ptr = calloc(5, sizeof(int));
    std::cout << "calloc(5, sizeof(int)): " << calloc_ptr << ", 初始值为0\n";
    
    // 使用realloc
    void* realloc_ptr = realloc(malloc_ptr, 200);
    std::cout << "realloc(malloc_ptr, 200): " << realloc_ptr << std::endl;
    
    // 对齐内存分配
    std::cout << "\n对齐内存分配:\n";
    void* aligned_ptr = aligned_malloc(100, 64);
    std::cout << "aligned_malloc(100, 64): " << aligned_ptr << ", 对齐到64字节边界\n";
    std::cout << "地址模64: " << (reinterpret_cast<uintptr_t>(aligned_ptr) % 64) << std::endl;
    
    // 内存分配统计
    struct mallinfo info = mallinfo();
    std::cout << "\nmalloc统计信息:\n";
    std::cout << "  总分配内存: " << info.arena << " 字节\n";
    std::cout << "  已使用内存: " << (info.uordblks) << " 字节\n";
    std::cout << "  空闲内存: " << (info.fordblks) << " 字节\n";
    
    // 清理内存
    free(calloc_ptr);
    free(realloc_ptr);
    aligned_free(aligned_ptr);
    
    // 演示内存泄漏检测（注释掉free来模拟泄漏）
    std::cout << "\n内存泄漏演示:\n";
    std::cout << "  提示: 使用Valgrind或AddressSanitizer检测内存泄漏\n";
    std::cout << "  命令: valgrind --leak-check=full ./memory_management_demo\n";
    std::cout << "  或: g++ -fsanitize=address -std=c++20 memory_management_demo.cpp -o demo\n";
}

// 演示mmap和munmap
void demo_mmap_munmap() {
    std::cout << "3. mmap/munmap演示\n";
    std::cout << "-----------------------------------\n";
    
    // 创建一个临时文件用于演示
    const std::string filename = "/tmp/mmap_demo.txt";
    const std::string content = "Hello, mmap! This is a test file.";
    
    // 写入测试内容
    int fd = open(filename.c_str(), O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd == -1) {
        throw std::runtime_error("open() 失败: " + std::string(strerror(errno)));
    }
    
    // 扩展文件大小
    if (ftruncate(fd, content.size()) == -1) {
        close(fd);
        throw std::runtime_error("ftruncate() 失败: " + std::string(strerror(errno)));
    }
    
    // 写入初始内容
    ssize_t written = write(fd, content.c_str(), content.size());
    if (written != static_cast<ssize_t>(content.size())) {
        close(fd);
        throw std::runtime_error("write() 失败: " + std::string(strerror(errno)));
    }
    
    // 重置文件偏移
    lseek(fd, 0, SEEK_SET);
    
    // 使用mmap映射文件
    void* mapped_ptr = mmap(nullptr, content.size(), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (mapped_ptr == MAP_FAILED) {
        close(fd);
        throw std::runtime_error("mmap() 失败: " + std::string(strerror(errno)));
    }
    
    std::cout << "mmap映射文件: " << filename << std::endl;
    std::cout << "映射地址: " << mapped_ptr << std::endl;
    std::cout << "映射大小: " << content.size() << " 字节\n";
    std::cout << "文件内容: '" << static_cast<char*>(mapped_ptr) << "'\n";
    
    // 修改映射内容
    strcpy(static_cast<char*>(mapped_ptr), "Modified by mmap!");
    std::cout << "修改后的映射内容: '" << static_cast<char*>(mapped_ptr) << "'\n";
    
    // 同步映射到文件
    if (msync(mapped_ptr, content.size(), MS_SYNC) == -1) {
        std::cerr << "msync() 失败: " << strerror(errno) << std::endl;
    }
    
    // 解除映射
    if (munmap(mapped_ptr, content.size()) == -1) {
        std::cerr << "munmap() 失败: " << strerror(errno) << std::endl;
    }
    
    // 关闭文件
    close(fd);
    
    // 使用mmap创建匿名映射
    std::cout << "\n匿名映射演示:\n";
    size_t anon_size = 4096;
    void* anon_ptr = mmap(nullptr, anon_size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    if (anon_ptr == MAP_FAILED) {
        throw std::runtime_error("mmap(匿名) 失败: " + std::string(strerror(errno)));
    }
    
    std::cout << "匿名映射地址: " << anon_ptr << std::endl;
    std::cout << "匿名映射大小: " << anon_size << " 字节\n";
    
    // 使用匿名映射
    strcpy(static_cast<char*>(anon_ptr), "Anonymous mmap test");
    std::cout << "匿名映射内容: '" << static_cast<char*>(anon_ptr) << "'\n";
    
    // 解除匿名映射
    if (munmap(anon_ptr, anon_size) == -1) {
        std::cerr << "munmap(匿名) 失败: " << strerror(errno) << std::endl;
    }
    
    // 删除临时文件
    unlink(filename.c_str());
}

// 演示brk和sbrk系统调用
void demo_brk_sbrk() {
    std::cout << "4. brk/sbrk系统调用演示\n";
    std::cout << "-----------------------------------\n";
    
    // 获取当前程序断点
    void* current_brk = sbrk(0);
    std::cout << "当前程序断点: " << current_brk << std::endl;
    
    // 增加堆大小（小幅度，更安全）
    size_t increment = 4096; // 增加4KB
    void* new_brk = sbrk(increment); // 增加4KB
    if (new_brk == (void*)-1) {
        throw std::runtime_error("sbrk() 失败: " + std::string(strerror(errno)));
    }
    std::cout << "增加" << increment << "字节堆空间后，新断点: " << new_brk << std::endl;
    
    // 使用brk调整断点
    void* target_brk = static_cast<char*>(current_brk) + increment / 2; // 调整到增加2KB
    if (brk(target_brk) == -1) {
        throw std::runtime_error("brk() 失败: " + std::string(strerror(errno)));
    }
    std::cout << "使用brk调整到" << increment / 2 << "字节后，断点: " << sbrk(0) << std::endl;
    
    // 恢复原断点
    if (brk(current_brk) == -1) {
        throw std::runtime_error("brk() 恢复失败: " + std::string(strerror(errno)));
    }
    std::cout << "恢复原断点: " << sbrk(0) << std::endl;
    
    std::cout << "brk/sbrk系统调用演示完成\n";
}

// 内存池实现
MemoryPool::MemoryPool(size_t size) : 
    m_pool_start(nullptr), 
    m_pool_end(nullptr), 
    m_free_list(nullptr), 
    m_total_size(size), 
    m_used_size(0) {
    
    // 使用mmap分配内存池
    m_pool_start = mmap(nullptr, size, PROT_READ | PROT_WRITE, 
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    
    if (m_pool_start == MAP_FAILED) {
        throw std::runtime_error("mmap() 失败: " + std::string(strerror(errno)));
    }
    
    m_pool_end = static_cast<char*>(m_pool_start) + size;
    
    // 初始化自由链表
    m_free_list = reinterpret_cast<BlockHeader*>(m_pool_start);
    m_free_list->next = nullptr;
    m_free_list->size = size - sizeof(BlockHeader);
    m_free_list->is_free = true;
}

MemoryPool::~MemoryPool() {
    // 释放内存池
    if (m_pool_start != nullptr) {
        munmap(m_pool_start, m_total_size);
    }
}

void* MemoryPool::allocate(size_t size, size_t alignment) {
    // 确保对齐是2的幂
    alignment = alignment & (alignment - 1) ? 8 : alignment;
    
    // 计算需要的总大小（包括块头和对齐填充）
    // 注意：total_size未使用，可以移除或用于调试
    // size_t total_size = size + sizeof(BlockHeader) + alignment - 1;
    
    BlockHeader* current = m_free_list;
    BlockHeader* prev = nullptr;
    size_t padding = 0;
    
    // 查找合适的自由块
    while (current != nullptr) {
        // 计算对齐后的地址
        uintptr_t raw_address = reinterpret_cast<uintptr_t>(current) + sizeof(BlockHeader);
        uintptr_t aligned_address = (raw_address + alignment - 1) & ~(alignment - 1);
        padding = aligned_address - raw_address;
        
        // 检查块是否足够大
        if (current->size >= (size + padding)) {
            // 找到合适的块
            break;
        }
        
        prev = current;
        current = current->next;
    }
    
    if (current == nullptr) {
        throw std::bad_alloc();
    }
    
    // 计算剩余空间
    size_t remaining_size = current->size - (size + padding);
    
    if (remaining_size > sizeof(BlockHeader) + 8) { // 如果剩余空间足够大，分割块
        // 创建新的自由块
        BlockHeader* new_block = reinterpret_cast<BlockHeader*>(
            reinterpret_cast<char*>(current) + sizeof(BlockHeader) + padding + size);
        new_block->next = current->next;
        new_block->size = remaining_size - sizeof(BlockHeader);
        new_block->is_free = true;
        
        // 更新当前块的大小
        current->size = size + padding;
        
        // 更新自由链表
        if (prev == nullptr) {
            m_free_list = new_block;
        } else {
            prev->next = new_block;
        }
    } else { // 否则，整个块都分配出去
        // 从自由链表中移除
        if (prev == nullptr) {
            m_free_list = current->next;
        } else {
            prev->next = current->next;
        }
    }
    
    // 标记为已使用
    current->is_free = false;
    
    // 更新使用大小
    m_used_size += current->size + sizeof(BlockHeader);
    
    // 返回对齐后的地址
    uintptr_t raw_address = reinterpret_cast<uintptr_t>(current) + sizeof(BlockHeader);
    uintptr_t aligned_address = (raw_address + alignment - 1) & ~(alignment - 1);
    
    return reinterpret_cast<void*>(aligned_address);
}

void MemoryPool::deallocate(void* ptr) {
    if (ptr == nullptr) {
        return;
    }
    
    // 计算块头地址
    BlockHeader* block = reinterpret_cast<BlockHeader*>(
        reinterpret_cast<char*>(ptr) - sizeof(BlockHeader));
    
    // 确保地址在内存池范围内
    if (block < reinterpret_cast<BlockHeader*>(m_pool_start) || 
        block >= reinterpret_cast<BlockHeader*>(m_pool_end)) {
        throw std::invalid_argument("指针不在内存池范围内");
    }
    
    // 标记为自由
    block->is_free = true;
    
    // 更新使用大小
    m_used_size -= block->size + sizeof(BlockHeader);
    
    // 添加到自由链表的开头
    block->next = m_free_list;
    m_free_list = block;
    
    // 这里可以添加块合并逻辑，优化内存池性能
}

void MemoryPool::print_stats() const {
    std::cout << "内存池统计信息:\n";
    std::cout << "  总大小: " << m_total_size / 1024 << " KB\n";
    std::cout << "  已使用: " << m_used_size / 1024 << " KB\n";
    std::cout << "  空闲: " << (m_total_size - m_used_size) / 1024 << " KB\n";
    std::cout << "  使用率: " << static_cast<double>(m_used_size) / m_total_size * 100 << "%\n";
}

// 演示内存池
void demo_memory_pool() {
    std::cout << "5. 内存池演示\n";
    std::cout << "-----------------------------------\n";
    
    // 创建一个1MB的内存池
    MemoryPool pool(1024 * 1024);
    pool.print_stats();
    
    // 分配内存
    std::cout << "\n分配内存:\n";
    void* ptr1 = pool.allocate(100);
    std::cout << "allocate(100): " << ptr1 << std::endl;
    
    void* ptr2 = pool.allocate(200, 64); // 64字节对齐
    std::cout << "allocate(200, 64): " << ptr2 << ", 对齐到64字节\n";
    
    void* ptr3 = pool.allocate(500);
    std::cout << "allocate(500): " << ptr3 << std::endl;
    
    pool.print_stats();
    
    // 使用内存
    strcpy(static_cast<char*>(ptr1), "Memory from pool - 100 bytes");
    strcpy(static_cast<char*>(ptr2), "Aligned memory from pool - 200 bytes");
    strcpy(static_cast<char*>(ptr3), "More memory from pool - 500 bytes");
    
    std::cout << "\n使用内存池分配的内存:\n";
    std::cout << "  ptr1: '" << static_cast<char*>(ptr1) << "'\n";
    std::cout << "  ptr2: '" << static_cast<char*>(ptr2) << "'\n";
    std::cout << "  ptr3: '" << static_cast<char*>(ptr3) << "'\n";
    
    // 释放内存
    std::cout << "\n释放内存:\n";
    pool.deallocate(ptr2);
    std::cout << "释放ptr2后:\n";
    pool.print_stats();
    
    pool.deallocate(ptr1);
    pool.deallocate(ptr3);
    std::cout << "释放所有内存后:\n";
    pool.print_stats();
    
    // 性能测试
    std::cout << "\n内存池性能测试:\n";
    const int iterations = 100000;
    
    // 使用内存池
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        void* p = pool.allocate(64);
        pool.deallocate(p);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto pool_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "内存池: " << iterations << " 次分配/释放耗时: " << pool_time << " ms\n";
    
    // 使用malloc/free
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        void* p = malloc(64);
        free(p);
    }
    end = std::chrono::high_resolution_clock::now();
    auto malloc_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "malloc/free: " << iterations << " 次分配/释放耗时: " << malloc_time << " ms\n";
    
    if (pool_time < malloc_time) {
        std::cout << "内存池比malloc/free快 " << static_cast<double>(malloc_time) / pool_time << " 倍\n";
    } else {
        std::cout << "malloc/free比内存池快 " << static_cast<double>(pool_time) / malloc_time << " 倍\n";
    }
}

// 演示智能指针
void demo_smart_pointers() {
    std::cout << "6. 智能指针演示\n";
    std::cout << "-----------------------------------\n";
    
    // unique_ptr（独占所有权）
    std::cout << "使用unique_ptr:\n";
    std::unique_ptr<int> unique_ptr1(new int(42));
    std::cout << "unique_ptr1: " << unique_ptr1.get() << ", 值: " << *unique_ptr1 << std::endl;
    
    // 使用make_unique（C++14）
    auto unique_ptr2 = std::make_unique<std::vector<int>>(5, 10);
    std::cout << "unique_ptr2: " << unique_ptr2.get() << ", 大小: " << unique_ptr2->size() << std::endl;
    
    // 移动语义
    auto unique_ptr3 = std::move(unique_ptr1);
    std::cout << "移动后，unique_ptr3: " << unique_ptr3.get() << ", 值: " << *unique_ptr3 << std::endl;
    std::cout << "移动后，unique_ptr1: " << unique_ptr1.get() << " (nullptr)\n";
    
    // shared_ptr（共享所有权）
    std::cout << "\n使用shared_ptr:\n";
    auto shared_ptr1 = std::make_shared<int>(100);
    std::cout << "shared_ptr1: " << shared_ptr1.get() << ", 值: " << *shared_ptr1 << ", 引用计数: " << shared_ptr1.use_count() << std::endl;
    
    {   // 作用域块
        auto shared_ptr2 = shared_ptr1;
        std::cout << "复制后，引用计数: " << shared_ptr1.use_count() << std::endl;
        
        auto shared_ptr3 = shared_ptr1;
        std::cout << "再次复制后，引用计数: " << shared_ptr1.use_count() << std::endl;
    }
    
    std::cout << "作用域块结束后，引用计数: " << shared_ptr1.use_count() << std::endl;
    
    // weak_ptr（弱引用）
    std::cout << "\n使用weak_ptr:\n";
    auto shared_ptr4 = std::make_shared<std::string>("Weak pointer test");
    std::weak_ptr<std::string> weak_ptr1 = shared_ptr4;
    
    std::cout << "shared_ptr4引用计数: " << shared_ptr4.use_count() << std::endl;
    std::cout << "weak_ptr1是否过期: " << (weak_ptr1.expired() ? "是" : "否") << std::endl;
    
    // 锁定weak_ptr
    if (auto locked_ptr = weak_ptr1.lock()) {
        std::cout << "锁定weak_ptr成功，值: '" << *locked_ptr << "'\n";
    }
    
    // 释放shared_ptr
    shared_ptr4.reset();
    std::cout << "shared_ptr4重置后，weak_ptr1是否过期: " << (weak_ptr1.expired() ? "是" : "否") << std::endl;
    
    // 自定义删除器
    std::cout << "\n使用自定义删除器:\n";
    auto file_deleter = [](FILE* fp) {
        if (fp) {
            std::cout << "关闭文件\n";
            fclose(fp);
        }
    };
    
    std::unique_ptr<FILE, decltype(file_deleter)> file_ptr(fopen("test.txt", "w"), file_deleter);
    if (file_ptr) {
        fprintf(file_ptr.get(), "Hello from smart pointer!\n");
    }
    
    // 智能指针与数组
    std::cout << "\n智能指针与数组:\n";
    auto array_ptr = std::make_unique<int[]>(5);
    for (int i = 0; i < 5; ++i) {
        array_ptr[i] = i * 10;
    }
    
    std::cout << "array_ptr数组值: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << array_ptr[i] << " ";
    }
    std::cout << std::endl;
    
    // 删除测试文件
    remove("test.txt");
    
    // 智能指针在多线程中的应用
    std::cout << "\n智能指针在多线程中的应用:\n";
    auto shared_data = std::make_shared<int>(0);
    
    auto thread_func = [shared_data]() {
        for (int i = 0; i < 1000; ++i) {
            // 使用互斥锁保护共享数据
            // 注意：这里只是演示智能指针的共享，实际应用需要互斥锁
            (*shared_data)++;
        }
    };
    
    std::thread t1(thread_func);
    std::thread t2(thread_func);
    
    t1.join();
    t2.join();
    
    std::cout << "多线程后，shared_data值: " << *shared_data << std::endl;
}

// 打印地址信息
void print_address_info(const std::string& name, const void* addr) {
    std::cout << name << " = " << addr << "\n";
}

// 对齐内存分配
void* aligned_malloc(size_t size, size_t alignment) {
    void* ptr = nullptr;
    
    // 使用posix_memalign（POSIX）
    if (posix_memalign(&ptr, alignment, size) != 0) {
        ptr = nullptr;
    }
    
    return ptr;
}

// 对齐内存释放
void aligned_free(void* ptr) {
    if (ptr) {
        free(ptr);
    }
}
