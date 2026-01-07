#include <iostream>
#include <iomanip>      // 用于格式化输出
#include <limits>       // 用于获取数据类型范围
#include <cmath>        // 用于数学函数
#include <string>       // 用于字符串处理
#include <typeinfo>     // 用于类型信息
#include <bitset>       // 用于位操作演示

class DataTypesOperatorsDemo {
private:
    // 演示用的变量
    int a, b;
    float f1, f2;
    bool flag1, flag2;

public:
    DataTypesOperatorsDemo() {
        // 初始化演示变量
        a = 10;
        b = 3;
        f1 = 15.7f;
        f2 = 2.5f;
        flag1 = true;
        flag2 = false;
    }

    // ==================== 基本数据类型演示 ====================
    
    void demonstrateIntegerTypes() {
        std::cout << "\n========== 整数类型演示 ==========" << std::endl;
        
        // ========== 有符号整数类型 ==========
        // char: 通常占用1字节，范围-128到127（或0到255）
        char char_min = std::numeric_limits<char>::min();
        char char_max = std::numeric_limits<char>::max();
        char char_value = 'A';
        std::cout << "char 类型:" << std::endl;
        std::cout << "  最小值: " << (int)char_min << std::endl;
        std::cout << "  最大值: " << (int)char_max << std::endl;
        std::cout << "  示例值: " << char_value << " (ASCII: " << (int)char_value << ")" << std::endl;
        std::cout << "  占用空间: " << sizeof(char) << " 字节" << std::endl;
        
        // short: 短整型，通常占用2字节
        short short_min = std::numeric_limits<short>::min();
        short short_max = std::numeric_limits<short>::max();
        short short_value = 32767;
        std::cout << "\nshort 类型:" << std::endl;
        std::cout << "  最小值: " << short_min << std::endl;
        std::cout << "  最大值: " << short_max << std::endl;
        std::cout << "  示例值: " << short_value << std::endl;
        std::cout << "  占用空间: " << sizeof(short) << " 字节" << std::endl;
        
        // int: 整型，最常用的整数类型
        int int_min = std::numeric_limits<int>::min();
        int int_max = std::numeric_limits<int>::max();
        int int_value = 1000000;
        std::cout << "\nint 类型:" << std::endl;
        std::cout << "  最小值: " << int_min << std::endl;
        std::cout << "  最大值: " << int_max << std::endl;
        std::cout << "  示例值: " << int_value << std::endl;
        std::cout << "  占用空间: " << sizeof(int) << " 字节" << std::endl;
        
        // long: 长整型，至少4字节
        long long_min = std::numeric_limits<long>::min();
        long long_max = std::numeric_limits<long>::max();
        long long_value = 2000000L;
        std::cout << "\nlong 类型:" << std::endl;
        std::cout << "  最小值: " << long_min << std::endl;
        std::cout << "  最大值: " << long_max << std::endl;
        std::cout << "  示例值: " << long_value << std::endl;
        std::cout << "  占用空间: " << sizeof(long) << " 字节" << std::endl;
        
        // long long: 长长整型，至少8字节（C++11）
        long long long_long_min = std::numeric_limits<long long>::min();
        long long long_long_max = std::numeric_limits<long long>::max();
        long long long_long_value = 9000000000000000000LL;
        std::cout << "\nlong long 类型:" << std::endl;
        std::cout << "  最小值: " << long_long_min << std::endl;
        std::cout << "  最大值: " << long_long_max << std::endl;
        std::cout << "  示例值: " << long_long_value << std::endl;
        std::cout << "  占用空间: " << sizeof(long long) << " 字节" << std::endl;
        
        // ========== 无符号整数类型 ==========
        // unsigned char: 无符号字符型，0到255
        unsigned char uchar_max = std::numeric_limits<unsigned char>::max();
        unsigned char uchar_value = 255;
        std::cout << "\nunsigned char 类型:" << std::endl;
        std::cout << "  最大值: " << (int)uchar_max << std::endl;
        std::cout << "  示例值: " << (int)uchar_value << std::endl;
        
        // unsigned int: 无符号整型
        unsigned int uint_max = std::numeric_limits<unsigned int>::max();
        unsigned int uint_value = 4000000000U;
        std::cout << "\nunsigned int 类型:" << std::endl;
        std::cout << "  最大值: " << uint_max << std::endl;
        std::cout << "  示例值: " << uint_value << std::endl;
        
        // 整数溢出演示
        std::cout << "\n整数溢出演示:" << std::endl;
        int max_int = 2147483647;  // int最大值
        std::cout << "max_int: " << max_int << std::endl;
        std::cout << "max_int + 1: " << (max_int + 1) << " (溢出!)" << std::endl;
        
        unsigned int max_uint = 4294967295U;  // unsigned int最大值
        std::cout << "max_uint: " << max_uint << std::endl;
        std::cout << "max_uint + 1: " << (max_uint + 1U) << " (溢出!)" << std::endl;
    }

