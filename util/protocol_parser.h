/*
 * ProtocolParser - 按位定义协议的封装和解封装库
 * 
 * 功能描述：
 *   基于BitsBuffer实现的协议解析库，用于处理按位定义的二进制协议。
 *   支持自定义协议结构的封装(Pack)和解封装(Unpack)操作。
 * 
 * 主要特性：
 *   1. 基于BitsBuffer的高效位操作
 *   2. 支持常见数据类型的位级封装/解封装
 *   3. 灵活的协议结构定义
 *   4. 错误处理机制
 *   5. 支持大端和小端位序
 * 
 * 使用示例：
 *   // 定义协议结构
 *   struct MyProtocol {
 *       uint8_t version:2;
 *       uint8_t type:3;
 *       uint16_t length:11;
 *   };
 *   
 *   // 封装数据
 *   ProtocolParser parser(BitOrder::BigEndian);
 *   MyProtocol data = {2, 5, 1024};
 *   parser.pack_bits(2, data.version);
 *   parser.pack_bits(3, data.type);
 *   parser.pack_bits(11, data.length);
 *   
 *   // 获取封装后的数据
 *   std::vector<uint8_t> buffer = parser.get_buffer();
 *   
 *   // 解封装数据
 *   ProtocolParser parser2(buffer, BitOrder::BigEndian);
 *   MyProtocol unpacked;
 *   unpacked.version = parser2.unpack_bits<uint8_t>(2);
 *   unpacked.type = parser2.unpack_bits<uint8_t>(3);
 *   unpacked.length = parser2.unpack_bits<uint16_t>(11);
 */

#ifndef PROTOCOL_PARSER_H
#define PROTOCOL_PARSER_H

#include "bitsbuffer.cpp"
#include <vector>
#include <stdexcept>

class ProtocolParser {
public:
    // 构造函数：创建新的解析器
    explicit ProtocolParser(BitOrder bit_order = BitOrder::BigEndian) 
        : buffer_(4096, bit_order), bit_order_(bit_order) {}
    
    // 构造函数：从现有数据创建解析器
    explicit ProtocolParser(const std::vector<uint8_t>& data, BitOrder bit_order = BitOrder::BigEndian) 
        : buffer_(data, bit_order), bit_order_(bit_order) {}
    
    // 构造函数：从指针和长度创建解析器
    explicit ProtocolParser(const uint8_t* data, size_t length, BitOrder bit_order = BitOrder::BigEndian) 
        : buffer_(data, length, bit_order), bit_order_(bit_order) {}
    
    // 封装指定位数的无符号整数
    template<typename T> 
    void pack_bits(size_t num_bits, T value) {
        if (num_bits == 0 || num_bits > 32) {
            throw std::invalid_argument("pack_bits: num_bits must be between 1 and 32");
        }
        
        // 转换为uint32_t并确保值在有效范围内
        uint32_t uint_value = static_cast<uint32_t>(value);
        buffer_.write_bits(num_bits, uint_value);
    }
    
    // 封装指定位数的有符号整数（使用补码表示）
    template<typename T> 
    void pack_signed_bits(size_t num_bits, T value) {
        if (num_bits == 0 || num_bits > 32) {
            throw std::invalid_argument("pack_signed_bits: num_bits must be between 1 and 32");
        }
        
        // 转换为补码表示
        uint32_t uint_value;
        if (value < 0) {
            // 负数：取反加1
            uint_value = static_cast<uint32_t>(~std::abs(value) + 1);
        } else {
            uint_value = static_cast<uint32_t>(value);
        }
        
        buffer_.write_bits(num_bits, uint_value);
    }
    
    // 封装布尔值（1位）
    void pack_bool(bool value) {
        buffer_.write_bits(1, value ? 1 : 0);
    }
    
    // 解封装指定位数的无符号整数
    template<typename T> 
    T unpack_bits(size_t num_bits) {
        if (num_bits == 0 || num_bits > 32) {
            throw std::invalid_argument("unpack_bits: num_bits must be between 1 and 32");
        }
        
        uint32_t value = buffer_.read_bits(num_bits);
        return static_cast<T>(value);
    }
    
