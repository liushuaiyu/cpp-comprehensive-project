#include "gb28181_packetizer.h"
#include <iostream>
#include <cassert>
#include <vector>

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

class GB28181PacketizerTests {
public:
    static void test_rtp_header_packing() {
        // 测试RTP头封装
        GB28181Packetizer packetizer;
        
        RTPHeader rtp_header = {
            .version = 2,
            .padding = false,
            .extension = false,
            .csrc_count = 0,
            .marker = true,
            .payload_type = 96,
            .sequence_number = 12345,
            .timestamp = 1000000,
            .ssrc = 0x12345678
        };
        
        packetizer.pack_rtp_header(rtp_header);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() == 12); // RTP头固定12字节
        
        // 验证RTP头关键字段
        assert(packet[0] == 0x80); // 版本2，无填充，无扩展，无CSRC
        assert(packet[1] == 0xE0); // 标记位1，负载类型96 (128 | 96 = 224 = 0xE0)
    }
    
    static void test_ps_header_packing() {
        // 测试PS头封装
        GB28181Packetizer packetizer;
        
        PSHeader ps_header = {
            .system_clock_reference_base = 0x123456789ABC,
            .system_clock_reference_extension = 0x123,
            .program_mux_rate = 0x123456
        };
        
        packetizer.pack_ps_header(ps_header);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() >= 14); // PS头至少14字节
        
        // 验证PS头起始码
        assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xBA);
    }
    
    static void test_ps_system_header_packing() {
        // 测试PS系统头封装
        GB28181Packetizer packetizer;
        
        // 使用与Rust实现相同的参数
        PSSystemHeader system_header = {
            .system_header_length = 12,  // 18 - 6 = 12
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
        assert(packet.size() >= 6); // PS系统头至少6字节
        
        // 验证PS系统头起始码
        assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xBB);
    }
    
    static void test_psm_packing() {
        // 测试PSM封装
        GB28181Packetizer packetizer;
        
        PSMap psm = {
            .program_stream_map_length = 0x1234,
            .current_next_indicator = 0x1,
            .reserved_bits1 = 0x3,
            .program_stream_map_version = 0x1F,
            .reserved_bits2 = 0x7F,
            .marker_bit = 0x1,
            .program_stream_info_length = 0x0000,
            .elementary_stream_map_length = 0x0018,
            .elementary_streams = {
                {0x1B, 0xE0, 0x0000}, // 视频流 (H.264)
                {0x0F, 0xC0, 0x0000}  // 音频流 (PCMA)
            },
            .crc32 = 0x12345678
        };
        
        packetizer.pack_psm(psm);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() >= 20); // PSM至少20字节
        
        // 验证PSM起始码
        assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xBC);
    }
    
    static void test_psm_packing_rust_compatible() {
        // 测试与Rust实现兼容的PSM封装
        GB28181Packetizer packetizer;
        
        PSMap psm = {
            .program_stream_map_length = 18,
            .current_next_indicator = 1,
            .reserved_bits1 = 3,
            .program_stream_map_version = 0,
            .reserved_bits2 = 0x7F,
            .marker_bit = 1,
            .program_stream_info_length = 0,
            .elementary_stream_map_length = 8,
            .elementary_streams = {
                {0x1B, 0xE0, 0x0000}, // 视频流 (H.264)
                {0x90, 0xC0, 0x0000}  // 音频流 (G711)
            },
            .crc32 = 0x45BDDCF4
        };
        
        packetizer.pack_psm(psm);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() == 24); // PSM固定24字节（与Rust实现一致）
        
        // 验证PSM起始码
        assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xBC);
        
        // 打印封装后的数据
        std::cout << "Packed PSM Data: ";
        for (uint8_t byte : packet) {
            printf("%02X ", byte);
        }
        std::cout << std::endl;
    }
    
    static void test_pes_packing() {
        // 测试PES封装
        GB28181Packetizer packetizer;
        
        PESPacket pes = {
            .start_code_prefix = 0x00,
            .packet_start_code = 0xE0, // 视频流
            .pes_packet_length = 0x1234,
            .stream_id = 0xE0,
            .pes_scrambling_control = 0x00,
            .pes_priority = 0x01,
            .data_alignment_indicator = 0x01,
            .copyright = 0x00,
            .original_or_copy = 0x01,
            .pts_dts_flags = 0x03, // 同时有PTS和DTS
            .escr_flag = 0x00,
            .es_rate_flag = 0x00,
            .dsm_trick_mode_flag = 0x00,
            .additional_copy_info_flag = 0x00,
            .pes_crc_flag = 0x00,
            .pes_extension_flag = 0x00,
            .pes_header_data_length = 10,
            .pts = 0x123456789ABC,
            .dts = 0x123456789DEF
        };
        
        packetizer.pack_pes(pes);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() >= 14); // PES头至少14字节
        
        // 验证PES头起始码
        assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xE0);
    }
    
    static void test_video_pes_packing() {
        // 测试视频PES封装
        GB28181Packetizer packetizer;
        
        // 模拟H.264视频数据（SPS）
        std::vector<uint8_t> video_data = {
            0x00, 0x00, 0x00, 0x01, 0x67, 0x42, 0x80, 0x1E,
            0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88
        };
        
        uint64_t pts = 0x123456789ABC;
        uint64_t dts = 0x123456789DEF;
        
        packetizer.pack_video_pes(0xE0, video_data, pts, dts);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() >= 24); // 至少包含PES头和视频数据
        
        // 验证PES头起始码
        assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xE0);
    }
    
    static void test_audio_pes_packing() {
        // 测试音频PES封装
        GB28181Packetizer packetizer;
        
        // 模拟PCMA音频数据
        std::vector<uint8_t> audio_data = {
            0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
            0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF
        };
        
        uint64_t pts = 0x123456789ABC;
        uint64_t dts = 0x123456789DEF;
        
        packetizer.pack_audio_pes(0xC0, audio_data, pts, dts);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() >= 24); // 至少包含PES头和音频数据
        
        // 验证PES头起始码
        assert(packet[0] == 0x00 && packet[1] == 0x00 && packet[2] == 0x01 && packet[3] == 0xC0);
    }
    
    static void test_complete_packet_packing() {
        // 测试完整的GB28181包封装流程
        GB28181Packetizer packetizer;
        
        // 1. 封装RTP头
        RTPHeader rtp_header = {
            .version = 2,
            .padding = false,
            .extension = false,
            .csrc_count = 0,
            .marker = true,
            .payload_type = 96,
            .sequence_number = 12345,
            .timestamp = 1000000,
            .ssrc = 0x12345678
        };
        packetizer.pack_rtp_header(rtp_header);
        
        // 2. 封装PS头
        PSHeader ps_header = {
            .system_clock_reference_base = 0x123456789ABC,
            .system_clock_reference_extension = 0x123,
            .program_mux_rate = 0x123456
        };
        packetizer.pack_ps_header(ps_header);
        
        // 3. 封装PS系统头
        PSSystemHeader system_header = {
            .system_header_length = 12,  // 18 - 6 = 12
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
        
        // 4. 封装PSM
        PSMap psm = {
            .program_stream_map_length = 0x18,
            .current_next_indicator = 0x1,
            .reserved_bits1 = 0x3,
            .program_stream_map_version = 0x00,
            .reserved_bits2 = 0x7F,
            .marker_bit = 0x1,
            .program_stream_info_length = 0x0000,
            .elementary_stream_map_length = 0x0010,
            .elementary_streams = {
                {0x1B, 0xE0, 0x0000}, // 视频流 (H.264)
                {0x0F, 0xC0, 0x0000}  // 音频流 (PCMA)
            },
            .crc32 = 0x12345678
        };
        packetizer.pack_psm(psm);
        
        std::vector<uint8_t> packet = packetizer.get_packet();
        assert(packet.size() > 0); // 包大小必须大于0
        
        // 验证RTP头起始字节
        assert(packet[0] == 0x80);
        
        // 验证PS头起始码
        bool ps_header_found = false;
        for (size_t i = 12; i < packet.size() - 3; ++i) {
            if (packet[i] == 0x00 && packet[i+1] == 0x00 && packet[i+2] == 0x01 && packet[i+3] == 0xBA) {
                ps_header_found = true;
                break;
            }
        }
        assert(ps_header_found);
    }
    
    static void test_packetizer_reset() {
        // 测试重置功能
        GB28181Packetizer packetizer;
        
        // 封装一些数据
        RTPHeader rtp_header = {
            .version = 2,
            .padding = false,
            .extension = false,
            .csrc_count = 0,
            .marker = true,
            .payload_type = 96,
            .sequence_number = 12345,
            .timestamp = 1000000,
            .ssrc = 0x12345678
        };
        packetizer.pack_rtp_header(rtp_header);
        
        assert(packetizer.get_byte_size() == 12);
        
        // 重置
        packetizer.reset();
        assert(packetizer.get_byte_size() == 0);
        
        // 重新封装数据
        packetizer.pack_rtp_header(rtp_header);
        assert(packetizer.get_byte_size() == 12);
    }
};

