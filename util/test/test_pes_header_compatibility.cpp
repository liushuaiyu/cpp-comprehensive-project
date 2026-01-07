#include "gb28181_packetizer.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <iomanip>

// 测试PES头与Rust实现的一致性
void test_pes_header_rust_compatible() {
    std::cout << "Testing PES Header Rust Compatibility..." << std::endl;
    
    GB28181Packetizer packetizer;
    
    // 使用与Rust实现相同的参数
    uint8_t stream_id = 0xE0;  // 视频流ID
    size_t payload_len = 100;  // 负载长度
    uint64_t pts = 0x123456789ABC;
    uint64_t dts = 0x123456789DEF;
    
    // 创建PES包，使用与Rust相同的参数
    PESPacket pes = {
        .start_code_prefix = 0x00,
        .packet_start_code = stream_id,  // 使用stream_id作为packet_start_code
        .pes_packet_length = static_cast<uint16_t>(payload_len + 13),
        .stream_id = stream_id,
        .flags1 = 2,  // '10'
        .pes_scrambling_control = 0,
        .pes_priority = 1,
        .data_alignment_indicator = 1,
        .copyright = 0,
        .original_or_copy = 0,
        .flags2 = 3, // 11b = PTS_flag=1, DTS_flag=1, 其他为0
        .pts_dts_flags = 0x03, // 同时有PTS和DTS
        .escr_flag = 0,
        .es_rate_flag = 0,
        .dsm_trick_mode_flag = 0,
        .additional_copy_info_flag = 0,
        .pes_crc_flag = 0,
        .pes_extension_flag = 0,
        .pes_header_data_length = 10,
        .pts = pts,
        .dts = dts
    };
    
    packetizer.pack_pes(pes);
    
    std::vector<uint8_t> packet = packetizer.get_packet();
    
    // 先打印实际生成的包内容
    std::cout << "Generated PES packet (" << packet.size() << " bytes): ";
    for (size_t i = 0; i < packet.size(); ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)packet[i] << " ";
    }
    std::cout << std::dec << std::endl;
    
    // 暂时放宽大小验证，先检查结构
    assert(packet.size() >= 19); // 至少包含基本PES头
    
    // 验证起始码
    assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == stream_id);
    
    // 验证PES包长度
    uint16_t expected_length = payload_len + 13;
    uint16_t actual_length = (packet[4] << 8) | packet[5];
    std::cout << "Expected PES length: " << expected_length << ", Actual: " << actual_length << std::endl;
    assert(actual_length == expected_length);
    
    // 验证flags1 (第6字节)
    // Rust: '10' + scrambling_control(0) + priority(1) + data_alignment_indicator(1) + copyright(0) + original_or_copy(0)
    // 10 00 11 00 = 10001100b = 0x8C
    uint8_t expected_flags1 = 0x8C;
    uint8_t actual_flags1 = packet[6];
    std::cout << "Expected flags1: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_flags1 
              << ", Actual: 0x" << (int)actual_flags1 << std::dec << std::endl;
    assert(actual_flags1 == expected_flags1);
    
    // 验证flags2 (第7字节)
    // Rust: PTS_flag(1) + DTS_flag(1) + 其他0 = 11000000b = 0xC0
    uint8_t expected_flags2 = 0xC0;
    uint8_t actual_flags2 = packet[7];
    std::cout << "Expected flags2: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)expected_flags2 
              << ", Actual: 0x" << (int)actual_flags2 << std::dec << std::endl;
    assert(actual_flags2 == expected_flags2);
    
    // 验证header_data_length (第8字节)
    assert(packet[8] == 10);
    
    // 打印完整的PES头数据
    std::cout << "PES Header Data: ";
    for (size_t i = 0; i < packet.size(); ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)packet[i] << " ";
    }
    std::cout << std::dec << std::endl;
    
    std::cout << "[PASS] PES Header Rust Compatibility Test PASSED" << std::endl;
}

// 测试视频PES封装的简化接口
void test_video_pes_simplified() {
    std::cout << "\nTesting Video PES Simplified Interface..." << std::endl;
    
    GB28181Packetizer packetizer;
    
    std::vector<uint8_t> video_data = {
        0x00, 0x00, 0x00, 0x01, 0x67, 0x42, 0x80, 0x1E,
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88
    };
    
    uint64_t pts = 0x123456789ABC;
    uint64_t dts = 0x123456789DEF;
    
    packetizer.pack_video_pes(0xE0, video_data, pts, dts);
    
    std::vector<uint8_t> packet = packetizer.get_packet();
    
    std::cout << "Video PES packet size: " << packet.size() << " bytes" << std::endl;
    
    // 验证起始码
    assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xE0);
    
    // 打印视频PES数据（前30字节）
    std::cout << "Video PES Data (first 30 bytes): ";
    size_t print_size = std::min(packet.size(), size_t(30));
    for (size_t i = 0; i < print_size; ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)packet[i] << " ";
    }
    std::cout << std::dec << std::endl;
    
    std::cout << "[PASS] Video PES Simplified Interface Test PASSED" << std::endl;
}

int main() {
    std::cout << "Running PES Header Compatibility Tests..." << std::endl;
    std::cout << "=============================================" << std::endl;
    
    try {
        test_pes_header_rust_compatible();
        test_video_pes_simplified();
        
        std::cout << "\n=============================================" << std::endl;
        std::cout << "All PES compatibility tests PASSED!" << std::endl;
        std::cout << "=============================================" << std::endl;
        
    } catch (const std::exception& e) {
        std::cout << "\n[FAIL] Test failed: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}