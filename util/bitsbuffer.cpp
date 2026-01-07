/*
 * BitsBuffer - 通用位写入缓冲区
 * 
 * 功能描述：
 *   提供高效的位级读写操作，支持大端(BigEndian)和小端(LittleEndian)两种位序。
 *   适用于需要精确控制数据位布局的场景，如网络协议解析、编码算法、压缩格式等。
 * 
 * 主要特性：
 *   1. 支持位序控制：BigEndian(高位在前)和LittleEndian(低位在前)
 *   2. 批量写入优化：整字节数据自动使用批量写入算法
 *   3. 自动范围检查：防止位操作越界
 *   4. 灵活的读取位置管理：支持设置、获取和重置读取位置
 *   5. 完整的异常处理：对错误操作抛出合适的异常
 *   6. 方便的缓冲区操作：提供字节大小、位计数等查询方法
 * 
 * 使用示例：
 *   // 创建大端位序的缓冲区
 *   BitsBuffer buffer(8, BitOrder::BigEndian);
 *   
 *   // 写入4位数据
 *   buffer.write_bits(4, 0b1010);  // 参数顺序：位数在前，值在后
 *   buffer.write_bits(4, 0b1100);
 *   
 *   // 读取数据
 *   buffer.reset_read_pos();
 *   uint32_t value1 = buffer.read_bits(4);  // 返回 0b1010
 *   uint32_t value2 = buffer.read_bits(4);  // 返回 0b1100
 *   
 *   // 获取缓冲区数据
 *   std::vector<uint8_t> data = buffer.to_vector();  // 包含 0b10101100
 *   
 * 注意事项：
 *   - write_bits 方法的参数顺序是 (num_bits, value)，位数在前，值在后
 *   - 单次写入的位数不能超过32位
 *   - 字节内部始终从高位(bit7)开始填充
 *   - BigEndian位序：先写/读最高有效位
 *   - LittleEndian位序：先写/读最低有效位
 */

#include <cstdint>
#include <vector>
#include <stdexcept>
#include <string>

// 位序枚举
enum class BitOrder {
    BigEndian,    // 大端位序：高位在前，从左到右填充
    LittleEndian  // 小端位序：低位在前，从左到右填充
};

// 通用位写入缓冲区
class BitsBuffer {
public:
    // 构造函数：可指定初始容量（以字节为单位）和位序
    explicit BitsBuffer(size_t initial_capacity = 0, BitOrder bit_order = BitOrder::BigEndian) 
        : bit_order_(bit_order) {
        // 初始容量范围检查：防止过大的初始容量导致内存问题
        const size_t max_initial_capacity = 1024 * 1024 * 1024; // 最大1GB
        if (initial_capacity > max_initial_capacity) {
            throw std::invalid_argument("BitsBuffer constructor: initial_capacity too large. Max: " + 
                                       std::to_string(max_initial_capacity) + ", Got: " + 
                                       std::to_string(initial_capacity));
        }
        
        if (initial_capacity == 0) initial_capacity = 2;
        buffer_.reserve(initial_capacity);
        buffer_.push_back(0); // 至少一个字节
        bit_pos_ = 0;         // 当前已写入的总位数
        read_pos_ = 0;        // 当前读取位置
    }
    
    // 构造函数：从现有数据创建缓冲区
    explicit BitsBuffer(const std::vector<uint8_t>& data, BitOrder bit_order = BitOrder::BigEndian) 
        : buffer_(data), bit_order_(bit_order), bit_pos_(data.size() * 8), read_pos_(0) {}
    
    // 构造函数：从指针和长度创建缓冲区
    explicit BitsBuffer(const uint8_t* data, size_t length, BitOrder bit_order = BitOrder::BigEndian) 
        : buffer_(data, data + length), bit_order_(bit_order), bit_pos_(length * 8), read_pos_(0) {}

