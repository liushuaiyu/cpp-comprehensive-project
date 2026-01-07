#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdint>
#include <cassert>
#include <bitset>

// 简化的ProtocolParser类用于调试
class SimpleParser {
private:
    std::vector<uint8_t> buffer;
    int current_bit_position = 0;
    
public:
    void pack_bits(int bit_count, uint32_t value) {
        std::cout << "Packing " << bit_count << " bits with value " << value << " (0x" << std::hex << value << std::dec << ")" << std::endl;
        
        // 计算值的二进制表示
        std::cout << "Binary: ";
        for (int i = bit_count - 1; i >= 0; i--) {
            std::cout << ((value >> i) & 1);
        }
        std::cout << std::endl;
        
        // 将位添加到缓冲区
        for (int i = 0; i < bit_count; i++) {
            int bit = (value >> (bit_count - 1 - i)) & 1;
            int byte_pos = current_bit_position / 8;
            int bit_pos = current_bit_position % 8;
            
            if (byte_pos >= buffer.size()) {
                buffer.push_back(0);
            }
            
            if (bit) {
                buffer[byte_pos] |= (1 << (7 - bit_pos));
            }
            
            current_bit_position++;
        }
    }
    
    void pack_bytes(const std::vector<uint8_t>& bytes) {
        for (uint8_t byte : bytes) {
            buffer.push_back(byte);
        }
        current_bit_position += bytes.size() * 8;
    }
    
    std::vector<uint8_t> get_buffer() const {
        return buffer;
    }
    
    void print_buffer() const {
        std::cout << "Buffer: ";
        for (size_t i = 0; i < buffer.size(); i++) {
            std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << (int)buffer[i] << " ";
        }
        std::cout << std::dec << std::endl;
    }
};

void test_rate_bound_calculation() {
    std::cout << "=== Rate Bound Calculation Debug ===" << std::endl;
    
    uint32_t rate_bound = 50000;
    
    std::cout << "Rate bound value: " << rate_bound << std::endl;
    std::cout << "Hex: 0x" << std::hex << rate_bound << std::dec << std::endl;
    std::cout << "Binary (32-bit): ";
    for (int i = 31; i >= 0; i--) {
        std::cout << ((rate_bound >> i) & 1);
        if (i % 4 == 0) std::cout << " ";
    }
    std::cout << std::endl;
    
    // 计算22位表示
    std::cout << "Binary (22-bit): ";
    for (int i = 21; i >= 0; i--) {
        std::cout << ((rate_bound >> i) & 1);
        if (i % 4 == 0 && i > 0) std::cout << " ";
    }
    std::cout << std::endl;
    
    // 提取各个部分
    uint32_t rate_bound_21_15 = (rate_bound >> 15) & 0x7F; // 高7位
    uint32_t rate_bound_14_0 = rate_bound & 0x7FFF;        // 低15位
    
    std::cout << "Rate bound [21:15]: " << rate_bound_21_15 << " (0x" << std::hex << rate_bound_21_15 << std::dec << ")" << std::endl;
    std::cout << "Rate bound [14:0]: " << rate_bound_14_0 << " (0x" << std::hex << rate_bound_14_0 << std::dec << ")" << std::endl;
    
    // 计算期望的字节6
    uint8_t marker_bit = 1;
    uint8_t byte6 = (marker_bit << 7) | rate_bound_21_15;
    std::cout << "Expected byte 6: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)byte6 << std::dec << std::endl;
    std::cout << "Binary: 1" << std::bitset<7>(rate_bound_21_15) << std::endl;
}

void test_ps_system_header_packing() {
    std::cout << "\n=== PS System Header Packing Test ===" << std::endl;
    
    SimpleParser parser;
    
    // 起始码：0x000001BB
    parser.pack_bytes({0x00, 0x00, 0x01, 0xBB});
    
    // 系统头长度（16位）
    parser.pack_bits(16, 12);
    
    std::cout << "\n--- Byte 6 Calculation ---" << std::endl;
    
    // marker_bit (1位)
    parser.pack_bits(1, 1);
    
    // 码率边界（22位）- 这里我们分两部分来验证
    std::cout << "Packing rate_bound = 50000:" << std::endl;
    std::cout << "High 7 bits [21:15]: " << ((50000 >> 15) & 0x7F) << std::endl;
    std::cout << "Low 15 bits [14:0]: " << (50000 & 0x7FFF) << std::endl;
    parser.pack_bits(22, 50000);
    
    parser.print_buffer();
    
    // 验证字节6
    std::vector<uint8_t> buffer = parser.get_buffer();
    if (buffer.size() >= 7) {
        uint8_t byte6 = buffer[6];
        std::cout << "\nByte 6 analysis:" << std::endl;
        std::cout << "Actual value: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)byte6 << std::dec << std::endl;
        std::cout << "Binary: " << std::bitset<8>(byte6) << std::endl;
        std::cout << "Expected: 0x80 (marker_bit=1, rate_bound[21:15]=0)" << std::endl;
        std::cout << "Actual:   0x" << std::hex << std::setw(2) << std::setfill('0') << (int)byte6 << " (marker_bit=1, rate_bound[21:15]=" << ((byte6 & 0x7F)) << ")" << std::dec << std::endl;
    }
}

void test_correct_rate_bound_value() {
    std::cout << "\n=== Finding Correct Rate Bound Value ===" << std::endl;
    
    // 找到使rate_bound[21:15] = 0的值
    for (int test_value = 0; test_value < 32768; test_value += 1000) {
        uint32_t high_7_bits = (test_value >> 15) & 0x7F;
        if (high_7_bits == 0) {
            std::cout << "Found suitable rate_bound: " << test_value << " (high 7 bits = 0)" << std::endl;
            break;
        }
    }
    
    // 验证15000
    uint32_t test_rate = 15000;
    uint32_t high_7_bits = (test_rate >> 15) & 0x7F;
    std::cout << "Testing rate_bound = " << test_rate << ": high_7_bits = " << high_7_bits << std::endl;
    
    if (high_7_bits == 0) {
        std::cout << "15000 is suitable!" << std::endl;
    }
}

int main() {
    test_rate_bound_calculation();
    test_ps_system_header_packing();
    test_correct_rate_bound_value();
    
    return 0;
}