    void demonstrateFloatingPointTypes() {
        std::cout << "\n========== 浮点类型演示 ==========" << std::endl;
        
        // ========== 单精度浮点数 ==========
        // float: 单精度浮点数，约7位有效数字
        float float_min = std::numeric_limits<float>::min();
        float float_max = std::numeric_limits<float>::max();
        float float_value = 3.14159f;
        float precision_demo = 1.23456789f;
        
        std::cout << "float 类型:" << std::endl;
        std::cout << "  最小正数: " << float_min << std::endl;
        std::cout << "  最大值: " << float_max << std::endl;
        std::cout << "  示例值: " << float_value << std::endl;
        std::cout << "  精度演示: " << precision_demo << std::endl;
        std::cout << "  占用空间: " << sizeof(float) << " 字节" << std::endl;
        std::cout << "  有效数字位数: " << std::numeric_limits<float>::digits10 << " 位" << std::endl;
        
        // ========== 双精度浮点数 ==========
        // double: 双精度浮点数，约15位有效数字
        double double_min = std::numeric_limits<double>::min();
        double double_max = std::numeric_limits<double>::max();
        double double_value = 3.141592653589793;
        double precision_demo_double = 1.23456789012345678;
        
        std::cout << "\ndouble 类型:" << std::endl;
        std::cout << "  最小正数: " << double_min << std::endl;
        std::cout << "  最大值: " << double_max << std::endl;
        std::cout << "  示例值: " << double_value << std::endl;
        std::cout << "  精度演示: " << precision_demo_double << std::endl;
        std::cout << "  占用空间: " << sizeof(double) << " 字节" << std::endl;
        std::cout << "  有效数字位数: " << std::numeric_limits<double>::digits10 << " 位" << std::endl;
        
        // ========== 扩展精度浮点数 ==========
        // long double: 扩展精度浮点数，精度取决于实现
        long double long_double_min = std::numeric_limits<long double>::min();
        long double long_double_max = std::numeric_limits<long double>::max();
        long double long_double_value = 3.1415926535897932384626433832795L;
        
        std::cout << "\nlong double 类型:" << std::endl;
        std::cout << "  最小正数: " << long_double_min << std::endl;
        std::cout << "  最大值: " << long_double_max << std::endl;
        std::cout << "  示例值: " << long_double_value << std::endl;
        std::cout << "  占用空间: " << sizeof(long double) << " 字节" << std::endl;
        
        // ========== 特殊浮点值 ==========
        std::cout << "\n特殊浮点值:" << std::endl;
        float inf_positive = std::numeric_limits<float>::infinity();
        float inf_negative = -std::numeric_limits<float>::infinity();
        float nan_value = std::numeric_limits<float>::quiet_NaN();
        
        std::cout << "  正无穷: " << inf_positive << std::endl;
        std::cout << "  负无穷: " << inf_negative << std::endl;
        std::cout << "  NaN: " << nan_value << std::endl;
        std::cout << "  0.0 / 0.0 = " << (0.0f / 0.0f) << " (NaN)" << std::endl;
        std::cout << "  1.0 / 0.0 = " << (1.0f / 0.0f) << " (正无穷)" << std::endl;
        
        // ========== 精度问题演示 ==========
        std::cout << "\n精度问题演示:" << std::endl;
        float result1 = 0.1f + 0.2f;
        std::cout << "  0.1 + 0.2 = " << result1 << std::endl;
        std::cout << "  是否等于0.3? " << (result1 == 0.3f ? "是" : "否") << std::endl;
        std::cout << "  差值: " << std::abs(result1 - 0.3f) << std::endl;
    }

