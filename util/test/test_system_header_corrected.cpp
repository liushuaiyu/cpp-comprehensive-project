#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdint>
#include <cassert>
#include "gb28181_packetizer.h"

void test_ps_system_header_rust_compatible() {
    std::cout << "Testing PS System Header Rust Compatibility..." << std::endl;
    GB28181Packetizer packetizer;
    
    PSSystemHeader system_header = {
        .system_header_length = 12,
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
        .audio_stream_id = 0xC0,
        .audio_marker_bit = 3,
        .audio_pstd_buffer_bound_scale = 0,
        .audio_pstd_buffer_size_bound = 512,
        .video_stream_id = 0xE0,
        .video_marker_bit = 3,
        .video_pstd_buffer_bound_scale = 1,
        .video_pstd_buffer_size_bound = 2048
    };
    
    packetizer.pack_ps_system_header(system_header);
    std::vector<uint8_t> packet = packetizer.get_packet();
    
    std::cout << "Generated packet (" << packet.size() << " bytes):" << std::endl;
    for (size_t i = 0; i < packet.size(); ++i) {
        std::cout << "  Byte " << i << ": 0x" << std::hex << std::setw(2) << std::setfill('0') 
                  << (int)packet[i] << std::dec << std::endl;
    }
    
    // 验证基本结构
    assert(packet.size() == 18);
    assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xBB);
    
    uint16_t length = (packet[4] << 8) | packet[5];
    assert(length == 12);
    std::cout << "✓ Basic structure verified" << std::endl;
    
    // 验证rate_bound字段
    uint8_t byte6 = packet[6];
    uint8_t byte7 = packet[7];
    uint8_t byte8 = packet[8];
    
    // 字节6: marker_bit(1) + rate_bound[21:15](7)
    uint8_t marker_bit = (byte6 >> 7) & 1;
    uint8_t rate_bound_21_15 = byte6 & 0x7F;
    assert(marker_bit == 1);
    assert(rate_bound_21_15 == 0); // 15000 >> 15 = 0
    
    // 字节7: rate_bound[14:7](8)
    uint8_t rate_bound_14_7 = byte7;
    assert(rate_bound_14_7 == 0x75); // (15000 >> 7) & 0xFF = 117
    
    // 字节8: rate_bound[6:0](7) + marker_bit2(1)
    uint8_t rate_bound_6_0 = (byte8 >> 1) & 0x7F;
    uint8_t marker_bit2 = byte8 & 1;
    assert(rate_bound_6_0 == 24); // 15000 & 0x7F = 24
    assert(marker_bit2 == 1);
    
    std::cout << "✓ Rate bound field verified (15000)" << std::endl;
    
    // 验证音频边界和标志位
    uint8_t byte9 = packet[9];
    uint8_t audio_bound = (byte9 >> 2) & 0x3F;
    uint8_t fixed_flag = (byte9 >> 1) & 1;
    uint8_t csps_flag = byte9 & 1;
    assert(audio_bound == 1);
    assert(fixed_flag == 0);
    assert(csps_flag == 1);
    
    // 验证锁定标志
    uint8_t byte10 = packet[10];
    uint8_t system_audio_lock_flag = (byte10 >> 6) & 1;
    uint8_t system_video_lock_flag = (byte10 >> 5) & 1;
    assert(system_audio_lock_flag == 1);
    assert(system_video_lock_flag == 1);
    
    std::cout << "✓ Audio/video flags verified" << std::endl;
    
    // 验证流ID
    assert(packet[12] == 0xC0); // audio_stream_id
    assert(packet[15] == 0xE0); // video_stream_id
    
    std::cout << "✓ Stream IDs verified" << std::endl;
    
    std::cout << "All basic field verifications passed!" << std::endl;
}

int main() {
    test_ps_system_header_rust_compatible();
    return 0;
}