    // 写入 num_bits 位（批量优化版本）
    void write_bits(size_t num_bits, uint32_t value) {
        if (num_bits == 0) return;
        if (num_bits > 32) {
            throw std::invalid_argument("write_bits: num_bits must be <= 32, got " + std::to_string(num_bits));
        }

        // 确保 value 不超过 num_bits 范围
        if (num_bits < 32) {
            value &= ((1U << num_bits) - 1);
        }

        // 计算当前位置在字节中的偏移
        size_t current_bit_in_byte = bit_pos_ % 8;
        size_t remaining_bits_in_byte = 8 - current_bit_in_byte;
        size_t bytes_needed = (bit_pos_ + num_bits + 7) / 8;

        // 确保缓冲区有足够空间
        if (bytes_needed > buffer_.size()) {
            buffer_.resize(bytes_needed, 0);
        }

        // 批量写入优化：如果位序是大端且当前位置在字节边界上，并且写入的位数是8的倍数
        // 可以直接按字节写入（仅适用于大端位序）
        if (bit_order_ == BitOrder::BigEndian && current_bit_in_byte == 0 && (num_bits % 8 == 0)) {
            // 直接批量写入整个字节
            size_t byte_index = bit_pos_ / 8;
            size_t byte_count = num_bits / 8;
            
            for (size_t i = 0; i < byte_count; ++i) {
                // 大端：高位字节在前
                uint8_t byte = static_cast<uint8_t>((value >> ((byte_count - 1 - i) * 8)) & 0xFF);
                buffer_[byte_index + i] = byte;
            }
            
            bit_pos_ += num_bits;
            return;
        }

        // 普通情况：逐位写入（优化后的位提取逻辑）
        for (size_t i = 0; i < num_bits; ++i) {
            size_t bit_index;
            if (bit_order_ == BitOrder::BigEndian) {
                // 大端：先写最高有效位（从左到右）
                bit_index = num_bits - 1 - i;
            } else {
                // 小端：先写最低有效位（从右到左）
                bit_index = i;
            }
            
            bool bit = (value >> bit_index) & 1;
            size_t byte_index = bit_pos_ / 8;
            size_t bit_offset_in_byte = 7 - (bit_pos_ % 8); // 字节内部始终从高位（bit7）开始填

            if (bit) {
                buffer_[byte_index] |= static_cast<uint8_t>(1 << bit_offset_in_byte);
            } else {
                buffer_[byte_index] &= static_cast<uint8_t>(~(1 << bit_offset_in_byte));
            }

            ++bit_pos_;
        }
    }

    // 获取当前写入的字节数（向上取整）
    size_t byte_size() const {
        return (bit_pos_ + 7) / 8;
    }

    // 获取原始数据指针（只读）
    const uint8_t* data() const {
        return buffer_.data();
    }

    // 返回副本（常用）
    std::vector<uint8_t> to_vector() const {
        size_t bytes = byte_size();
        if (bytes == 0) return {};
        return std::vector<uint8_t>(buffer_.begin(), buffer_.begin() + bytes);
    }

    // 读取 num_bits 位
    uint32_t read_bits(size_t num_bits) {
        if (num_bits == 0) return 0;
        if (num_bits > 32) {
            throw std::invalid_argument("read_bits: num_bits must be <= 32, got " + std::to_string(num_bits));
        }
        if (read_pos_ + num_bits > bit_pos_) {
            throw std::out_of_range("read_bits: not enough bits available. Available: " + 
                                   std::to_string(bit_pos_ - read_pos_) + ", Requested: " + 
                                   std::to_string(num_bits));
        }

        uint32_t result = 0;

        for (size_t i = 0; i < num_bits; ++i) {
            size_t byte_index = read_pos_ / 8;
            size_t bit_offset_in_byte = 7 - (read_pos_ % 8); // 字节内部始终从高位（bit7）开始读
            
            bool bit = (buffer_[byte_index] >> bit_offset_in_byte) & 1;
            
            if (bit_order_ == BitOrder::BigEndian) {
                // 大端：先读最高有效位（从左到右）
                result |= static_cast<uint32_t>(bit) << (num_bits - 1 - i);
            } else {
                // 小端：先读最低有效位（从左到右）
                result |= static_cast<uint32_t>(bit) << i;
            }
            
            ++read_pos_;
        }

        return result;
    }

    // 获取当前读取位置（以位为单位）
    size_t get_read_pos() const {
        return read_pos_;
    }

    // 设置读取位置（以位为单位）
    void set_read_pos(size_t pos) {
        if (pos > bit_pos_) {
            throw std::out_of_range("set_read_pos: position out of range. Max: " + 
                                   std::to_string(bit_pos_) + ", Got: " + 
                                   std::to_string(pos));
        }
        read_pos_ = pos;
    }

    // 重置读取位置到开始
    void reset_read_pos() {
        read_pos_ = 0;
    }

    // 获取当前已写入的总位数
    size_t get_bit_count() const {
        return bit_pos_;
    }

    // 获取剩余可读取的位数
    size_t get_remaining_bits() const {
        return bit_pos_ - read_pos_;
    }

private:
    std::vector<uint8_t> buffer_; // 字节缓冲区
    size_t bit_pos_;              // 当前写入的总位数（从0开始）
    size_t read_pos_;             // 当前读取位置（从0开始）
    BitOrder bit_order_;          // 位序（大端/小端）
};
