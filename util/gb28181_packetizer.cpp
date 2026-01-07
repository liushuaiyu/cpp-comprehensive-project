#include "gb28181_packetizer.h"

// CRC32表（预计算）
static const uint32_t crc32_table[256] = {
    0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
    0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988, 0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
    0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7,
    0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
    0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B,
    0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3, 0x45DF5C79, 0xDCD60DCF, 0xABD13D55,
    0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
    0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
    0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
    0x7807C9A2, 0x0F00F934, 0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
    0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457,
    0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
    0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
    0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73, 0x33031DE9, 0xAA0A4C5F, 0xDD0D7CC5,
    0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F,
    0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
    0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683,
    0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
    0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
    0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
    0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B,
    0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60, 0xDF60EFC3, 0xA867DF59, 0x316E8EEF, 0x4669BE75,
    0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F,
    0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
    0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713,
    0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0x0BDBDF21,
    0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777,
    0x88085AE6, 0xFF0F6A70, 0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
    0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB,
    0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC9, 0x47B2CF7F, 0x30B5FFE5,
    0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
    0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D
};

// CRC32计算函数
template<typename T>
uint32_t calculate_crc32(const T& data) {
    uint32_t crc = 0xFFFFFFFF;
    for (uint8_t byte : data) {
        crc = (crc >> 8) ^ crc32_table[(crc ^ byte) & 0xFF];
    }
    return crc ^ 0xFFFFFFFF;
}

// 实例化模板
template uint32_t calculate_crc32<std::vector<uint8_t>>(const std::vector<uint8_t>&);

GB28181Packetizer::GB28181Packetizer(BitOrder bit_order) 
    : parser_(bit_order), bit_order_(bit_order) {}

void GB28181Packetizer::reset() {
    // 创建新的parser实例来清空缓冲区
    parser_ = ProtocolParser(bit_order_);
}

void GB28181Packetizer::pack_rtp_header(const RTPHeader& header) {
    // 封装RTP头
    parser_.pack_bits(2, header.version);
    parser_.pack_bool(header.padding);
    parser_.pack_bool(header.extension);
    parser_.pack_bits(4, header.csrc_count);
    parser_.pack_bool(header.marker);
    parser_.pack_bits(7, header.payload_type);
    parser_.pack_bits(16, header.sequence_number);
    parser_.pack_bits(32, header.timestamp);
    parser_.pack_bits(32, header.ssrc);
}

void GB28181Packetizer::pack_ps_header(const PSHeader& header) {
    // 封装PS头
    // 起始码：0x000001BA (32 bits)
    parser_.pack_bytes(std::vector<uint8_t>{0x00, 0x00, 0x01, 0xBA});
    
    // 标记位 marker bits '01b' (2 bits)
    parser_.pack_bits(2, 1);
    
    // 系统时钟参考（SCR）
    uint64_t scr_base = header.system_clock_reference_base;
    uint16_t scr_extension = header.system_clock_reference_extension;
    
    // SCR_BASE (33 bits) - 分为三段，每段之间有标记位
    // System clock [32..30] (3 bits)
    parser_.pack_bits(3, (scr_base >> 30) & 0x7);
    parser_.pack_bits(1, 1); // 标记位 marker bit
    
    // System clock [29..15] (15 bits)
    parser_.pack_bits(15, (scr_base >> 15) & 0x7FFF);
    parser_.pack_bits(1, 1); // 标记位 marker bit
    
    // System clock [14..0] (15 bits)
    parser_.pack_bits(15, scr_base & 0x7FFF);
    parser_.pack_bits(1, 1); // 标记位 marker bit
    
    // SCR extension (9 bits)
    parser_.pack_bits(9, scr_extension);
    parser_.pack_bits(1, 1); // 标记位 marker bit
    
    // 比特率 (22 bits) - n单位每秒50字节
    parser_.pack_bits(22, header.program_mux_rate);
    
    // 标记位 marker bits '11' (2 bits)
    parser_.pack_bits(2, 3);
    
    // 预留字段 (保留供将来使用) (5 bits)
    parser_.pack_bits(5, 0x1f);
    
    // 填充长度 (3 bits)
    parser_.pack_bits(3, 0);
}

