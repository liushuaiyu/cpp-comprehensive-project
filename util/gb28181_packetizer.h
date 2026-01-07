/*
 * GB28181Packetizer - GB28181 RTP推流协议头封装库
 * 
 * 功能描述：
 *   基于ProtocolParser实现的GB28181 RTP推流协议头封装库，用于处理RTP、PS、PS系统头、PSM和PES等协议头的封装。
 *   适用于需要实现GB28181标准的音视频推流应用。
 * 
 * 主要特性：
 *   1. 支持RTP协议头封装
 *   2. 支持PS（Program Stream）协议头封装
 *   3. 支持PS系统头（System Header）封装
 *   4. 支持PSM（Program Stream Map）封装
 *   5. 支持PES（Packetized Elementary Stream）封装
 *   6. 基于ProtocolParser的高效位操作
 *   7. 支持大端位序（默认）
 * 
 * 使用示例：
 *   // 创建封装器
 *   GB28181Packetizer packetizer;
 *   
 *   // 封装RTP头
 *   RTPHeader rtp_header = {
 *       .version = 2,
 *       .padding = false,
 *       .extension = false,
 *       .csrc_count = 0,
 *       .marker = true,
 *       .payload_type = 96,
 *       .sequence_number = 12345,
 *       .timestamp = 1000000,
 *       .ssrc = 0x12345678
 *   };
 *   packetizer.pack_rtp_header(rtp_header);
 *   
 *   // 封装PS头
 *   PSHeader ps_header = {
 *       .system_clock_reference_base = 0x123456789ABC,  // 33位系统时钟基准
 *       .system_clock_reference_extension = 0x123,      // 9位系统时钟扩展
 *       .program_mux_rate = 0x123456                    // 22位节目复用率
 *   };
 *   packetizer.pack_ps_header(ps_header);
 *   
 *   // 获取封装后的数据
 *   std::vector<uint8_t> packet = packetizer.get_packet();
 */

#ifndef GB28181_PACKETIZER_H
#define GB28181_PACKETIZER_H

#include "protocol_parser.h"

// CRC32计算函数（用于PSM校验）
uint32_t calculate_crc32(const uint8_t* data, size_t length);
#include <vector>
#include <cstdint>
#include <cstddef>

// RTP协议头结构
typedef struct {
    uint8_t version:2;
    uint8_t padding:1;
    uint8_t extension:1;
    uint8_t csrc_count:4;
    uint8_t marker:1;
    uint8_t payload_type:7;
    uint16_t sequence_number;
    uint32_t timestamp;
    uint32_t ssrc;
} RTPHeader;

// PS（Program Stream）协议头结构
typedef struct {
    // 以下字段需要用户设置
    uint64_t system_clock_reference_base;       // 系统时钟基准（33位）
    uint16_t system_clock_reference_extension;  // 系统时钟扩展（9位）
    uint32_t program_mux_rate;                  // 节目复用率（22位）- n单位每秒50字节
    
    // 以下字段为固定值，由pack_ps_header方法自动设置
    // uint8_t sync_byte;           // 同步字节，固定为0x00
    // uint8_t marker_bit;          // 标记位，固定为0x01 ('01b')
    // uint8_t reserved;            // 保留位，固定为0x01
    // uint8_t marker_bit2;         // 标记位2，固定为0x03 ('11b')
    // uint16_t marker_bit3;        // 标记位3，固定为0x0000
} PSHeader;

// PS系统头结构
typedef struct {
    uint16_t system_header_length; // 系统头长度（16位）
    uint8_t marker_bit:1;          // 标记位
    uint32_t rate_bound:22;        // 码率边界（22位）
    uint8_t marker_bit2:1;         // 标记位2
    uint8_t audio_bound:6;         // 音频流边界
    uint8_t fixed_flag:1;          // 固定标志
    uint8_t csps_flag:1;           // CSPS标志
    uint8_t system_audio_lock_flag:1; // 系统音频锁定标志
    uint8_t system_video_lock_flag:1; // 系统视频锁定标志
    uint8_t marker_bit3:1;         // 标记位3
    uint8_t video_bound:5;         // 视频流边界
    uint8_t packet_rate_restriction_flag:1; // 分组速率限制标志
    uint8_t reserved_bits:7;       // 保留位
    // 音频流边界
    uint8_t audio_stream_id;       // 音频流ID (0xC0)
    uint8_t audio_marker_bit:2;    // 音频标记位
    uint8_t audio_pstd_buffer_bound_scale:1; // 音频PSTD缓冲区边界标度
    uint16_t audio_pstd_buffer_size_bound; // 音频PSTD缓冲区大小边界
    // 视频流边界
    uint8_t video_stream_id;       // 视频流ID (0xE0)
    uint8_t video_marker_bit:2;    // 视频标记位
    uint8_t video_pstd_buffer_bound_scale:1; // 视频PSTD缓冲区边界标度
    uint16_t video_pstd_buffer_size_bound; // 视频PSTD缓冲区大小边界
} PSSystemHeader;

