#include "protocol_parser.h"
#include <iostream>
#include <cassert>
#include <string>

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

// 定义一个简单的测试协议结构
struct SimpleProtocol {
    uint8_t version:2;
    uint8_t type:3;
    uint16_t length:11;
    bool flag:1;
    int8_t value:8;
};

// 定义一个更复杂的测试协议结构
struct ComplexProtocol {
    uint32_t magic:16;
    uint8_t version:4;
    uint8_t reserved:4;
    uint32_t sequence:24;
    uint16_t checksum:16;
    bool enable:1;
    uint8_t options:7;
};

class ProtocolParserTests {
public:
    static void test_basic_pack_unpack() {
        // 测试基本的封装和解封装功能
        ProtocolParser parser(BitOrder::BigEndian);
        
        // 封装数据
        SimpleProtocol data = {2, 5, 1024, true, -42};
        parser.pack_bits(2, data.version);
        parser.pack_bits(3, data.type);
        parser.pack_bits(11, data.length);
        parser.pack_bool(data.flag);
        parser.pack_signed_bits(8, data.value);
        
        // 获取封装后的数据
        std::vector<uint8_t> buffer = parser.get_buffer();
        assert(buffer.size() == 4); // 2+3+11+1+8 = 25 bits → 4 bytes
        
        // 解封装数据
        ProtocolParser parser2(buffer, BitOrder::BigEndian);
        SimpleProtocol unpacked;
        unpacked.version = parser2.unpack_bits<uint8_t>(2);
        unpacked.type = parser2.unpack_bits<uint8_t>(3);
        unpacked.length = parser2.unpack_bits<uint16_t>(11);
        unpacked.flag = parser2.unpack_bool();
        unpacked.value = parser2.unpack_signed_bits<int8_t>(8);
        
        // 验证数据
        assert(unpacked.version == data.version);
        assert(unpacked.type == data.type);
        assert(unpacked.length == data.length);
        assert(unpacked.flag == data.flag);
        assert(unpacked.value == data.value);
    }
    
    static void test_complex_protocol() {
        // 测试复杂协议的封装和解封装
        ProtocolParser parser(BitOrder::BigEndian);
        
        // 封装复杂协议数据
        ComplexProtocol data = {0x1234, 3, 0, 0xABCDEF, 0x5678, true, 0x3F};
        parser.pack_bits(16, data.magic);
        parser.pack_bits(4, data.version);
        parser.pack_bits(4, data.reserved);
        parser.pack_bits(24, data.sequence);
        parser.pack_bits(16, data.checksum);
        parser.pack_bool(data.enable);
        parser.pack_bits(7, data.options);
        
        // 获取封装后的数据
        std::vector<uint8_t> buffer = parser.get_buffer();
        assert(buffer.size() == 9); // 16+4+4+24+16+1+7 = 72 bits → 9 bytes
        
        // 解封装数据
        ProtocolParser parser2(buffer, BitOrder::BigEndian);
        ComplexProtocol unpacked;
        unpacked.magic = parser2.unpack_bits<uint32_t>(16);
        unpacked.version = parser2.unpack_bits<uint8_t>(4);
        unpacked.reserved = parser2.unpack_bits<uint8_t>(4);
        unpacked.sequence = parser2.unpack_bits<uint32_t>(24);
        unpacked.checksum = parser2.unpack_bits<uint16_t>(16);
        unpacked.enable = parser2.unpack_bool();
        unpacked.options = parser2.unpack_bits<uint8_t>(7);
        
        // 验证数据
        assert(unpacked.magic == data.magic);
        assert(unpacked.version == data.version);
        assert(unpacked.reserved == data.reserved);
        assert(unpacked.sequence == data.sequence);
        assert(unpacked.checksum == data.checksum);
        assert(unpacked.enable == data.enable);
        assert(unpacked.options == data.options);
    }
    
