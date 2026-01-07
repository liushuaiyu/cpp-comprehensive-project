#include "gb28181_packetizer.h"
#include <iostream>
#include <iomanip>

// 测试PS头与Rust实现的兼容性
int main() {
    // 创建封装器
    GB28181Packetizer packetizer;
    
    // 初始化PS头
    PSHeader ps_header = {
        .sync_byte = 0x00,
        .marker_bit = 0x00,
        .reserved = 0x01,
        .system_clock_reference_base = 0x123456789ABC,  // 33位SCR值
        .system_clock_reference_extension = 0x123,      // 9位SCR扩展
        .program_mux_rate = 255,                        // 比特率（与Rust代码一致）
        .marker_bit2 = 0x00,
        .marker_bit3 = 0x0000
    };
    
    // 封装PS头
    packetizer.pack_ps_header(ps_header);
    
    // 获取封装后的数据
    std::vector<uint8_t> packet = packetizer.get_packet();
    
    // 打印封装后的数据
    std::cout << "Packed PS Header Data:" << std::endl;
    for (size_t i = 0; i < packet.size(); ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(packet[i]) << " ";
        if ((i + 1) % 8 == 0) {
            std::cout << std::endl;
        }
    }
    std::cout << std::dec << std::endl;
    
    std::cout << "Packed Data Length: " << packet.size() << " bytes" << std::endl;
    
    return 0;
}