    void demonstrateBooleanAndCharacterTypes() {
        std::cout << "\n========== 布尔类型和字符类型演示 ==========" << std::endl;
        
        // ========== 布尔类型 ==========
        // bool: 布尔类型，只有true(1)和false(0)两个值
        bool bool_true = true;
        bool bool_false = false;
        bool bool_converted = 1;  // 非零值转换为true
        bool bool_zero = 0;       // 零值转换为false
        
        std::cout << "bool 类型:" << std::endl;
        std::cout << "  true: " << bool_true << std::endl;
        std::cout << "  false: " << bool_false << std::endl;
        std::cout << "  1转换为bool: " << bool_converted << std::endl;
        std::cout << "  0转换为bool: " << bool_zero << std::endl;
        std::cout << "  占用空间: " << sizeof(bool) << " 字节" << std::endl;
        
        // ========== 字符类型 ==========
        // char: 字符类型，可以表示ASCII字符
        char char_ascii = 'A';
        char char_digit = '5';
        char char_special = '!';
        
        std::cout << "\nchar 字符类型:" << std::endl;
        std::cout << "  字母字符: " << char_ascii << " (ASCII: " << (int)char_ascii << ")" << std::endl;
        std::cout << "  数字字符: " << char_digit << " (ASCII: " << (int)char_digit << ")" << std::endl;
        std::cout << "  特殊字符: " << char_special << " (ASCII: " << (int)char_special << ")" << std::endl;
        
        // 字符转义序列
        std::cout << "  转义字符演示:" << std::endl;
        std::cout << "    \\n: 换行" << std::endl;
        std::cout << "    \\t: 制表符" << std::endl;
        std::cout << "    \\\": 双引号" << std::endl;
        std::cout << "    \\\\: 反斜杠" << std::endl;
        
        // ========== 宽字符类型 ==========
        // wchar_t: 宽字符类型，用于Unicode等
        wchar_t wchar_demo = L'中';
        std::cout << "\nwchar_t 宽字符类型:" << std::endl;
        std::cout << "  中文字符: " << wchar_demo << std::endl;
        std::cout << "  占用空间: " << sizeof(wchar_t) << " 字节" << std::endl;
        
        // ========== 字符数组（字符串） ==========
        char str1[] = "Hello";
        char str2[] = {'W', 'o', 'r', 'l', 'd', '\0'};  // 以'\0'结尾
        const char* str3 = "C++";
        
        std::cout << "\n字符串演示:" << std::endl;
        std::cout << "  str1: " << str1 << std::endl;
        std::cout << "  str2: " << str2 << std::endl;
        std::cout << "  str3: " << str3 << std::endl;
    }

    // ==================== 基本运算符演示 ====================
    
