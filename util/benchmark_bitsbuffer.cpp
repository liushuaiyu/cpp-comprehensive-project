#include "bitsbuffer.cpp"
#include <iostream>
#include <chrono>
#include <random>

// Performance benchmark class
class BitsBufferBenchmark {
public:
    // Test small bit writes performance (1-7 bits)
    static void test_small_bits_writes(size_t iterations) {
        std::cout << "=== Testing small bit writes performance (1-7 bits) ===" << std::endl;
        
        // Generate random bit lengths (1-7 bits)
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> bit_len_dist(1, 7);
        std::uniform_int_distribution<uint32_t> value_dist(0, 0x7FFFFFFF);
        
        // Test BigEndian
        auto start = std::chrono::high_resolution_clock::now();
        BitsBuffer buffer_big(iterations, BitOrder::BigEndian);
        for (size_t i = 0; i < iterations; ++i) {
            int bit_len = bit_len_dist(gen);
            uint32_t value = value_dist(gen);
            buffer_big.write_bits(value, bit_len);
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration_big = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        // Test LittleEndian
        start = std::chrono::high_resolution_clock::now();
        BitsBuffer buffer_little(iterations, BitOrder::LittleEndian);
        for (size_t i = 0; i < iterations; ++i) {
            int bit_len = bit_len_dist(gen);
            uint32_t value = value_dist(gen);
            buffer_little.write_bits(value, bit_len);
        }
        end = std::chrono::high_resolution_clock::now();
        auto duration_little = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        std::cout << "Iterations: " << iterations << std::endl;
        std::cout << "BigEndian: " << duration_big << " microseconds (" << (iterations / (duration_big / 1000000.0)) << " ops/sec)" << std::endl;
        std::cout << "LittleEndian: " << duration_little << " microseconds (" << (iterations / (duration_little / 1000000.0)) << " ops/sec)" << std::endl;
        std::cout << std::endl;
    }
    
    // Test byte-aligned writes performance (8, 16, 32 bits)
    static void test_byte_aligned_writes(size_t iterations) {
        std::cout << "=== Testing byte-aligned writes performance ===" << std::endl;
        
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<uint32_t> value_dist(0, 0xFFFFFFFF);
        
        // Test 8-bit writes (BigEndian)
        auto start = std::chrono::high_resolution_clock::now();
        BitsBuffer buffer_8(iterations, BitOrder::BigEndian);
        for (size_t i = 0; i < iterations; ++i) {
            uint32_t value = value_dist(gen);
            buffer_8.write_bits(value, 8);
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration_8 = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        // Test 16-bit writes (BigEndian)
        start = std::chrono::high_resolution_clock::now();
        BitsBuffer buffer_16(iterations, BitOrder::BigEndian);
        for (size_t i = 0; i < iterations; ++i) {
            uint32_t value = value_dist(gen);
            buffer_16.write_bits(value, 16);
        }
        end = std::chrono::high_resolution_clock::now();
        auto duration_16 = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        // Test 32-bit writes (BigEndian)
        start = std::chrono::high_resolution_clock::now();
        BitsBuffer buffer_32(iterations, BitOrder::BigEndian);
        for (size_t i = 0; i < iterations; ++i) {
            uint32_t value = value_dist(gen);
            buffer_32.write_bits(value, 32);
        }
        end = std::chrono::high_resolution_clock::now();
        auto duration_32 = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        std::cout << "Iterations: " << iterations << std::endl;
        std::cout << "8-bit writes (BigEndian): " << duration_8 << " microseconds (" << (iterations / (duration_8 / 1000000.0)) << " ops/sec)" << std::endl;
        std::cout << "16-bit writes (BigEndian): " << duration_16 << " microseconds (" << (iterations / (duration_16 / 1000000.0)) << " ops/sec)" << std::endl;
        std::cout << "32-bit writes (BigEndian): " << duration_32 << " microseconds (" << (iterations / (duration_32 / 1000000.0)) << " ops/sec)" << std::endl;
        std::cout << std::endl;
    }
    
    // Test read-write combined performance
    static void test_read_write_combined(size_t iterations) {
        std::cout << "=== Testing read-write combined performance ===" << std::endl;
        
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> bit_len_dist(1, 32);
        std::uniform_int_distribution<uint32_t> value_dist(0, 0xFFFFFFFF);
        
        // Write random data
        BitsBuffer buffer(iterations, BitOrder::BigEndian);
        std::vector<int> bit_lengths;
        std::vector<uint32_t> values;
        
        for (size_t i = 0; i < iterations; ++i) {
            int bit_len = bit_len_dist(gen);
            uint32_t value = value_dist(gen);
            if (bit_len < 32) {
                value &= ((1U << bit_len) - 1);
            }
            buffer.write_bits(value, bit_len);
            bit_lengths.push_back(bit_len);
            values.push_back(value);
        }
        
        // Read data and verify
        buffer.reset_read_pos();
        size_t correct = 0;
        
        auto start = std::chrono::high_resolution_clock::now();
        for (size_t i = 0; i < iterations; ++i) {
            uint32_t read_value = buffer.read_bits(bit_lengths[i]);
            if (read_value == values[i]) {
                ++correct;
            }
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        std::cout << "Iterations: " << iterations << std::endl;
        std::cout << "Reading time: " << duration << " microseconds (" << (iterations / (duration / 1000000.0)) << " ops/sec)" << std::endl;
        std::cout << "Accuracy: " << (static_cast<double>(correct) / iterations) * 100 << "%" << std::endl;
        std::cout << std::endl;
    }
    
    // Test batch write optimization effect
    static void test_batch_optimization_effect(size_t iterations) {
        std::cout << "=== Testing batch write optimization effect ===" << std::endl;
        
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<uint32_t> value_dist(0, 0xFFFFFFFF);
        
        // Test optimized byte-aligned writes (BigEndian)
        auto start = std::chrono::high_resolution_clock::now();
        BitsBuffer buffer_opt(iterations, BitOrder::BigEndian);
        for (size_t i = 0; i < iterations; ++i) {
            uint32_t value = value_dist(gen);
            buffer_opt.write_bits(value, 8);
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration_opt = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        std::cout << "Iterations: " << iterations << std::endl;
        std::cout << "Byte-aligned writes (optimized): " << duration_opt << " microseconds (" << (iterations / (duration_opt / 1000000.0)) << " ops/sec)" << std::endl;
        std::cout << "Note: Optimized version uses direct byte operations for byte-aligned writes" << std::endl;
        std::cout << std::endl;
    }
};

int main(int argc, char* argv[]) {
    // Default iterations
    size_t iterations = 1000000;
    
    if (argc > 1) {
        iterations = std::stoul(argv[1]);
    }
    
    std::cout << "BitsBuffer Performance Benchmark" << std::endl;
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << "------------------------------------" << std::endl;
    
    // Run all tests
    BitsBufferBenchmark::test_small_bits_writes(iterations);
    BitsBufferBenchmark::test_byte_aligned_writes(iterations);
    BitsBufferBenchmark::test_batch_optimization_effect(iterations);
    BitsBufferBenchmark::test_read_write_combined(iterations / 10); // Use fewer iterations for read-write test
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}