void GB28181Packetizer::pack_ps_system_header(const PSSystemHeader& header) {
    // 封装PS系统头 - 与Rust实现保持一致
    // 起始码：0x000001BB
    parser_.pack_bytes(std::vector<uint8_t>{0x00, 0x00, 0x01, 0xBB});
    
    // 系统头长度（16位）
    parser_.pack_bits(16, header.system_header_length);
    
    // marker_bit (1位)
    parser_.pack_bits(1, header.marker_bit);
    
    // 码率边界（22位）
    parser_.pack_bits(22, header.rate_bound);
    
    // marker_bit2 (1位)
    parser_.pack_bits(1, header.marker_bit2);
    
    // 音频边界和标志位
    parser_.pack_bits(6, header.audio_bound);
    parser_.pack_bits(1, header.fixed_flag);
    parser_.pack_bits(1, header.csps_flag);
    
    // 锁定标志
    parser_.pack_bits(1, header.system_audio_lock_flag);
    parser_.pack_bits(1, header.system_video_lock_flag);
    
    // marker_bit3 (1位)
    parser_.pack_bits(1, header.marker_bit3);
    
    // 视频边界
    parser_.pack_bits(5, header.video_bound);
    
    // 分组速率限制标志和保留位
    parser_.pack_bits(1, header.packet_rate_restriction_flag);
    parser_.pack_bits(7, header.reserved_bits);
    
    // 音频流边界
    parser_.pack_bits(8, header.audio_stream_id);
    parser_.pack_bits(2, header.audio_marker_bit);
    parser_.pack_bits(1, header.audio_pstd_buffer_bound_scale);
    parser_.pack_bits(13, header.audio_pstd_buffer_size_bound);
    
    // 视频流边界
    parser_.pack_bits(8, header.video_stream_id);
    parser_.pack_bits(2, header.video_marker_bit);
    parser_.pack_bits(1, header.video_pstd_buffer_bound_scale);
    parser_.pack_bits(13, header.video_pstd_buffer_size_bound);
}

void GB28181Packetizer::pack_psm(const PSMap& psm) {
    // 封装PSM
    // 起始码：0x000001BC
    parser_.pack_bytes(std::vector<uint8_t>{0x00, 0x00, 0x01, 0xBC});
    
    // PSM长度（16位）
    parser_.pack_bits(16, psm.program_stream_map_length);
    
    // PSM版本和指示器
    parser_.pack_bits(1, psm.current_next_indicator);
    parser_.pack_bits(2, psm.reserved_bits1);
    parser_.pack_bits(5, psm.program_stream_map_version);
    
    // 保留位和标记位
    parser_.pack_bits(7, psm.reserved_bits2);
    parser_.pack_bits(1, psm.marker_bit);
    
    // 节目流信息长度
    parser_.pack_bits(16, psm.program_stream_info_length);
    
    // 基本流映射长度
    parser_.pack_bits(16, psm.elementary_stream_map_length);
    
    // 基本流映射条目
    for (size_t i = 0; i < 2; ++i) {
        const auto& stream = psm.elementary_streams[i];
        parser_.pack_bits(8, stream.stream_type);
        parser_.pack_bits(8, stream.elementary_stream_id);
        parser_.pack_bits(16, stream.elementary_stream_info_length);
    }
    
    // CRC32校验
    parser_.pack_bits(32, psm.crc32);
}

void GB28181Packetizer::pack_pts_dts(uint64_t timestamp, bool is_pts) {
    // 封装PTS/DTS
    // 格式：4位前缀 + 32位时间戳（分为5段，每段之间有一个标记位）
    
    if (is_pts) {
        // PTS前缀 '0011'
        parser_.pack_bits(4, 3); // '0011'
    } else {
        // DTS前缀 '0001'
        parser_.pack_bits(4, 1); // '0001'
    }
    
    // 时间戳分为3段，每段之间有标记位
    // ts[32..30] (3 bits) + marker
    parser_.pack_bits(3, (timestamp >> 30) & 0x7);
    parser_.pack_bits(1, 1); // marker
    
    // ts[29..15] (15 bits) + marker
    parser_.pack_bits(15, (timestamp >> 15) & 0x7FFF);
    parser_.pack_bits(1, 1); // marker
    
    // ts[14..0] (15 bits) + marker
    parser_.pack_bits(15, timestamp & 0x7FFF);
    parser_.pack_bits(1, 1); // marker
}