    void demonstrateArithmeticOperators() {
        std::cout << "\n========== 算术运算符演示 ==========" << std::endl;
        
        int x = 20, y = 6;
        float fx = 20.5f, fy = 3.2f;
        
        // ========== 基本算术运算符 ==========
        // + : 加法运算符
        std::cout << "基本算术运算符 (x=" << x << ", y=" << y << "):" << std::endl;
        std::cout << "  x + y = " << (x + y) << " (加法)" << std::endl;
        std::cout << "  x - y = " << (x - y) << " (减法)" << std::endl;
        std::cout << "  x * y = " << (x * y) << " (乘法)" << std::endl;
        std::cout << "  x / y = " << (x / y) << " (整数除法)" << std::endl;
        std::cout << "  x % y = " << (x % y) << " (取模/求余)" << std::endl;
        
        // ========== 浮点除法 ==========
        std::cout << "\n浮点除法 (fx=" << fx << ", fy=" << fy << "):" << std::endl;
        std::cout << "  fx / fy = " << (fx / fy) << std::endl;
        std::cout << "  整数除法 vs 浮点除法:" << std::endl;
        std::cout << "    7 / 2 = " << (7 / 2) << " (整数除法)" << std::endl;
        std::cout << "    7.0 / 2 = " << (7.0 / 2) << " (浮点除法)" << std::endl;
        
        // ========== 自增和自减运算符 ==========
        // ++ : 自增运算符 (前置++和后置++)
        // -- : 自减运算符 (前置--和后置--)
        std::cout << "\n自增和自减运算符:" << std::endl;
        int num = 5;
        std::cout << "  初始值: " << num << std::endl;
        std::cout << "  ++num (前置自增): " << ++num << " (先增后用)" << std::endl;
        std::cout << "  num++ (后置自增): " << num++ << " (先用后增)" << std::endl;
        std::cout << "  当前值: " << num << std::endl;
        std::cout << "  --num (前置自减): " << --num << " (先减后用)" << std::endl;
        std::cout << "  num-- (后置自减): " << num-- << " (先用后减)" << std::endl;
        std::cout << "  最终值: " << num << std::endl;
        
        // ========== 复合赋值运算符 ==========
        // +=, -=, *=, /=, %= : 复合赋值运算符
        std::cout << "\n复合赋值运算符:" << std::endl;
        int assign_num = 10;
        std::cout << "  初始值: " << assign_num << std::endl;
        assign_num += 5;  // 等价于: assign_num = assign_num + 5
        std::cout << "  += 5: " << assign_num << std::endl;
        assign_num -= 3;  // 等价于: assign_num = assign_num - 3
        std::cout << "  -= 3: " << assign_num << std::endl;
        assign_num *= 2;  // 等价于: assign_num = assign_num * 2
        std::cout << "  *= 2: " << assign_num << std::endl;
        assign_num /= 4;  // 等价于: assign_num = assign_num / 4
        std::cout << "  /= 4: " << assign_num << std::endl;
        assign_num %= 3;  // 等价于: assign_num = assign_num % 3
        std::cout << "  %= 3: " << assign_num << std::endl;
    }

