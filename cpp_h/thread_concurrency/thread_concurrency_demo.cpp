// C++20 线程与并发编程示例
// 演示线程基础、同步机制、线程安全和现代C++并发库的使用

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <thread>
#include <chrono>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <future>
#include <atomic>
#include <barrier>
#include <latch>
#include <semaphore>
#include <functional>
#include <algorithm>
#include <numeric>
#include <random>
#include <memory>

// pthread头文件（用于演示pthread API）
#include <pthread.h>

// 全局变量用于演示
std::atomic<int> g_atomic_counter{0};
int g_normal_counter{0};
std::mutex g_mutex;
std::shared_mutex g_shared_mutex;
std::condition_variable g_cv;
bool g_data_ready{false};
std::string g_shared_data;

// 线程本地存储（TLS）
thread_local int tls_counter = 0;

// pthread TLS
__thread int pthread_tls_counter = 0;

// 函数声明
void demo_std_thread();
void demo_pthread_api();
void demo_mutex_basics();
void demo_recursive_mutex();
void demo_shared_mutex();
void demo_condition_variable();
void demo_atomic_operations();
void demo_thread_local_storage();
void demo_future_promise_async();
void demo_barrier_latch();
void demo_semaphore();
void demo_thread_safety();

// 辅助函数
void thread_function(int id, int iterations);
void print_thread_info(const std::string& name);
void increment_counter();
void safe_increment_counter();
int calculate_sum(int start, int end);
void producer();
void consumer();
void recursive_function(int depth);

// pthread回调函数
void* pthread_func(void* arg);