void GB28181Packetizer::pack_pes(const PESPacket& pes) {
    // 封装PES - 与Rust实现保持一致
    // 起始码：0x000001 + packet_start_code
    parser_.pack_bytes(std::vector<uint8_t>{0x00, 0x00, 0x01, pes.packet_start_code});
    
    // PES包长度
    parser_.pack_bits(16, pes.pes_packet_length);
    
    // PES头标志 - 按照Rust的位顺序
    // '10' (2 bits) + scrambling_control (2 bits) + priority (1 bit) + data_alignment_indicator (1 bit) + copyright (1 bit) + original_or_copy (1 bit)
    parser_.pack_bits(2, 2); // '10'
    parser_.pack_bits(2, pes.pes_scrambling_control);
    parser_.pack_bits(1, pes.pes_priority);
    parser_.pack_bits(1, pes.data_alignment_indicator);
    parser_.pack_bits(1, pes.copyright);
    parser_.pack_bits(1, pes.original_or_copy);
    
    // flags2: PTS_flag + DTS_flag + 其他标志
    parser_.pack_bits(1, (pes.pts_dts_flags >> 1) & 1); // PTS_flag
    parser_.pack_bits(1, pes.pts_dts_flags & 1);        // DTS_flag
    parser_.pack_bits(1, pes.escr_flag);
    parser_.pack_bits(1, pes.es_rate_flag);
    parser_.pack_bits(1, pes.dsm_trick_mode_flag);
    parser_.pack_bits(1, pes.additional_copy_info_flag);
    parser_.pack_bits(1, pes.pes_crc_flag);
    parser_.pack_bits(1, pes.pes_extension_flag);
    
    // PES头数据长度
    parser_.pack_bits(8, pes.pes_header_data_length);
    
    // 封装PTS/DTS
    if (pes.pts_dts_flags == 0x03) { // 同时有PTS和DTS
        pack_pts_dts(pes.pts, true);  // PTS
        pack_pts_dts(pes.dts, false); // DTS
    } else if (pes.pts_dts_flags == 0x02) { // 只有PTS
        pack_pts_dts(pes.pts, true);  // PTS
    }
}

void GB28181Packetizer::pack_video_pes(uint8_t stream_id, const std::vector<uint8_t>& video_data, uint64_t pts, uint64_t dts) {
    // 创建视频PES包
    PESPacket pes = {
        .start_code_prefix = 0x00,
        .packet_start_code = 0xE0, // 视频流默认起始码
        .pes_packet_length = static_cast<uint16_t>(video_data.size() + 10), // 估算长度
        .stream_id = stream_id,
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
        .pes_header_data_length = 10, // 包含PTS/DTS
        .pts = pts,
        .dts = dts
    };
    
    // 封装PES头
    pack_pes(pes);
    
    // 封装视频数据
    parser_.pack_bytes(video_data);
}

void GB28181Packetizer::pack_audio_pes(uint8_t stream_id, const std::vector<uint8_t>& audio_data, uint64_t pts, uint64_t dts) {
    // 创建音频PES包
    PESPacket pes = {
        .start_code_prefix = 0x00,
        .packet_start_code = 0xC0, // 音频流默认起始码
        .pes_packet_length = static_cast<uint16_t>(audio_data.size() + 10), // 估算长度
        .stream_id = stream_id,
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
        .pes_header_data_length = 10, // 包含PTS/DTS
        .pts = pts,
        .dts = dts
    };
    
    // 封装PES头
    pack_pes(pes);
    
    // 封装音频数据
    parser_.pack_bytes(audio_data);
}

std::vector<uint8_t> GB28181Packetizer::get_packet() const {
    return parser_.get_buffer();
}

size_t GB28181Packetizer::get_bit_count() const {
    return parser_.get_bit_count();
}

size_t GB28181Packetizer::get_byte_size() const {
    return parser_.get_byte_size();
}