    void demonstrateRelationalOperators() {
        std::cout << "\n========== 关系运算符演示 ==========" << std::endl;
        
        int p = 10, q = 20;
        std::cout << "比较 p=" << p << " 和 q=" << q << ":" << std::endl;
        
        // ========== 相等运算符 ==========
        // == : 等于运算符
        // != : 不等于运算符
        std::cout << "  p == q: " << (p == q) << " (" << (p == q ? "true" : "false") << ")" << std::endl;
        std::cout << "  p != q: " << (p != q) << " (" << (p != q ? "true" : "false") << ")" << std::endl;
        
        // ========== 比较运算符 ==========
        // < : 小于
        // > : 大于
        // <= : 小于等于
        // >= : 大于等于
        std::cout << "  p < q: " << (p < q) << " (" << (p < q ? "true" : "false") << ")" << std::endl;
        std::cout << "  p > q: " << (p > q) << " (" << (p > q ? "true" : "false") << ")" << std::endl;
        std::cout << "  p <= q: " << (p <= q) << " (" << (p <= q ? "true" : "false") << ")" << std::endl;
        std::cout << "  p >= q: " << (p >= q) << " (" << (p >= q ? "true" : "false") << ")" << std::endl;
        
        // ========== 字符比较 ==========
        std::cout << "\n字符比较 (a=" << (int)'a' << ", b=" << (int)'b' << "):" << std::endl;
        std::cout << "  'a' < 'b': " << ('a' < 'b') << " (" << ('a' < 'b' ? "true" : "false") << ")" << std::endl;
        std::cout << "  'a' == 'A': " << ('a' == 'A') << " (" << ('a' == 'A' ? "true" : "false") << ")" << std::endl;
        
        // ========== 浮点比较（注意精度问题） ==========
        float f1 = 0.1f + 0.2f;
        float f2 = 0.3f;
        std::cout << "\n浮点比较 (0.1+0.2 vs 0.3):" << std::endl;
        std::cout << "  f1: " << f1 << std::endl;
        std::cout << "  f2: " << f2 << std::endl;
        std::cout << "  f1 == f2: " << (f1 == f2) << " (" << (f1 == f2 ? "true" : "false") << ")" << std::endl;
        std::cout << "  差值: " << std::abs(f1 - f2) << std::endl;
        std::cout << "  建议使用近似比较: fabs(f1-f2) < 1e-6" << std::endl;
    }

    void demonstrateLogicalOperators() {
        std::cout << "\n========== 逻辑运算符演示 ==========" << std::endl;
        
        bool flag1 = true;
        bool flag2 = false;
        bool flag3 = true;
        
        std::cout << "布尔值: flag1=" << flag1 << ", flag2=" << flag2 << ", flag3=" << flag3 << std::endl;
        
        // ========== 逻辑与运算符 ==========
        // && : 逻辑与（AND），两个操作数都为true时结果为true
        std::cout << "\n逻辑与 (&&):" << std::endl;
        std::cout << "  flag1 && flag2: " << (flag1 && flag2) << std::endl;  // true && false = false
        std::cout << "  flag1 && flag3: " << (flag1 && flag3) << std::endl;  // true && true = true
        std::cout << "  flag2 && flag3: " << (flag2 && flag3) << std::endl;  // false && true = false
        
        // ========== 逻辑或运算符 ==========
        // || : 逻辑或（OR），两个操作数中有一个为true时结果为true
        std::cout << "\n逻辑或 (||):" << std::endl;
        std::cout << "  flag1 || flag2: " << (flag1 || flag2) << std::endl;  // true || false = true
        std::cout << "  flag1 || flag3: " << (flag1 || flag3) << std::endl;  // true || true = true
        std::cout << "  flag2 || flag3: " << (flag2 || flag3) << std::endl;  // false || true = true
        
        // ========== 逻辑非运算符 ==========
        // ! : 逻辑非（NOT），取反操作
        std::cout << "\n逻辑非 (!):" << std::endl;
        std::cout << "  !flag1: " << (!flag1) << std::endl;  // !true = false
        std::cout << "  !flag2: " << (!flag2) << std::endl;  // !false = true
        std::cout << "  !!flag1: " << (!!flag1) << std::endl;  // !!true = true
        
        // ========== 短路求值 ==========
        std::cout << "\n短路求值演示:" << std::endl;
        int count = 0;
        
        // 如果第一个条件为false，第二个条件不会执行
        bool result1 = (false && (++count > 0));
        std::cout << "  false && ++count>0: " << result1 << ", count=" << count << " (count未增加)" << std::endl;
        
        count = 0;  // 重置
        // 如果第一个条件为true，第二个条件仍会执行
        bool result2 = (true && (++count > 0));
        std::cout << "  true && ++count>0: " << result2 << ", count=" << count << " (count增加)" << std::endl;
        
        // ========== 逻辑运算符与整数 ==========
        std::cout << "\n整数与逻辑运算:" << std::endl;
        int num1 = 5, num2 = 0;
        std::cout << "  " << num1 << " && " << num2 << ": " << (num1 && num2) << std::endl;  // 非零为true，零为false
        std::cout << "  " << num1 << " || " << num2 << ": " << (num1 || num2) << std::endl;
        std::cout << "  !" << num1 << ": " << (!num1) << std::endl;
    }