// PSM（Program Stream Map）结构
typedef struct {
    uint16_t program_stream_map_length; // PSM长度（16位）
    uint8_t current_next_indicator:1; // 当前/下一指示器
    uint8_t reserved_bits1:2;    // 保留位1
    uint8_t program_stream_map_version:5; // PSM版本
    // 保留位2（7位）和标记位（1位）
    uint8_t reserved_bits2:7;    // 保留位2
    uint8_t marker_bit:1;        // 标记位
    uint16_t program_stream_info_length; // 节目流信息长度
    uint16_t elementary_stream_map_length; // 基本流映射长度
    // 基本流映射条目（动态数量）
    struct {
        uint8_t stream_type;     // 流类型
        uint8_t elementary_stream_id; // 基本流ID
        uint16_t elementary_stream_info_length; // 基本流信息长度
    } elementary_streams[2];     // 支持最多2个基本流（视频+音频）
    uint32_t crc32;              // CRC32校验
} PSMap;

// PES（Packetized Elementary Stream）结构
typedef struct {
    uint8_t start_code_prefix;   // 起始码前缀，固定为0x00
    uint8_t packet_start_code;   // 包起始码
    uint16_t pes_packet_length;  // PES包长度
    uint8_t stream_id;           // 流ID
    uint8_t flags1:2;            // 标志1
    uint8_t pes_scrambling_control:2; // PES加扰控制
    uint8_t pes_priority:1;      // PES优先级
    uint8_t data_alignment_indicator:1; // 数据对齐指示器
    uint8_t copyright:1;         // 版权
    uint8_t original_or_copy:1;  // 原创/拷贝
    uint8_t flags2:2;            // 标志2
    uint8_t pts_dts_flags:2;     // PTS/DTS标志
    uint8_t escr_flag:1;         // ESCR标志
    uint8_t es_rate_flag:1;      // ES速率标志
    uint8_t dsm_trick_mode_flag:1; // DSM技巧模式标志
    uint8_t additional_copy_info_flag:1; // 附加拷贝信息标志
    uint8_t pes_crc_flag:1;      // PES CRC标志
    uint8_t pes_extension_flag:1; // PES扩展标志
    uint8_t pes_header_data_length; // PES头数据长度
    uint64_t pts;                // 显示时间戳（33位）
    uint64_t dts;                // 解码时间戳（33位，可选）
} PESPacket;

class GB28181Packetizer {
public:
    // 构造函数
    explicit GB28181Packetizer(BitOrder bit_order = BitOrder::BigEndian);
    
    // 重置封装器，清空缓冲区
    void reset();
    
    // 封装RTP协议头
    void pack_rtp_header(const RTPHeader& header);
    
    // 封装PS协议头
    void pack_ps_header(const PSHeader& header);
    
    // 封装PS系统头
    void pack_ps_system_header(const PSSystemHeader& header);
    
    // 封装PSM（Program Stream Map）
    void pack_psm(const PSMap& psm);
    
    // 封装PES（Packetized Elementary Stream）
    void pack_pes(const PESPacket& pes);
    
    // 封装视频PES
    void pack_video_pes(uint8_t stream_id, const std::vector<uint8_t>& video_data, uint64_t pts, uint64_t dts);
    
    // 封装音频PES
    void pack_audio_pes(uint8_t stream_id, const std::vector<uint8_t>& audio_data, uint64_t pts, uint64_t dts);
    
    // 获取封装后的数据
    std::vector<uint8_t> get_packet() const;
    
    // 获取当前已封装的位数
    size_t get_bit_count() const;
    
    // 获取当前已封装的字节数
    size_t get_byte_size() const;
    
private:
    ProtocolParser parser_;       // 内部使用的协议解析器
    BitOrder bit_order_;          // 位序
    
    // 辅助方法：封装PTS/DTS
    void pack_pts_dts(uint64_t timestamp, bool is_pts);
};

#endif // GB28181_PACKETIZER_H