#include "bitsbuffer.cpp"
#include <iostream>
#include <cassert>

// 简单的单元测试框架
class TestRunner {
public:
    TestRunner() : total_tests_(0), passed_tests_(0) {}
    
    template<typename Func>
    void run_test(const std::string& test_name, Func test_func) {
        total_tests_++;
        try {
            test_func();
            std::cout << "[PASS] " << test_name << " - PASSED" << std::endl;
            passed_tests_++;
        } catch (const std::exception& e) {
            std::cout << "[FAIL] " << test_name << " - FAILED: " << e.what() << std::endl;
        } catch (...) {
            std::cout << "[FAIL] " << test_name << " - FAILED: Unknown exception" << std::endl;
        }
    }
    
    void print_summary() {
        std::cout << "\n=====================================" << std::endl;
        std::cout << "Tests run: " << total_tests_ << std::endl;
        std::cout << "Tests passed: " << passed_tests_ << std::endl;
        std::cout << "Tests failed: " << (total_tests_ - passed_tests_) << std::endl;
        std::cout << "Success rate: " << (static_cast<double>(passed_tests_) / total_tests_) * 100 << "%" << std::endl;
        std::cout << "=====================================" << std::endl;
    }
    
private:
    size_t total_tests_;
    size_t passed_tests_;
};

// 测试用例
class BitsBufferTests {
public:
    static void test_basic_write_read() {
        // 测试基本的写入和读取功能
        BitsBuffer buffer(8, BitOrder::BigEndian);
        
        buffer.write_bits(4, 0b1010); // 写入4位: 1010
        buffer.write_bits(4, 0b1100); // 写入4位: 1100
        
        assert(buffer.byte_size() == 1);
        
        buffer.reset_read_pos();
        uint32_t value1 = buffer.read_bits(4);
        uint32_t value2 = buffer.read_bits(4);
        
        assert(value1 == 0b1010);
        assert(value2 == 0b1100);
    }
    
    static void test_bit_order() {
        // 测试大端和小端位序
        BitsBuffer buffer_big(8, BitOrder::BigEndian);
        BitsBuffer buffer_little(8, BitOrder::LittleEndian);
        
        // 写入相同的值，但位序不同
        buffer_big.write_bits(8, 0b10101100);
        buffer_little.write_bits(8, 0b10101100);
        
        // 读取4位，验证位序差异
        buffer_big.reset_read_pos();
        buffer_little.reset_read_pos();
        
        uint32_t big_value = buffer_big.read_bits(4);
        uint32_t little_value = buffer_little.read_bits(4);
        
        // 大端：先读最高4位 1010
        // 小端：先读最低4位 1100
        assert(big_value == 0b1010);
        assert(little_value == 0b1100);
    }
    
    static void test_cross_byte_boundary() {
        // 测试跨字节边界的写入和读取
        BitsBuffer buffer(8, BitOrder::BigEndian);
        
        // 写入6位，跨越字节边界
        buffer.write_bits(6, 0b111111); // 0b111111
        buffer.write_bits(4, 0b1010);    // 0b1010
        
        assert(buffer.byte_size() == 2);
        
        buffer.reset_read_pos();
        uint32_t value1 = buffer.read_bits(6);
        uint32_t value2 = buffer.read_bits(4);
        
        assert(value1 == 0b111111);
        assert(value2 == 0b1010);
    }
    
    static void test_different_bit_lengths() {
        // 测试不同位长度的写入和读取
        BitsBuffer buffer(16, BitOrder::BigEndian);
        
        buffer.write_bits(1, 1);   // 0b1
        buffer.write_bits(2, 3);   // 0b11
        buffer.write_bits(3, 7);   // 0b111
        buffer.write_bits(4, 15);  // 0b1111
        buffer.write_bits(5, 31);  // 0b11111
        buffer.write_bits(6, 63);  // 0b111111
        buffer.write_bits(7, 127); // 0b1111111
        buffer.write_bits(8, 255); // 0b11111111
        
        buffer.reset_read_pos();
        
        assert(buffer.read_bits(1) == 1);
        assert(buffer.read_bits(2) == 3);
        assert(buffer.read_bits(3) == 7);
        assert(buffer.read_bits(4) == 15);
        assert(buffer.read_bits(5) == 31);
        assert(buffer.read_bits(6) == 63);
        assert(buffer.read_bits(7) == 127);
        assert(buffer.read_bits(8) == 255);
    }
    
