#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdint>
#include <cassert>
#include "gb28181_packetizer.h"

void test_complete_system_header_analysis() {
    std::cout << "=== Complete PS System Header Analysis ===" << std::endl;
    
    GB28181Packetizer packetizer;
    
    PSSystemHeader system_header = {
        .system_header_length = 12,
        .marker_bit = 1,
        .rate_bound = 15000,  // 修正后的值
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
        std::cout << "Byte " << i << ": 0x" << std::hex << std::setw(2) << std::setfill('0') 
                  << (int)packet[i] << std::dec << std::endl;
    }
    
    std::cout << "\n=== Detailed Field Analysis ===" << std::endl;
    
    // 分析每个字节的位组成
    std::cout << "Byte 0-3 (Start code): " 
              << "0x" << std::hex << std::setw(2) << std::setfill('0') << (int)packet[0]
              << " 0x" << std::setw(2) << (int)packet[1]
              << " 0x" << std::setw(2) << (int)packet[2]
              << " 0x" << std::setw(2) << (int)packet[3] << std::dec << std::endl;
    
    // 字节4-5: system_header_length
    uint16_t length = (packet[4] << 8) | packet[5];
    std::cout << "Bytes 4-5 (System header length): " << length << std::endl;
    
    // 字节6: marker_bit(1) + rate_bound[21:15](7)
    uint8_t byte6 = packet[6];
    uint8_t marker_bit = (byte6 >> 7) & 1;
    uint8_t rate_bound_21_15 = byte6 & 0x7F;
    std::cout << "Byte 6: 0x" << std::hex << (int)byte6 << std::dec 
              << " = marker_bit(" << (int)marker_bit << ") + rate_bound[21:15](" << (int)rate_bound_21_15 << ")" << std::endl;
    
    // 字节7: rate_bound[14:7](8)
    uint8_t byte7 = packet[7];
    uint8_t rate_bound_14_7 = byte7;
    std::cout << "Byte 7: 0x" << std::hex << (int)byte7 << std::dec 
              << " = rate_bound[14:7](" << (int)rate_bound_14_7 << ")" << std::endl;
    
    // 字节8: rate_bound[6:0](7) + marker_bit2(1)
    uint8_t byte8 = packet[8];
    uint8_t rate_bound_6_0 = (byte8 >> 1) & 0x7F;
    uint8_t marker_bit2 = byte8 & 1;
    std::cout << "Byte 8: 0x" << std::hex << (int)byte8 << std::dec 
              << " = rate_bound[6:0](" << (int)rate_bound_6_0 << ") + marker_bit2(" << (int)marker_bit2 << ")" << std::endl;
    
    // 验证rate_bound的正确性
    uint32_t reconstructed_rate_bound = (rate_bound_21_15 << 15) | (rate_bound_14_7 << 7) | rate_bound_6_0;
    std::cout << "Reconstructed rate_bound: " << reconstructed_rate_bound << " (expected: " << system_header.rate_bound << ")" << std::endl;
    
    // 字节9: audio_bound(6) + fixed_flag(1) + csps_flag(1)
    uint8_t byte9 = packet[9];
    uint8_t audio_bound = (byte9 >> 2) & 0x3F;
    uint8_t fixed_flag = (byte9 >> 1) & 1;
    uint8_t csps_flag = byte9 & 1;
    std::cout << "Byte 9: 0x" << std::hex << (int)byte9 << std::dec 
              << " = audio_bound(" << (int)audio_bound << ") + fixed_flag(" << (int)fixed_flag << ") + csps_flag(" << (int)csps_flag << ")" << std::endl;
    
    // 字节10: 其他标志位
    uint8_t byte10 = packet[10];
    uint8_t system_audio_lock_flag = (byte10 >> 6) & 1;
    uint8_t system_video_lock_flag = (byte10 >> 5) & 1;
    uint8_t other_flags = byte10 & 0x1F;
    std::cout << "Byte 10: 0x" << std::hex << (int)byte10 << std::dec 
              << " = system_audio_lock_flag(" << (int)system_audio_lock_flag 
              << ") + system_video_lock_flag(" << (int)system_video_lock_flag 
              << ") + other(" << (int)other_flags << ")" << std::endl;
    
    // 字节11: marker_bit3(1) + video_bound(5) + packet_rate_restriction_flag(1) + reserved_bits[6](1)
    uint8_t byte11 = packet[11];
    uint8_t marker_bit3 = (byte11 >> 7) & 1;
    uint8_t video_bound = (byte11 >> 2) & 0x1F;
    uint8_t packet_rate_restriction_flag = (byte11 >> 1) & 1;
    uint8_t reserved_bit = byte11 & 1;
    std::cout << "Byte 11: 0x" << std::hex << (int)byte11 << std::dec 
              << " = marker_bit3(" << (int)marker_bit3 
              << ") + video_bound(" << (int)video_bound 
              << ") + packet_rate_restriction_flag(" << (int)packet_rate_restriction_flag 
              << ") + reserved_bit(" << (int)reserved_bit << ")" << std::endl;
    
    // 字节12: reserved_bits[6:0](7) + 预留1位
    uint8_t byte12 = packet[12];
    uint8_t reserved_bits_6_0 = (byte12 >> 1) & 0x7F;
    uint8_t reserved_bit2 = byte12 & 1;
    std::cout << "Byte 12: 0x" << std::hex << (int)byte12 << std::dec 
              << " = reserved_bits[6:0](" << (int)reserved_bits_6_0 
              << ") + reserved_bit(" << (int)reserved_bit2 << ")" << std::endl;
    
    // 字节13-14: audio_stream_id + audio_marker_bit(2)
    uint8_t byte13 = packet[13];
    uint8_t audio_stream_id = byte13;
    std::cout << "Byte 13: 0x" << std::hex << (int)byte13 << std::dec 
              << " = audio_stream_id(" << (int)audio_stream_id << ")" << std::endl;
    
    uint8_t byte14 = packet[14];
    uint8_t audio_marker_bit = (byte14 >> 6) & 3;
    uint8_t audio_pstd_buffer_bound_scale = (byte14 >> 5) & 1;
    uint8_t audio_pstd_buffer_size_bound_12_8 = (byte14 >> 0) & 0x1F;
    std::cout << "Byte 14: 0x" << std::hex << (int)byte14 << std::dec 
              << " = audio_marker_bit(" << (int)audio_marker_bit 
              << ") + audio_pstd_buffer_bound_scale(" << (int)audio_pstd_buffer_bound_scale 
              << ") + audio_pstd_buffer_size_bound[12:8](" << (int)audio_pstd_buffer_size_bound_12_8 << ")" << std::endl;
    
    uint8_t byte15 = packet[15];
    uint8_t audio_pstd_buffer_size_bound_7_0 = byte15;
    std::cout << "Byte 15: 0x" << std::hex << (int)byte15 << std::dec 
              << " = audio_pstd_buffer_size_bound[7:0](" << (int)audio_pstd_buffer_size_bound_7_0 << ")" << std::endl;
    
    uint16_t reconstructed_audio_buffer = (audio_pstd_buffer_size_bound_12_8 << 8) | audio_pstd_buffer_size_bound_7_0;
    std::cout << "Reconstructed audio buffer size: " << reconstructed_audio_buffer << " (expected: " << system_header.audio_pstd_buffer_size_bound << ")" << std::endl;
    
    // 继续分析剩余字节...
    std::cout << "\n=== Continuing Analysis ===" << std::endl;
    for (size_t i = 16; i < packet.size(); ++i) {
        std::cout << "Byte " << i << ": 0x" << std::hex << std::setw(2) << std::setfill('0') 
                  << (int)packet[i] << std::dec << std::endl;
    }
}

int main() {
    test_complete_system_header_analysis();
    return 0;
}