    static void test_bit_order() {
        // 测试大端和小端位序
        ProtocolParser parser_big(BitOrder::BigEndian);
        ProtocolParser parser_little(BitOrder::LittleEndian);
        
        // 封装相同的4位数据
        uint8_t value = 0b1010; // 1010
        parser_big.pack_bits(4, value);
        parser_little.pack_bits(4, value);
        
        // 获取数据
        std::vector<uint8_t> big_data = parser_big.get_buffer();
        std::vector<uint8_t> little_data = parser_little.get_buffer();
        
        // 验证位序差异
        // BigEndian: 先写高位，所以字节为 10100000
        // LittleEndian: 先写低位，所以4位写入顺序是 0,1,0,1，字节为 01010000
        assert(big_data[0] == 0xA0); // 10100000
        assert(little_data[0] == 0x50); // 01010000
        
        // 解封装测试
        ProtocolParser parser_big2(big_data, BitOrder::BigEndian);
        ProtocolParser parser_little2(little_data, BitOrder::LittleEndian);
        
        assert(parser_big2.unpack_bits<uint8_t>(4) == value);
        assert(parser_little2.unpack_bits<uint8_t>(4) == value);
    }
    
    static void test_signed_values() {
        // 测试有符号值的封装和解封装
        ProtocolParser parser(BitOrder::BigEndian);
        
        // 封装各种有符号值
        std::vector<int32_t> values = {-128, -1, 0, 1, 127};
        for (int32_t val : values) {
            parser.pack_signed_bits(8, val);
        }
        
        // 解封装并验证
        parser.reset_read_pos();
        for (int32_t val : values) {
            int8_t unpacked = parser.unpack_signed_bits<int8_t>(8);
            assert(unpacked == val);
        }
    }
    
    static void test_byte_packing() {
        // 测试字节数组的封装和解封装
        ProtocolParser parser(BitOrder::BigEndian);
        
        // 测试数据
        uint8_t test_data[] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE};
        size_t length = sizeof(test_data) / sizeof(test_data[0]);
        
        // 封装字节数组
        parser.pack_bytes(test_data, length);
        
        // 获取数据
        std::vector<uint8_t> buffer = parser.get_buffer();
        assert(buffer.size() == length);
        
        // 验证数据
        for (size_t i = 0; i < length; ++i) {
            assert(buffer[i] == test_data[i]);
        }
        
        // 解封装字节数组
        parser.reset_read_pos();
        std::vector<uint8_t> unpacked = parser.unpack_bytes(length);
        assert(unpacked.size() == length);
        
