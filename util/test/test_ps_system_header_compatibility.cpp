#include <iostream>
#include <vector>
#include <iomanip>
#include <cassert>
#include "gb28181_packetizer.h"

// PS系统头兼容性测试
void test_ps_system_header_rust_compatible() {
    std::cout << "Testing PS System Header Rust Compatibility..." << std::endl;
    GB28181Packetizer packetizer;
    
    // 使用与Rust实现相同的参数
    PSSystemHeader system_header = {
        .system_header_length = 12,  // 18 - 6 = 12
        .marker_bit = 1,
        .rate_bound = 15000,
        .marker_bit2 = 1,
        .audio_bound = 1,
        .fixed_flag = 0,
        .csps_flag = 1,
        .system_audio_lock_flag = 1,
        .system_video_lock_flag = 1,
        .marker_bit3 = 1,
        .video_bound = 1,
        .packet_rate_restriction_flag = 0,
        .reserved_bits = 0x7F,
        // 音频流边界
        .audio_stream_id = 0xC0,
        .audio_marker_bit = 3,
        .audio_pstd_buffer_bound_scale = 0,
        .audio_pstd_buffer_size_bound = 512,
        // 视频流边界
        .video_stream_id = 0xE0,
        .video_marker_bit = 3,
        .video_pstd_buffer_bound_scale = 1,
        .video_pstd_buffer_size_bound = 2048
    };
    
    packetizer.pack_ps_system_header(system_header);
    
    std::vector<uint8_t> packet = packetizer.get_packet();
    
    // 打印实际生成的包内容
    std::cout << "Generated PS System Header (" << packet.size() << " bytes): ";
    for (size_t i = 0; i < packet.size(); ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)packet[i] << " ";
    }
    std::cout << std::dec << std::endl;
    
    // 验证总长度
    assert(packet.size() == 18); // PS系统头固定18字节
    
    // 验证起始码
    assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xBB);
    
    // 验证系统头长度（字节4-5）
    uint16_t expected_length = 12;
    uint16_t actual_length = (packet[4] << 8) | packet[5];
    std::cout << "Expected system header length: " << expected_length << ", Actual: " << actual_length << std::endl;
    assert(actual_length == expected_length);
    
    // 验证各个字段的位组合
    // 字节6: marker_bit(1) + rate_bound[21:16](7) = 1 + (15000 >> 16 & 0x7F)
    uint8_t expected_byte6 = (1 << 7) | ((15000 >> 16) & 0x7F);
    uint8_t actual_byte6 = packet[6];
    std::cout << "Expected byte 6: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte6 
              << ", Actual: 0x" << (int)actual_byte6 << std::dec << std::endl;
    assert(actual_byte6 == expected_byte6);
    
    // 字节7: rate_bound[15:8](8)
    uint8_t expected_byte7 = (15000 >> 8) & 0xFF;
    uint8_t actual_byte7 = packet[7];
    std::cout << "Expected byte 7: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte7 
              << ", Actual: 0x" << (int)actual_byte7 << std::dec << std::endl;
    assert(actual_byte7 == expected_byte7);
    
    // 字节8: rate_bound[7:0](7) + marker_bit2(1) = (15000 & 0xFF) << 1 | 1
    uint8_t expected_byte8 = ((15000 & 0xFF) << 1) | 1;
    uint8_t actual_byte8 = packet[8];
    std::cout << "Expected byte 8: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte8 
              << ", Actual: 0x" << (int)actual_byte8 << std::dec << std::endl;
    assert(actual_byte8 == expected_byte8);
    
    // 字节9: audio_bound(6) + fixed_flag(1) + csps_flag(1) = 1 << 2 | 0 << 1 | 1
    uint8_t expected_byte9 = (1 << 2) | (0 << 1) | 1;
    uint8_t actual_byte9 = packet[9];
    std::cout << "Expected byte 9: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte9 
              << ", Actual: 0x" << (int)actual_byte9 << std::dec << std::endl;
    assert(actual_byte9 == expected_byte9);
    
    // 字节10: system_audio_lock_flag(1) + system_video_lock_flag(1) + 其他0 = 1 << 6 | 1 << 5
    uint8_t expected_byte10 = (1 << 6) | (1 << 5);
    uint8_t actual_byte10 = packet[10];
    std::cout << "Expected byte 10: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte10 
              << ", Actual: 0x" << (int)actual_byte10 << std::dec << std::endl;
    assert(actual_byte10 == expected_byte10);
    
    // 字节11: marker_bit3(1) + video_bound(5) + packet_rate_restriction_flag(1) + reserved_bits[6:1](1) = 1 << 7 | 1 << 3 | 0 << 2 | 1
    uint8_t expected_byte11 = (1 << 7) | (1 << 3) | (0 << 2) | 1;
    uint8_t actual_byte11 = packet[11];
    std::cout << "Expected byte 11: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte11 
              << ", Actual: 0x" << (int)actual_byte11 << std::dec << std::endl;
    assert(actual_byte11 == expected_byte11);
    
    // 字节12: reserved_bits[7:0](7) + 预留1位 = 0x7F << 1 | 0
    uint8_t expected_byte12 = (0x7F << 1) | 0;
    uint8_t actual_byte12 = packet[12];
    std::cout << "Expected byte 12: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte12 
              << ", Actual: 0x" << (int)actual_byte12 << std::dec << std::endl;
    assert(actual_byte12 == expected_byte12);
    
    // 验证音频流边界部分
    assert(packet[13] == 0xC0); // audio_stream_id
    
    // 字节14: audio_marker_bit(2) + audio_pstd_buffer_bound_scale(1) + audio_pstd_buffer_size_bound[12:5](5)
    uint8_t expected_byte14 = (3 << 6) | (0 << 5) | ((512 >> 5) & 0x1F);
    uint8_t actual_byte14 = packet[14];
    std::cout << "Expected byte 14: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte14 
              << ", Actual: 0x" << (int)actual_byte14 << std::dec << std::endl;
    assert(actual_byte14 == expected_byte14);
    
    // 字节15: audio_pstd_buffer_size_bound[4:0](5) + 其他3位 = (512 & 0x1F) << 3
    uint8_t expected_byte15 = (512 & 0x1F) << 3;
    uint8_t actual_byte15 = packet[15];
    std::cout << "Expected byte 15: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte15 
              << ", Actual: 0x" << (int)actual_byte15 << std::dec << std::endl;
    assert(actual_byte15 == expected_byte15);
    
    // 验证视频流边界部分
    assert(packet[16] == 0xE0); // video_stream_id
    
    // 字节17: video_marker_bit(2) + video_pstd_buffer_bound_scale(1) + video_pstd_buffer_size_bound[12:5](5)
    uint8_t expected_byte17 = (3 << 6) | (1 << 5) | ((2048 >> 5) & 0x1F);
    uint8_t actual_byte17 = packet[17];
    std::cout << "Expected byte 17: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_byte17 
              << ", Actual: 0x" << (int)actual_byte17 << std::dec << std::endl;
    assert(actual_byte17 == expected_byte17);
    
    std::cout << "[PASS] PS System Header Rust Compatibility Test PASSED" << std::endl;
}

int main() {
    try {
        test_ps_system_header_rust_compatible();
        std::cout << "All PS System Header tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}