#include <iostream>
#include <vector>
#include <iomanip>
#include <cassert>
#include "protocol_parser.h"

void test_simple_bit_packing() {
    std::cout << "=== Testing Simple Bit Packing ===" << std::endl;
    ProtocolParser parser(BitOrder::BigEndian);
    
    // 测试1：1位 + 7位
    std::cout << "\nTest 1: 1 bit (1) + 7 bits (0x01)" << std::endl;
    parser.pack_bits(1, 1);    // marker_bit = 1
    parser.pack_bits(7, 0x01); // rate_bound[21:16] = 0x01
    
    std::vector<uint8_t> packet1 = parser.get_buffer();
    std::cout << "Expected: 0x81 (10000001)" << std::endl;
    std::cout << "Actual:   0x" << std::hex << std::setw(2) << std::setfill('0') << (int)packet1[0] << std::dec << std::endl;
    
    // 测试2：1位 + 7位 (0x00)
    parser = ProtocolParser(BitOrder::BigEndian);
    std::cout << "\nTest 2: 1 bit (1) + 7 bits (0x00)" << std::endl;
    parser.pack_bits(1, 1);    // marker_bit = 1
    parser.pack_bits(7, 0x00); // rate_bound[21:16] = 0x00
    
    std::vector<uint8_t> packet2 = parser.get_buffer();
    std::cout << "Expected: 0x80 (10000000)" << std::endl;
    std::cout << "Actual:   0x" << std::hex << std::setw(2) << std::setfill('0') << (int)packet2[0] << std::dec << std::endl;
    
    // 测试3：验证50000的位分解
    parser = ProtocolParser(BitOrder::BigEndian);
    std::cout << "\nTest 3: 50000 bit decomposition" << std::endl;
    uint32_t rate_bound = 50000;
    uint8_t rate_high7 = (rate_bound >> 16) & 0x7F;  // [21:16]
    uint8_t rate_mid8 = (rate_bound >> 8) & 0xFF;    // [15:8] 
    uint8_t rate_low8 = rate_bound & 0xFF;           // [7:0]
    
    std::cout << "rate_bound = " << rate_bound << std::endl;
    std::cout << "rate_bound[21:16] = " << (int)rate_high7 << " (0x" << std::hex << (int)rate_high7 << std::dec << ")" << std::endl;
    std::cout << "rate_bound[15:8] = " << (int)rate_mid8 << " (0x" << std::hex << (int)rate_mid8 << std::dec << ")" << std::endl;
    std::cout << "rate_bound[7:0] = " << (int)rate_low8 << " (0x" << std::hex << (int)rate_low8 << std::dec << ")" << std::endl;
    
    parser.pack_bits(1, 1);
    parser.pack_bits(7, rate_high7);
    parser.pack_bits(8, rate_mid8);
    parser.pack_bits(6, (rate_low8 >> 2) & 0x3F); // [7:2]
    parser.pack_bits(1, (rate_low8 >> 1) & 1);    // [1]
    parser.pack_bits(1, rate_low8 & 1);           // [0] + marker_bit2
    
    std::vector<uint8_t> packet3 = parser.get_buffer();
    std::cout << "First 4 bytes: ";
    for (size_t i = 0; i < std::min(packet3.size(), size_t(4)); ++i) {
        std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << (int)packet3[i] << " ";
    }
    std::cout << std::dec << std::endl;
}

int main() {
    test_simple_bit_packing();
    return 0;
}