        // 验证解封装后的数据
        for (size_t i = 0; i < length; ++i) {
            assert(unpacked[i] == test_data[i]);
        }
    }
    
    static void test_position_management() {
        // 测试读取位置管理
        ProtocolParser parser(BitOrder::BigEndian);
        
        // 封装数据
        for (uint8_t i = 0; i < 8; ++i) {
            parser.pack_bits(4, i);
        }
        
        // 测试读取位置
        parser.reset_read_pos();
        assert(parser.get_read_pos() == 0);
        
        // 读取一些数据
        uint8_t value1 = parser.unpack_bits<uint8_t>(4);
        assert(value1 == 0);
        assert(parser.get_read_pos() == 4);
        
        // 设置读取位置
        parser.set_read_pos(8);
        uint8_t value2 = parser.unpack_bits<uint8_t>(4);
        assert(value2 == 2);
        
        // 重置读取位置
        parser.reset_read_pos();
        assert(parser.get_read_pos() == 0);
        
        // 跳过一些位
        parser.skip_bits(8);
        uint8_t value3 = parser.unpack_bits<uint8_t>(4);
        assert(value3 == 2);
    }
    
    static void test_error_handling() {
        // 测试错误处理
        ProtocolParser parser(BitOrder::BigEndian);
        
        // 测试封装超过32位
        bool exception_thrown = false;
        try {
            parser.pack_bits(33, 0x1234);
        } catch (const std::invalid_argument&) {
            exception_thrown = true;
        }
        assert(exception_thrown);
        
        // 测试解封装超过可用位数
        exception_thrown = false;
        try {
            parser.unpack_bits<uint8_t>(10);
        } catch (const std::out_of_range&) {
            exception_thrown = true;
        }
        assert(exception_thrown);
        
        // 测试跳过超过可用位数
        exception_thrown = false;
        try {
            parser.skip_bits(10);
        } catch (const std::out_of_range&) {
            exception_thrown = true;
        }
        assert(exception_thrown);
    }
    
    static void test_utility_functions() {
        // 测试辅助函数
        ProtocolParser parser(BitOrder::BigEndian);
        
        // 封装一些数据
        parser.pack_bits(8, 0xAA);
        parser.pack_bits(8, 0xBB);
        
        // 测试位计数和字节大小
        assert(parser.get_bit_count() == 16);
        assert(parser.get_byte_size() == 2);
        
        // 测试剩余位数
        assert(parser.get_remaining_bits() == 16);
        
        // 测试是否有足够的位数
        assert(parser.has_enough_bits(8));
        assert(!parser.has_enough_bits(20));
        
        // 测试位序
        assert(parser.get_bit_order() == BitOrder::BigEndian);
        
        // 测试读取和剩余位数
        parser.unpack_bits<uint8_t>(8);
        assert(parser.get_remaining_bits() == 8);
    }
    
    static void test_rtp_like_protocol() {
        // 测试类似RTP协议的封装和解封装
        ProtocolParser parser(BitOrder::BigEndian);
        
        // RTP协议头字段
        uint8_t version = 2;
        bool padding = false;
        bool extension = false;
        uint8_t csrc_count = 0;
        bool marker = false;
        uint8_t payload_type = 96;
        uint16_t sequence_number = 12345;
        uint32_t timestamp = 1000000;
        uint32_t ssrc = 0x12345678;
        
        // 封装RTP头
        parser.pack_bits(2, version);
        parser.pack_bool(padding);
        parser.pack_bool(extension);
        parser.pack_bits(4, csrc_count);
        parser.pack_bool(marker);
        parser.pack_bits(7, payload_type);
        parser.pack_bits(16, sequence_number);
        parser.pack_bits(32, timestamp);
        parser.pack_bits(32, ssrc);
        
        // 验证总位数
        assert(parser.get_bit_count() == 2+1+1+4+1+7+16+32+32);
        assert(parser.get_bit_count() == 96); // RTP固定头96位
        assert(parser.get_byte_size() == 12); // 96 bits = 12 bytes
        
        // 解封装RTP头
        parser.reset_read_pos();
        
        uint8_t unpacked_version = parser.unpack_bits<uint8_t>(2);
        bool unpacked_padding = parser.unpack_bool();
        bool unpacked_extension = parser.unpack_bool();
        uint8_t unpacked_csrc_count = parser.unpack_bits<uint8_t>(4);
        bool unpacked_marker = parser.unpack_bool();
        uint8_t unpacked_payload_type = parser.unpack_bits<uint8_t>(7);
        uint16_t unpacked_sequence_number = parser.unpack_bits<uint16_t>(16);
        uint32_t unpacked_timestamp = parser.unpack_bits<uint32_t>(32);
        uint32_t unpacked_ssrc = parser.unpack_bits<uint32_t>(32);
        
        // 验证数据
        assert(unpacked_version == version);
        assert(unpacked_padding == padding);
        assert(unpacked_extension == extension);
        assert(unpacked_csrc_count == csrc_count);
        assert(unpacked_marker == marker);
        assert(unpacked_payload_type == payload_type);
        assert(unpacked_sequence_number == sequence_number);
        assert(unpacked_timestamp == timestamp);
        assert(unpacked_ssrc == ssrc);
    }
};

int main() {
    TestRunner runner;
    
    std::cout << "Running ProtocolParser Unit Tests..." << std::endl;
    std::cout << "=====================================" << std::endl;
    
    // 运行所有测试
    runner.run_test("Basic Pack/Unpack", ProtocolParserTests::test_basic_pack_unpack);
    runner.run_test("Complex Protocol", ProtocolParserTests::test_complex_protocol);
    runner.run_test("Bit Order", ProtocolParserTests::test_bit_order);
    runner.run_test("Signed Values", ProtocolParserTests::test_signed_values);
    runner.run_test("Byte Packing", ProtocolParserTests::test_byte_packing);
    runner.run_test("Position Management", ProtocolParserTests::test_position_management);
    runner.run_test("Error Handling", ProtocolParserTests::test_error_handling);
    runner.run_test("Utility Functions", ProtocolParserTests::test_utility_functions);
    runner.run_test("RTP-like Protocol", ProtocolParserTests::test_rtp_like_protocol);
    
    // 打印测试摘要
    runner.print_summary();
    
    return 0;
}