    static void test_read_position_management() {
        // 测试读取位置管理
        BitsBuffer buffer(8, BitOrder::BigEndian);
        
        buffer.write_bits(8, 0b11001100);
        
        // 读取前4位
        buffer.reset_read_pos();
        uint32_t value1 = buffer.read_bits(4);
        assert(value1 == 0b1100);
        assert(buffer.get_read_pos() == 4);
        
        // 设置读取位置到开始
        buffer.set_read_pos(0);
        assert(buffer.get_read_pos() == 0);
        
        // 再次读取
        uint32_t value2 = buffer.read_bits(4);
        assert(value2 == 0b1100);
        
        // 设置读取位置到中间
        buffer.set_read_pos(2);
        uint32_t value3 = buffer.read_bits(4);
        assert(value3 == 0b0011); // 位2-5: 0011
        
        // 重置读取位置
        buffer.reset_read_pos();
        assert(buffer.get_read_pos() == 0);
    }
    
    static void test_value_range_clamping() {
        // 测试值范围钳位
        BitsBuffer buffer(8, BitOrder::BigEndian);
        
        // 写入超过位数的值，应该被自动钳位
        buffer.write_bits(4, 0b11111111); // 写入8位值到4位空间，应该被钳位为0b1111
        
        buffer.reset_read_pos();
        uint32_t value = buffer.read_bits(4);
        assert(value == 0b1111); // 应该等于4位的最大值
    }
    
    static void test_exception_handling() {
        // 测试异常处理
        BitsBuffer buffer(8, BitOrder::BigEndian);
        
        // 测试写入超过32位
        bool exception_thrown = false;
        try {
            buffer.write_bits(33, 1);
        } catch (const std::invalid_argument&) {
            exception_thrown = true;
        }
        assert(exception_thrown);
        
        // 测试读取超过可用位数
        exception_thrown = false;
        try {
            buffer.reset_read_pos();
            buffer.read_bits(10);
        } catch (const std::out_of_range&) {
            exception_thrown = true;
        }
        assert(exception_thrown);
        
        // 测试设置无效的读取位置
        exception_thrown = false;
        try {
            buffer.set_read_pos(100);
        } catch (const std::out_of_range&) {
            exception_thrown = true;
        }
        assert(exception_thrown);
        
        // 测试构造函数初始容量过大
        exception_thrown = false;
        try {
            BitsBuffer large_buffer(2048 * 1024 * 1024, BitOrder::BigEndian); // 2GB，超过最大限制
        } catch (const std::invalid_argument&) {
            exception_thrown = true;
        }
        assert(exception_thrown);
    }
    
    static void test_buffer_operations() {
        // 测试缓冲区操作方法
        BitsBuffer buffer(8, BitOrder::BigEndian);
        
        buffer.write_bits(4, 0b1010);
        buffer.write_bits(4, 0b1100);
        
        // 测试byte_size
        assert(buffer.byte_size() == 1);
        
        // 测试to_vector
        std::vector<uint8_t> data = buffer.to_vector();
        assert(data.size() == 1);
        assert(data[0] == 0b10101100);
        
        // 测试get_bit_count和get_remaining_bits
        assert(buffer.get_bit_count() == 8);
        assert(buffer.get_remaining_bits() == 8); // 还没开始读取
        
        buffer.read_bits(4);
        assert(buffer.get_remaining_bits() == 4);
    }
    
    static void test_batch_write_optimization() {
        // 测试批量写入优化
        BitsBuffer buffer(16, BitOrder::BigEndian);
        
        // 写入整字节数据
        buffer.write_bits(8, 0xAA); // 0b10101010
        buffer.write_bits(8, 0xBB); // 0b10111011
        
        buffer.reset_read_pos();
        
        uint32_t value1 = buffer.read_bits(8);
        uint32_t value2 = buffer.read_bits(8);
        
        assert(value1 == 0xAA);
        assert(value2 == 0xBB);
    }
    