    void demonstrateBitwiseOperators() {
        std::cout << "\n========== 位运算符演示 ==========" << std::endl;
        
        // ========== 原始数据 ==========
        unsigned char x = 12;  // 二进制: 00001100
        unsigned char y = 7;   // 二进制: 00000111
        std::cout << "原始数据: x=" << (int)x << " (二进制: " << std::bitset<8>(x) << ")" << std::endl;
        std::cout << "           y=" << (int)y << " (二进制: " << std::bitset<8>(y) << ")" << std::endl;
        
        // ========== 位与运算符 ==========
        // & : 按位与（AND），对应位都为1时结果为1
        unsigned char and_result = x & y;
        std::cout << "\n按位与 (&):" << std::endl;
        std::cout << "  " << std::bitset<8>(x) << " & " << std::bitset<8>(y) << " = " << std::bitset<8>(and_result) << " (" << (int)and_result << ")" << std::endl;
        
        // ========== 位或运算符 ==========
        // | : 按位或（OR），对应位有一个为1时结果为1
        unsigned char or_result = x | y;
        std::cout << "\n按位或 (|):" << std::endl;
        std::cout << "  " << std::bitset<8>(x) << " | " << std::bitset<8>(y) << " = " << std::bitset<8>(or_result) << " (" << (int)or_result << ")" << std::endl;
        
        // ========== 位异或运算符 ==========
        // ^ : 按位异或（XOR），对应位不同时结果为1
        unsigned char xor_result = x ^ y;
        std::cout << "\n按位异或 (^):" << std::endl;
        std::cout << "  " << std::bitset<8>(x) << " ^ " << std::bitset<8>(y) << " = " << std::bitset<8>(xor_result) << " (" << (int)xor_result << ")" << std::endl;
        
        // ========== 位非运算符 ==========
        // ~ : 按位非（NOT），各位取反
        unsigned char not_x = ~x;
        std::cout << "\n按位非 (~):" << std::endl;
        std::cout << "  ~" << std::bitset<8>(x) << " = " << std::bitset<8>(not_x) << " (" << (int)not_x << ")" << std::endl;
        
        // ========== 左移运算符 ==========
        // << : 左移，将二进制位向左移动
        unsigned char left_shift = x << 2;
        std::cout << "\n左移 (<<):" << std::endl;
        std::cout << "  " << std::bitset<8>(x) << " << 2 = " << std::bitset<8>(left_shift) << " (" << (int)left_shift << ")" << std::endl;
        std::cout << "  公式: x << n = x * 2^n = " << x << " << 2 = " << x * 4 << " = " << (int)left_shift << std::endl;
        
        // ========== 右移运算符 ==========
        // >> : 右移，将二进制位向右移动
        unsigned char right_shift = x >> 2;
        std::cout << "\n右移 (>>):" << std::endl;
        std::cout << "  " << std::bitset<8>(x) << " >> 2 = " << std::bitset<8>(right_shift) << " (" << (int)right_shift << ")" << std::endl;
        std::cout << "  公式: x >> n = x / 2^n = " << x << " >> 2 = " << x / 4 << " = " << (int)right_shift << std::endl;
        
        // ========== 位运算符应用 ==========
        std::cout << "\n位运算符应用:" << std::endl;
        int number = 123;  // 二进制: 01111011
        
        // 检查某一位是否为1
        bool bit3_set = (number & (1 << 3)) != 0;  // 检查第3位
        std::cout << "  数字 " << number << " 的第3位是否为1: " << (bit3_set ? "是" : "否") << std::endl;
        
        // 设置某一位为1
        int number_set = number | (1 << 5);  // 设置第5位
        std::cout << "  设置第5位为1: " << number_set << std::endl;
        
        // 清除某一位
        int number_clear = number & ~(1 << 2);  // 清除第2位
        std::cout << "  清除第2位: " << number_clear << std::endl;
        
        // 翻转某一位
        int number_toggle = number ^ (1 << 1);  // 翻转第1位
        std::cout << "  翻转第1位: " << number_toggle << std::endl;
    }