int main() {
    std::cout << "=== C++20 线程与并发编程演示 ===\n\n";
    
    try {
        // 1. 演示std::thread基础
        demo_std_thread();
        std::cout << "\n";
        
        // 2. 演示pthread API
        demo_pthread_api();
        std::cout << "\n";
        
        // 3. 演示互斥锁基础
        demo_mutex_basics();
        std::cout << "\n";
        
        // 4. 演示递归互斥锁
        demo_recursive_mutex();
        std::cout << "\n";
        
        // 5. 演示共享读写锁
        demo_shared_mutex();
        std::cout << "\n";
        
        // 6. 演示条件变量
        demo_condition_variable();
        std::cout << "\n";
        
        // 7. 演示原子操作
        demo_atomic_operations();
        std::cout << "\n";
        
        // 8. 演示线程本地存储
        demo_thread_local_storage();
        std::cout << "\n";
        
        // 9. 演示future, promise, async
        demo_future_promise_async();
        std::cout << "\n";
        
        // 10. 演示屏障和闩锁
        demo_barrier_latch();
        std::cout << "\n";
        
        // 11. 演示信号量
        demo_semaphore();
        std::cout << "\n";
        
        // 12. 演示线程安全
        demo_thread_safety();
        std::cout << "\n";
        
        std::cout << "=== 线程与并发编程演示完成 ===\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}

// 演示std::thread基础
void demo_std_thread() {
    std::cout << "1. std::thread 基础演示\n";
    std::cout << "-----------------------------------\n";
    
    const int num_threads = 4;
    std::vector<std::thread> threads;
    
    std::cout << "创建 " << num_threads << " 个线程\n";
    
    // 创建多个线程
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(thread_function, i, 5);
    }
    
    // 等待所有线程完成
    std::cout << "主线程等待所有子线程完成...\n";
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    std::cout << "所有子线程完成\n";
}

// 演示pthread API
void demo_pthread_api() {
    std::cout << "2. pthread API 演示\n";
    std::cout << "-----------------------------------\n";
    
    const int num_threads = 3;
    pthread_t threads[num_threads];
    int thread_ids[num_threads];
    
    // 设置线程属性
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
    pthread_attr_setstacksize(&attr, 1024 * 1024); // 1MB堆栈
    
    std::cout << "使用pthread API创建 " << num_threads << " 个线程\n";
    
    // 创建pthread线程
    for (int i = 0; i < num_threads; ++i) {
        thread_ids[i] = i;
        int ret = pthread_create(&threads[i], &attr, pthread_func, &thread_ids[i]);
        if (ret != 0) {
            throw std::runtime_error("pthread_create() 失败: " + std::to_string(ret));
        }
    }
    
    // 销毁线程属性
    pthread_attr_destroy(&attr);
    
    // 等待所有线程完成
    std::cout << "主线程等待所有pthread线程完成...\n";
    for (int i = 0; i < num_threads; ++i) {
        void* status;
        int ret = pthread_join(threads[i], &status);
        if (ret != 0) {
            throw std::runtime_error("pthread_join() 失败: " + std::to_string(ret));
        }
        std::cout << "pthread线程 " << i << " 返回状态: " << reinterpret_cast<uintptr_t>(status) << std::endl;
    }
    
    std::cout << "所有pthread线程完成\n";
}

// 演示互斥锁基础
void demo_mutex_basics() {
    std::cout << "3. 互斥锁基础演示\n";
    std::cout << "-----------------------------------\n";
    
    const int num_threads = 5;
    const int iterations = 10000;
    
    // 重置计数器
    g_normal_counter = 0;
    g_atomic_counter = 0;
    
    std::cout << "测试未加锁的计数器 vs 原子计数器\n";
    std::cout << "线程数: " << num_threads << ", 每个线程迭代次数: " << iterations << std::endl;
    
    // 创建线程数组
    std::vector<std::thread> threads;
    
    // 启动线程（未加锁的计数器）
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([iterations]() {
            for (int j = 0; j < iterations; ++j) {
                increment_counter();
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    threads.clear();
    
    // 输出结果
    std::cout << "未加锁的计数器结果: " << g_normal_counter << " (期望: " << num_threads * iterations << ")\n";
    std::cout << "原子计数器结果: " << g_atomic_counter << " (期望: " << num_threads * iterations << ")\n";
    
    // 测试加锁的计数器
    g_normal_counter = 0;
    g_atomic_counter = 0;
    
    std::cout << "\n测试加锁的计数器 vs 原子计数器\n";
    
    // 启动线程（加锁的计数器）
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([iterations]() {
            for (int j = 0; j < iterations; ++j) {
                safe_increment_counter();
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    // 输出结果
    std::cout << "加锁的计数器结果: " << g_normal_counter << " (期望: " << num_threads * iterations << ")\n";
    std::cout << "原子计数器结果: " << g_atomic_counter << " (期望: " << num_threads * iterations << ")\n";
}

// 演示递归互斥锁
void demo_recursive_mutex() {
    std::cout << "4. 递归互斥锁演示\n";
    std::cout << "-----------------------------------\n";
    
    static std::recursive_mutex recursive_mtx;
    
    // 使用函数对象代替递归lambda
    struct RecursiveFunc {
        std::recursive_mutex& mtx;
        
        RecursiveFunc(std::recursive_mutex& m) : mtx(m) {}
        
        void operator()(int depth) {
            std::lock_guard<std::recursive_mutex> lock(mtx);
            std::cout << "递归深度 " << depth << ", 线程ID: " << std::this_thread::get_id() << std::endl;
            
            if (depth > 0) {
                (*this)(depth - 1); // 递归调用
            }
        }
    };
    
    RecursiveFunc func(recursive_mtx);
    
    std::thread t1([&func]() {
        func(3);
    });
    
    std::thread t2([&func]() {
        func(2);
    });
    
    t1.join();
    t2.join();
    
    std::cout << "递归互斥锁演示完成\n";
}

// 演示共享读写锁
void demo_shared_mutex() {
    std::cout << "5. 共享读写锁演示\n";
    std::cout << "-----------------------------------\n";
    
    static std::shared_mutex shared_mtx;
    static int shared_data = 0;
    
    // 读者线程函数
    auto reader_func = [&]() {
        for (int i = 0; i < 5; ++i) {
            // 使用共享锁（读锁）
            std::shared_lock<std::shared_mutex> lock(shared_mtx);
            std::cout << "读者线程 " << std::this_thread::get_id() << ", 读取数据: " << shared_data << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    };
    
    // 写者线程函数
    auto writer_func = [&]() {
        for (int i = 0; i < 3; ++i) {
            // 使用独占锁（写锁）
            std::unique_lock<std::shared_mutex> lock(shared_mtx);
            ++shared_data;
            std::cout << "写者线程 " << std::this_thread::get_id() << ", 写入数据: " << shared_data << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    };
    
    // 创建多个读者和写者线程
    std::vector<std::thread> threads;
    
    // 4个读者线程
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(reader_func);
    }
    
    // 2个写者线程
    for (int i = 0; i < 2; ++i) {
        threads.emplace_back(writer_func);
    }
    
    // 等待所有线程完成
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    std::cout << "共享读写锁演示完成\n";
}

// 演示条件变量
void demo_condition_variable() {
    std::cout << "6. 条件变量演示\n";
    std::cout << "-----------------------------------\n";
    
    std::cout << "生产者-消费者模型演示\n";
    
    // 重置共享变量
    g_data_ready = false;
    g_shared_data.clear();
    
    // 创建生产者和消费者线程
    std::thread producer_thread(producer);
    std::thread consumer_thread(consumer);
    
    // 等待线程完成
    producer_thread.join();
    consumer_thread.join();
    
    std::cout << "条件变量演示完成\n";
}

// 演示原子操作
void demo_atomic_operations() {
    std::cout << "7. 原子操作演示\n";
    std::cout << "-----------------------------------\n";
    
    std::atomic<int> counter{0};
    std::atomic<bool> flag{false};
    std::atomic<long long> big_counter{0};
    
    const int num_threads = 8;
    const int iterations = 100000;
    
    std::vector<std::thread> threads;
    
    // 测试各种原子操作
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&counter, &flag, &big_counter, iterations]() {
            for (int j = 0; j < iterations; ++j) {
                // 原子递增
                ++counter;
                
                // 原子递减
                --counter;
                
                // 原子加法
                counter += 2;
                
                // 原子比较交换 (CAS)
                int expected = counter.load();
                while (!counter.compare_exchange_weak(expected, expected + 1)) {
                    // CAS失败，expected被更新为当前值，重试
                }
                
                // 对于bool类型，直接设置为true即可
                flag.store(true);
                
                // 原子加法
                big_counter.fetch_add(1);
            }
        });
    }
    
    // 等待所有线程完成
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    std::cout << "原子操作结果:\n";
    std::cout << "counter = " << counter << std::endl;
    std::cout << "flag = " << flag << std::endl;
    std::cout << "big_counter = " << big_counter << std::endl;
    std::cout << "预期 big_counter = " << num_threads * iterations << std::endl;
    
    // 演示内存序
    std::atomic<int> x{0};
    std::atomic<int> y{0};
    int a{0};
    int b{0};
    
    auto thread1 = [&]() {
        x.store(1, std::memory_order_relaxed);
        a = y.load(std::memory_order_relaxed);
    };
    
    auto thread2 = [&]() {
        y.store(1, std::memory_order_relaxed);
        b = x.load(std::memory_order_relaxed);
    };
    
    std::thread t1(thread1);
    std::thread t2(thread2);
    
    t1.join();
    t2.join();
    
    std::cout << "内存序演示结果: a = " << a << ", b = " << b << std::endl;
    
    std::cout << "原子操作演示完成\n";
}

// 演示线程本地存储
void demo_thread_local_storage() {
    std::cout << "8. 线程本地存储演示\n";
    std::cout << "-----------------------------------\n";
    
    auto thread_func = [](int id) {
        // 访问和修改线程本地存储
        for (int i = 0; i < 3; ++i) {
            tls_counter++;
            pthread_tls_counter++;
            std::cout << "线程 " << id << ": tls_counter = " << tls_counter 
                      << ", pthread_tls_counter = " << pthread_tls_counter << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    };
    
    // 创建多个线程
    std::thread t1(thread_func, 1);
    std::thread t2(thread_func, 2);
    std::thread t3(thread_func, 3);
    
    // 等待线程完成
    t1.join();
    t2.join();
    t3.join();
    
    // 主线程的TLS值
    std::cout << "主线程: tls_counter = " << tls_counter << std::endl;
    
    std::cout << "线程本地存储演示完成\n";
}

// 演示future, promise, async
void demo_future_promise_async() {
    std::cout << "9. future, promise, async 演示\n";
    std::cout << "-----------------------------------\n";
    
    // 1. 使用std::async
    std::cout << "1. 使用std::async异步执行任务\n";
    auto future1 = std::async(std::launch::async, calculate_sum, 1, 100);
    std::cout << "等待异步任务完成...\n";
    std::cout << "1到100的和: " << future1.get() << std::endl;
    
    // 2. 使用std::async的不同启动策略
    std::cout << "\n2. std::async不同启动策略\n";
    auto future2 = std::async(std::launch::deferred, calculate_sum, 1, 50);
    auto future3 = std::async(std::launch::async, calculate_sum, 1, 50);
    
    std::cout << "deferred任务结果: " << future2.get() << std::endl;
    std::cout << "async任务结果: " << future3.get() << std::endl;
    
    // 3. 使用std::promise和std::future
    std::cout << "\n3. 使用std::promise和std::future\n";
    std::promise<std::string> promise;
    std::future<std::string> future4 = promise.get_future();
    
    std::thread promise_thread([&promise]() {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        promise.set_value("Promise fulfilled!");
    });
    
    std::cout << "等待promise结果...\n";
    std::cout << "Promise结果: " << future4.get() << std::endl;
    promise_thread.join();
    
    // 4. 使用std::packaged_task
    std::cout << "\n4. 使用std::packaged_task\n";
    std::packaged_task<int(int, int)> task(calculate_sum);
    std::future<int> future5 = task.get_future();
    
    std::thread task_thread(std::move(task), 1, 200);
    std::cout << "1到200的和: " << future5.get() << std::endl;
    task_thread.join();
    
    std::cout << "future, promise, async 演示完成\n";
}

// 演示屏障和闩锁
void demo_barrier_latch() {
    std::cout << "10. 屏障和闩锁演示\n";
    std::cout << "-----------------------------------\n";
    
    // 1. 演示barrier (C++20)
    std::cout << "1. 屏障(barrier)演示\n";
    const int num_threads = 3;
    
    // 创建屏障，所有线程到达屏障后才继续执行
    std::barrier sync_point(num_threads, []() {
        std::cout << "屏障回调: 所有线程到达屏障点\n";
    });
    
    auto barrier_thread = [&sync_point](int id) {
        std::cout << "线程 " << id << " 第一步执行\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100 * id));
        
        // 到达屏障点
        sync_point.arrive_and_wait();
        
        std::cout << "线程 " << id << " 屏障后执行\n";
        
        // 再次到达屏障点
        sync_point.arrive_and_wait();
        
        std::cout << "线程 " << id << " 第二步执行完成\n";
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(barrier_thread, i);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    // 2. 演示latch (C++20)
    std::cout << "\n2. 闩锁(latch)演示\n";
    std::latch start_latch(num_threads + 1); // +1 表示主线程
    std::latch done_latch(num_threads);
    
    auto latch_thread = [&start_latch, &done_latch](int id) {
        std::cout << "线程 " << id << " 等待开始信号\n";
        start_latch.arrive_and_wait(); // 等待所有线程准备就绪
        
        std::cout << "线程 " << id << " 开始执行\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100 * id));
        
        std::cout << "线程 " << id << " 执行完成\n";
        done_latch.count_down(); // 通知完成
    };
    
    threads.clear();
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(latch_thread, i);
    }
    
    std::cout << "主线程准备就绪，等待所有线程...\n";
    start_latch.count_down(); // 主线程准备完成
    
    std::cout << "等待所有线程执行完成...\n";
    done_latch.wait(); // 等待所有线程完成
    
    std::cout << "所有线程执行完成\n";
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "屏障和闩锁演示完成\n";
}

// 演示信号量 (C++20)
void demo_semaphore() {
    std::cout << "11. 信号量演示\n";
    std::cout << "-----------------------------------\n";
    
    // 计数信号量，初始值为2
    std::counting_semaphore<2> sem(2);
    
    auto sem_thread = [&sem](int id) {
        for (int i = 0; i < 2; ++i) {
            // 获取信号量
            sem.acquire();
            std::cout << "线程 " << id << " 获取信号量，执行临界区\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            // 释放信号量
            sem.release();
            std::cout << "线程 " << id << " 释放信号量\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(sem_thread, i);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "信号量演示完成\n";
}

// 演示线程安全
void demo_thread_safety() {
    std::cout << "12. 线程安全演示\n";
    std::cout << "-----------------------------------\n";
    
    // 线程不安全的类
    class ThreadUnsafeCounter {
    private:
        int count = 0;
    public:
        void increment() {
            ++count; // 非原子操作，线程不安全
        }
        int get() const {
            return count;
        }
    };
    
    // 线程安全的类（使用互斥锁）
    class ThreadSafeCounter {
    private:
        mutable std::mutex mtx;
        int count = 0;
    public:
        void increment() {
            std::lock_guard<std::mutex> lock(mtx);
            ++count;
        }
        int get() const {
            std::lock_guard<std::mutex> lock(mtx);
            return count;
        }
    };
    
    // 测试线程安全
    ThreadUnsafeCounter unsafe_counter;
    ThreadSafeCounter safe_counter;
    
    const int num_threads = 4;
    const int iterations = 10000;
    
    std::vector<std::thread> threads;
    
    // 测试不安全计数器
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&unsafe_counter, iterations]() {
            for (int j = 0; j < iterations; ++j) {
                unsafe_counter.increment();
            }
        });
    }
    
    for (auto& t : threads) {
        t.join();
    }
    threads.clear();
    
    std::cout << "线程不安全计数器结果: " << unsafe_counter.get() 
              << " (期望: " << num_threads * iterations << ")\n";
    
    // 测试安全计数器
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&safe_counter, iterations]() {
            for (int j = 0; j < iterations; ++j) {
                safe_counter.increment();
            }
        });
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "线程安全计数器结果: " << safe_counter.get() 
              << " (期望: " << num_threads * iterations << ")\n";
    
    std::cout << "线程安全演示完成\n";
}

// 辅助函数实现
void thread_function(int id, int iterations) {
    print_thread_info("std::thread");
    
    for (int i = 0; i < iterations; ++i) {
        std::cout << "线程 " << id << ", 迭代 " << i + 1 << "/" << iterations << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void print_thread_info(const std::string& name) {
    std::cout << name << " 信息:\n";
    std::cout << "  线程ID: " << std::this_thread::get_id() << std::endl;
    std::cout << "  硬件并发支持: " << std::thread::hardware_concurrency() << " 个线程\n";
}

void increment_counter() {
    // 未加锁的计数器（线程不安全）
    ++g_normal_counter;
    ++g_atomic_counter;
}

void safe_increment_counter() {
    // 使用互斥锁保护的计数器（线程安全）
    std::lock_guard<std::mutex> lock(g_mutex);
    ++g_normal_counter;
    ++g_atomic_counter;
}

int calculate_sum(int start, int end) {
    int sum = 0;
    for (int i = start; i <= end; ++i) {
        sum += i;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 模拟耗时计算
    return sum;
}

void producer() {
    std::this_thread::sleep_for(std::chrono::seconds(1)); // 模拟生产数据
    
    {   // 临界区
        std::lock_guard<std::mutex> lock(g_mutex);
        g_shared_data = "Hello from producer!";
        g_data_ready = true;
        std::cout << "生产者: 数据已准备好\n";
    }
    
    g_cv.notify_one(); // 通知等待的消费者
}

void consumer() {
    std::unique_lock<std::mutex> lock(g_mutex);
    
    // 等待数据准备就绪
    g_cv.wait(lock, []{ return g_data_ready; });
    
    // 数据已准备好，处理数据
    std::cout << "消费者: 收到数据: '" << g_shared_data << "'\n";
    g_data_ready = false;
}

void recursive_function(int depth) {
    if (depth <= 0) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(g_mutex);
    std::cout << "递归深度: " << depth << std::endl;
    recursive_function(depth - 1);
}

// pthread回调函数实现
void* pthread_func(void* arg) {
    int* id = static_cast<int*>(arg);
    std::cout << "pthread线程 " << *id << " 开始执行\n";
    
    // 访问pthread TLS
    pthread_tls_counter++;
    std::cout << "pthread线程 " << *id << ": pthread_tls_counter = " << pthread_tls_counter << std::endl;
    
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    std::cout << "pthread线程 " << *id << " 执行完成\n";
    return reinterpret_cast<void*>(*id * 100);
}