    // 解封装指定位数的有符号整数（补码表示）
    template<typename T> 
    T unpack_signed_bits(size_t num_bits) {
        if (num_bits == 0 || num_bits > 32) {
            throw std::invalid_argument("unpack_signed_bits: num_bits must be between 1 and 32");
        }
        
        uint32_t uint_value = buffer_.read_bits(num_bits);
        
        // 检查符号位
        if (uint_value & (1U << (num_bits - 1))) {
            // 负数：转换为补码
            uint32_t mask = (1U << num_bits) - 1;
            return static_cast<T>(uint_value | ~mask);
        } else {
            // 正数
            return static_cast<T>(uint_value);
        }
    }
    
    // 解封装布尔值（1位）
    bool unpack_bool() {
        return buffer_.read_bits(1) != 0;
    }
    
    // 获取封装后的数据
    std::vector<uint8_t> get_buffer() const {
        return buffer_.to_vector();
    }
    
    // 获取当前已封装的位数
    size_t get_bit_count() const {
        return buffer_.get_bit_count();
    }
    
    // 获取当前已封装的字节数
    size_t get_byte_size() const {
        return buffer_.byte_size();
    }
    
    // 重置读取位置
    void reset_read_pos() {
        buffer_.reset_read_pos();
    }
    
    // 获取当前读取位置
    size_t get_read_pos() const {
        return buffer_.get_read_pos();
    }
    
    // 设置读取位置
    void set_read_pos(size_t pos) {
        buffer_.set_read_pos(pos);
    }
    
    // 获取剩余可读取的位数
    size_t get_remaining_bits() const {
        return buffer_.get_remaining_bits();
    }
    
    // 获取位序
    BitOrder get_bit_order() const {
        return bit_order_;
    }
    
    // 检查是否还有足够的位数可读取
    bool has_enough_bits(size_t num_bits) const {
        return buffer_.get_remaining_bits() >= num_bits;
    }
    
    // 跳过指定位数
    void skip_bits(size_t num_bits) {
        if (!has_enough_bits(num_bits)) {
            throw std::out_of_range("skip_bits: not enough bits available");
        }
        buffer_.read_bits(num_bits); // 读取但不使用
    }
    
    // 封装整个字节数组
    void pack_bytes(const uint8_t* data, size_t length) {
        for (size_t i = 0; i < length; ++i) {
            buffer_.write_bits(8, data[i]);
        }
    }
    
    // 封装字节向量
    void pack_bytes(const std::vector<uint8_t>& data) {
        pack_bytes(data.data(), data.size());
    }
    
    // 解封装整个字节数组
    std::vector<uint8_t> unpack_bytes(size_t length) {
        std::vector<uint8_t> result(length);
        for (size_t i = 0; i < length; ++i) {
            result[i] = buffer_.read_bits(8);
        }
        return result;
    }
    
private:
    BitsBuffer buffer_;      // 内部使用的位缓冲区
    BitOrder bit_order_;     // 位序
};

// 辅助函数：计算补码值
template<typename T> 
uint32_t to_two_complement(T value, size_t num_bits) {
    if (num_bits == 0 || num_bits > 32) {
        throw std::invalid_argument("to_two_complement: num_bits must be between 1 and 32");
    }
    
    if (value < 0) {
        // 负数：取反加1
        return static_cast<uint32_t>(~std::abs(value) + 1) & ((1U << num_bits) - 1);
    } else {
        return static_cast<uint32_t>(value) & ((1U << num_bits) - 1);
    }
}

// 辅助函数：从补码转换为有符号整数
template<typename T> 
T from_two_complement(uint32_t value, size_t num_bits) {
    if (num_bits == 0 || num_bits > 32) {
        throw std::invalid_argument("from_two_complement: num_bits must be between 1 and 32");
    }
    
    if (value & (1U << (num_bits - 1))) {
        // 负数：符号扩展
        uint32_t mask = (1U << num_bits) - 1;
        return static_cast<T>(value | ~mask);
    } else {
        // 正数
        return static_cast<T>(value);
    }
}

#endif // PROTOCOL_PARSER_H