    static void test_edge_cases() {
        // 测试边界情况
        
        // 空写入
        BitsBuffer buffer1(8, BitOrder::BigEndian);
        buffer1.write_bits(0, 1); // 写入0位
        assert(buffer1.byte_size() == 0); // 没有写入任何位，应该返回0
        assert(buffer1.get_bit_count() == 0);
        
        // 32位最大值
        BitsBuffer buffer2(16, BitOrder::BigEndian);
        buffer2.write_bits(32, 0xFFFFFFFF);
        buffer2.reset_read_pos();
        uint32_t value = buffer2.read_bits(32);
        assert(value == 0xFFFFFFFF);
        
        // 初始容量为0
        BitsBuffer buffer3(0, BitOrder::BigEndian);
        buffer3.write_bits(8, 0xFF);
        assert(buffer3.byte_size() == 1);
    }
    
    static void test_rtp_header_example() {
        // 测试RTP协议头示例
        BitsBuffer rtp_buffer(12, BitOrder::BigEndian);
        
        // 写入RTP头字段
        rtp_buffer.write_bits(2, 2);     // V: 版本2
        rtp_buffer.write_bits(1, 0);     // P: 无填充
        rtp_buffer.write_bits(1, 0);     // X: 无扩展
        rtp_buffer.write_bits(4, 0);     // CC: 0个CSRC
        rtp_buffer.write_bits(1, 0);     // M: 标记
        rtp_buffer.write_bits(7, 96);    // PT: 96
        rtp_buffer.write_bits(16, 12345); // 序列号
        rtp_buffer.write_bits(32, 1000000); // 时间戳
        rtp_buffer.write_bits(32, 0x12345678); // SSRC
        
        // 验证总位数
        assert(rtp_buffer.get_bit_count() == 2 + 1 + 1 + 4 + 1 + 7 + 16 + 32 + 32);
        assert(rtp_buffer.get_bit_count() == 96); // RTP固定头96位
        
        // 验证读取
        rtp_buffer.reset_read_pos();
        assert(rtp_buffer.read_bits(2) == 2);
        assert(rtp_buffer.read_bits(1) == 0);
        assert(rtp_buffer.read_bits(1) == 0);
        assert(rtp_buffer.read_bits(4) == 0);
        assert(rtp_buffer.read_bits(1) == 0);
        assert(rtp_buffer.read_bits(7) == 96);
        assert(rtp_buffer.read_bits(16) == 12345);
        assert(rtp_buffer.read_bits(32) == 1000000);
        assert(rtp_buffer.read_bits(32) == 0x12345678);
    }
};

int main() {
    TestRunner runner;
    
    std::cout << "Running BitsBuffer Unit Tests..." << std::endl;
    std::cout << "=====================================" << std::endl;
    
    // 运行所有测试
    runner.run_test("Basic Write/Read", BitsBufferTests::test_basic_write_read);
    runner.run_test("Bit Order (BigEndian/LittleEndian)", BitsBufferTests::test_bit_order);
    runner.run_test("Cross Byte Boundary", BitsBufferTests::test_cross_byte_boundary);
    runner.run_test("Different Bit Lengths", BitsBufferTests::test_different_bit_lengths);
    runner.run_test("Read Position Management", BitsBufferTests::test_read_position_management);
    runner.run_test("Value Range Clamping", BitsBufferTests::test_value_range_clamping);
    runner.run_test("Exception Handling", BitsBufferTests::test_exception_handling);
    runner.run_test("Buffer Operations", BitsBufferTests::test_buffer_operations);
    runner.run_test("Batch Write Optimization", BitsBufferTests::test_batch_write_optimization);
    runner.run_test("Edge Cases", BitsBufferTests::test_edge_cases);
    runner.run_test("RTP Header Example", BitsBufferTests::test_rtp_header_example);
    
    // 打印测试摘要
    runner.print_summary();
    
    return 0;
}