    void demonstrateOtherOperators() {
        std::cout << "\n========== 其他重要运算符演示 ==========" << std::endl;
        
        // ========== 条件运算符 ==========
        // ?: : 条件运算符，语法: 条件 ? 值1 : 值2
        std::cout << "条件运算符 (?:):" << std::endl;
        int age = 20;
        std::string status = (age >= 18) ? "成年人" : "未成年人";
        std::cout << "  年龄 " << age << ": " << status << std::endl;
        
        int score = 85;
        std::string grade = (score >= 90) ? "A" : 
                           (score >= 80) ? "B" : 
                           (score >= 70) ? "C" : "D";
        std::cout << "  成绩 " << score << ": 等级 " << grade << " (嵌套条件运算符)" << std::endl;
        
        // ========== 逗号运算符 ==========
        // , : 逗号运算符，从左到右计算多个表达式，返回最右边表达式的值
        std::cout << "\n逗号运算符 (,):" << std::endl;
        int result = (a = 5, b = 10, a + b);  // 依次执行a=5, b=10, 返回a+b=15
        std::cout << "  (a=5, b=10, a+b) = " << result << std::endl;
        
        // 逗号运算符在for循环中的应用
        std::cout << "  for循环中的应用:" << std::endl;
        for (int i = 0, j = 10; i < 5; i++, j--) {
            std::cout << "    i=" << i << ", j=" << j << std::endl;
        }
        
        // ========== sizeof运算符 ==========
        // sizeof: 获取数据类型或变量的大小（字节数）
        std::cout << "\nsizeof 运算符:" << std::endl;
        std::cout << "  sizeof(int): " << sizeof(int) << " 字节" << std::endl;
        std::cout << "  sizeof(double): " << sizeof(double) << " 字节" << std::endl;
        std::cout << "  sizeof(char): " << sizeof(char) << " 字节" << std::endl;
        std::cout << "  sizeof(bool): " << sizeof(bool) << " 字节" << std::endl;
        std::cout << "  sizeof(变量a): " << sizeof(a) << " 字节" << std::endl;
        
        // ========== 作用域解析运算符 ==========
        // :: : 作用域解析运算符，用于访问全局变量或类成员
        std::cout << "\n作用域解析运算符 (::):" << std::endl;
        int a = 100;  // 局部变量a
        std::cout << "  局部变量a: " << a << std::endl;
        std::cout << "  成员变量a: " << this->a << " (通过this指针访问)" << std::endl;
        
        // ========== 成员访问运算符 ==========
        // . : 成员访问运算符，通过对象访问成员变量或成员函数
        // -> : 指针成员访问运算符，通过指针访问成员变量或成员函数
        std::cout << "\n成员访问运算符 (. 和 ->):" << std::endl;
        std::string str = "Hello";
        std::cout << "  str.length(): " << str.length() << " (使用.)" << std::endl;
        
        std::string* str_ptr = &str;
        std::cout << "  str_ptr->length(): " << str_ptr->length() << " (使用->)" << std::endl;
        std::cout << "  (*str_ptr).length(): " << (*str_ptr).length() << " (使用*和.)" << std::endl;
    }

