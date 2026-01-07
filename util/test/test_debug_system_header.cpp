#include <iostream>
#include <vector>
#include <iomanip>
#include <cassert>
#include "gb28181_packetizer.h"

void debug_system_header_bits() {
    std::cout << "=== Debugging PS System Header Bit Layout ===" << std::endl;
    GB28181Packetizer packetizer;
    
    PSSystemHeader header = {
        .system_header_length = 12,
        .marker_bit = 1,
        .rate_bound = 50000,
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
    
    std::cout << "Input values:" << std::endl;
    std::cout << "  marker_bit: " << (int)header.marker_bit << std::endl;
    std::cout << "  rate_bound: " << header.rate_bound << " (0x" << std::hex << header.rate_bound << std::dec << ")" << std::endl;
    std::cout << "  rate_bound binary: ";
    for (int i = 31; i >= 0; --i) {
        std::cout << ((header.rate_bound >> i) & 1);
        if (i % 4 == 0) std::cout << " ";
    }
    std::cout << std::endl;
    std::cout << "  rate_bound[21:16]: " << ((header.rate_bound >> 16) & 0x7F) << " (0x" << std::hex << ((header.rate_bound >> 16) & 0x7F) << std::dec << ")" << std::endl;
    std::cout << "  rate_bound[15:8]: " << ((header.rate_bound >> 8) & 0xFF) << " (0x" << std::hex << ((header.rate_bound >> 8) & 0xFF) << std::dec << ")" << std::endl;
    std::cout << "  rate_bound[7:0]: " << (header.rate_bound & 0xFF) << " (0x" << std::hex << (header.rate_bound & 0xFF) << std::dec << ")" << std::endl;
    
    packetizer.pack_ps_system_header(header);
    std::vector<uint8_t> packet = packetizer.get_packet();
    
    std::cout << "\nGenerated packet (" << packet.size() << " bytes):" << std::endl;
    for (size_t i = 0; i < packet.size(); ++i) {
        std::cout << "Byte " << i << ": 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)packet[i] 
                  << " = 0b" << std::setw(8) << std::setfill('0');
        for (int bit = 7; bit >= 0; --bit) {
            std::cout << ((packet[i] >> bit) & 1);
        }
        std::cout << std::dec << std::endl;
    }
    
    std::cout << "\nByte 6 analysis:" << std::endl;
    std::cout << "  Expected: marker_bit(1) + rate_bound[21:16](7) = 1 << 7 | " << ((50000 >> 16) & 0x7F) 
              << " = 0x" << std::hex << ((1 << 7) | ((50000 >> 16) & 0x7F)) << std::dec << std::endl;
    std::cout << "  Actual: 0x" << std::hex << (int)packet[6] << std::dec << std::endl;
    std::cout << "  Binary: ";
    for (int bit = 7; bit >= 0; --bit) {
        std::cout << ((packet[6] >> bit) & 1);
    }
    std::cout << std::endl;
    
    // 重新计算实际提取的rate_bound[21:16]
    uint8_t extracted_rate_bound_high = packet[6] & 0x7F; // 去掉marker_bit
    std::cout << "  Extracted rate_bound[21:16]: " << (int)extracted_rate_bound_high << std::endl;
}

int main() {
    debug_system_header_bits();
    return 0;
}