int main() {
    TestRunner runner;
    
    std::cout << "Running GB28181Packetizer Unit Tests..." << std::endl;
    std::cout << "=====================================" << std::endl;
    
    // 运行所有测试
    runner.run_test("RTP Header Packing", GB28181PacketizerTests::test_rtp_header_packing);
    runner.run_test("PS Header Packing", GB28181PacketizerTests::test_ps_header_packing);
    runner.run_test("PS System Header Packing", GB28181PacketizerTests::test_ps_system_header_packing);
    runner.run_test("PSM Packing", GB28181PacketizerTests::test_psm_packing);
    runner.run_test("Rust Compatible PSM Packing", GB28181PacketizerTests::test_psm_packing_rust_compatible);
    runner.run_test("PES Packing", GB28181PacketizerTests::test_pes_packing);
    runner.run_test("Video PES Packing", GB28181PacketizerTests::test_video_pes_packing);
    runner.run_test("Audio PES Packing", GB28181PacketizerTests::test_audio_pes_packing);
    runner.run_test("Complete Packet Packing", GB28181PacketizerTests::test_complete_packet_packing);
    runner.run_test("Packetizer Reset", GB28181PacketizerTests::test_packetizer_reset);
    
    // 打印测试摘要
    runner.print_summary();
    
    return 0;
}