    void demonstrateTypeCasting() {
        std::cout << "\n========== 类型转换演示 ==========" << std::endl;
        
        // ========== 隐式类型转换 ==========
        // 整数提升
        int int_val = 42;
        long long_val = int_val;  // int 转换为 long
        std::cout << "整数提升:" << std::endl;
        std::cout << "  int(" << int_val << ") -> long(" << long_val << ")" << std::endl;
        
        // 浮点提升
        float float_val = 3.14f;
        double double_val = float_val;  // float 转换为 double
        std::cout << "\n浮点提升:" << std::endl;
        std::cout << "  float(" << float_val << ") -> double(" << double_val << ")" << std::endl;
        
        // 整数到浮点转换
        int int_to_float = 42;
        float float_from_int = int_to_float;  // int 转换为 float
        std::cout << "\n整数到浮点:" << std::endl;
        std::cout << "  int(" << int_to_float << ") -> float(" << float_from_int << ")" << std::endl;
        
        // ========== 显式类型转换（C风格） ==========
        // (类型)变量 : C风格强制类型转换
        double pi = 3.14159;
        int int_from_double = (int)pi;  // 截断小数部分
        std::cout << "\nC风格强制转换:" << std::endl;
        std::cout << "  (int)" << pi << " = " << int_from_double << " (截断)" << std::endl;
        
        // ========== 静态类型转换 ==========
        // static_cast<类型>(变量) : 静态类型转换，编译时检查
        float float_from_double = static_cast<float>(pi);
        int int_from_float = static_cast<int>(float_from_double);
        std::cout << "\n静态类型转换:" << std::endl;
        std::cout << "  static_cast<float>(" << pi << ") = " << float_from_double << std::endl;
        std::cout << "  static_cast<int>(" << float_from_double << ") = " << int_from_float << std::endl;
        
        // ========== 整数除法与浮点除法 ==========
        int numerator = 7;
        int denominator = 2;
        std::cout << "\n除法类型转换:" << std::endl;
        std::cout << "  " << numerator << " / " << denominator << " = " << (numerator / denominator) << " (整数除法)" << std::endl;
        std::cout << "  " << numerator << " / (double)" << denominator << " = " << (numerator / static_cast<double>(denominator)) << " (浮点除法)" << std::endl;
        
        // ========== 字符与ASCII值 ==========
        char letter = 'A';
        int ascii_val = static_cast<int>(letter);
        char char_from_ascii = static_cast<char>(65);
        std::cout << "\n字符与ASCII转换:" << std::endl;
        std::cout << "  '" << letter << "' 的ASCII值: " << ascii_val << std::endl;
        std::cout << "  ASCII " << ascii_val << " 对应的字符: '" << char_from_ascii << "'" << std::endl;
        
        // ========== 布尔类型转换 ==========
        int non_zero = 42;
        int zero = 0;
        bool bool_from_non_zero = static_cast<bool>(non_zero);
        bool bool_from_zero = static_cast<bool>(zero);
        std::cout << "\n整数到布尔转换:" << std::endl;
        std::cout << "  bool(" << non_zero << ") = " << bool_from_non_zero << std::endl;
        std::cout << "  bool(" << zero << ") = " << bool_from_zero << std::endl;
    }

    // 主运行函数
    void runAllDemos() {
        std::cout << "================================================" << std::endl;
        std::cout << "    C++ 基本数据类型和运算符完整演示程序" << std::endl;
        std::cout << "================================================" << std::endl;
        
        // 基本数据类型演示
        demonstrateIntegerTypes();
        demonstrateFloatingPointTypes();
        demonstrateBooleanAndCharacterTypes();
        
        // 基本运算符演示
        demonstrateArithmeticOperators();
        demonstrateRelationalOperators();
        demonstrateLogicalOperators();
        demonstrateBitwiseOperators();
        demonstrateOtherOperators();
        demonstrateTypeCasting();
        
        std::cout << "\n================================================" << std::endl;
        std::cout << "         演示完成！" << std::endl;
        std::cout << "================================================" << std::endl;
    }
};

// 主函数
int main() {
    DataTypesOperatorsDemo demo;
    demo.runAllDemos();
    
    return 0;
}