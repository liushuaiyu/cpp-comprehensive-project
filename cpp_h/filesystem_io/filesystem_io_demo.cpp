// C++20 文件系统与I/O示例
// 演示高级文件操作、文件系统操作和C++17文件系统库

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <stdexcept>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <thread>
#include <iomanip>
#include <fstream>
#include <filesystem>
#include <system_error>
#include <list>
#include <algorithm>

// 系统头文件
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/uio.h>
#include <aio.h>
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <sys/xattr.h>

// 命名空间
namespace fs = std::filesystem;

// 函数声明
void demo_advanced_file_operations();
void demo_non_blocking_io();
void demo_scatter_gather_io();
void demo_direct_io();
void demo_file_system_operations();
void demo_dir_operations();
void demo_file_attributes();
void demo_links_and_symlinks();
void demo_mount_info();
void demo_std_filesystem();
void demo_path_operations();
void demo_file_status();
void demo_directory_traversal();
void demo_filesystem_exceptions();

// 辅助函数
void print_error(const std::string& operation, int err_num);
void create_test_file(const std::string& filename, const std::string& content);
void cleanup_test_files();

// 测试文件和目录
const std::string TEST_DIR = "./test_dir";
const std::string TEST_FILE1 = TEST_DIR + "/test_file1.txt";
const std::string TEST_FILE2 = TEST_DIR + "/test_file2.txt";
const std::string SYMLINK_NAME = TEST_DIR + "/symlink_test";
const std::string HARD_LINK_NAME = TEST_DIR + "/hardlink_test";

int main() {
    std::cout << "=== C++20 文件系统与I/O演示 ===\n\n";
    
    try {
        // 清理之前的测试文件
        cleanup_test_files();
        
        // 创建测试目录
        fs::create_directory(TEST_DIR);
        
        // 1. 演示高级文件操作
        demo_advanced_file_operations();
        std::cout << "\n";
        
        // 2. 演示文件系统操作
        demo_file_system_operations();
        std::cout << "\n";
        
        // 3. 演示标准库文件系统
        demo_std_filesystem();
        std::cout << "\n";
        
        // 清理测试文件
        cleanup_test_files();
        
        std::cout << "=== 文件系统与I/O演示完成 ===\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        cleanup_test_files();
        return EXIT_FAILURE;
    }
}

// 演示高级文件操作
void demo_advanced_file_operations() {
    std::cout << "1. 高级文件操作演示\n";
    std::cout << "-----------------------------------\n";
    
    // 创建测试文件
    create_test_file(TEST_FILE1, "Hello, Advanced File Operations!\nThis is a test file.\n");
    
    // 演示非阻塞I/O
    demo_non_blocking_io();
    std::cout << "\n";
    
    // 演示分散/聚集I/O
    demo_scatter_gather_io();
    std::cout << "\n";
    
    // 演示直接I/O
    demo_direct_io();
}

// 演示非阻塞I/O
void demo_non_blocking_io() {
    std::cout << "非阻塞I/O演示:\n";
    
    // 打开文件，设置非阻塞标志
    int fd = open(TEST_FILE1.c_str(), O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        print_error("open", errno);
        return;
    }
    
    // 读取文件内容
    std::array<char, 256> buffer;
    ssize_t bytes_read = read(fd, buffer.data(), buffer.size());
    
    if (bytes_read == -1) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            std::cout << "非阻塞I/O: 没有数据可用，需要重试\n";
        } else {
            print_error("read", errno);
        }
    } else {
        std::cout << "非阻塞I/O: 读取到 " << bytes_read << " 字节\n";
        std::cout << "内容: '" << std::string(buffer.data(), bytes_read) << "'\n";
    }
    
    // 关闭文件
    close(fd);
}

// 演示分散/聚集I/O
void demo_scatter_gather_io() {
    std::cout << "分散/聚集I/O演示:\n";
    
    // 创建多个缓冲区用于分散读取
    std::array<char, 10> buffer1;
    std::array<char, 15> buffer2;
    std::array<char, 20> buffer3;
    
    // 设置iovec结构数组，用于分散读取
    std::array<struct iovec, 3> iov;
    iov[0].iov_base = buffer1.data();
    iov[0].iov_len = buffer1.size();
    iov[1].iov_base = buffer2.data();
    iov[1].iov_len = buffer2.size();
    iov[2].iov_base = buffer3.data();
    iov[2].iov_len = buffer3.size();
    
    // 打开文件
    int fd = open(TEST_FILE1.c_str(), O_RDONLY);
    if (fd == -1) {
        print_error("open", errno);
        return;
    }
    
    // 使用readv进行分散读取
    ssize_t total_read = readv(fd, iov.data(), iov.size());
    if (total_read == -1) {
        print_error("readv", errno);
    } else {
        std::cout << "分散读取: 总读取 " << total_read << " 字节\n";
        std::cout << "缓冲区1: '" << std::string(buffer1.data(), iov[0].iov_len) << "'\n";
        std::cout << "缓冲区2: '" << std::string(buffer2.data(), iov[1].iov_len) << "'\n";
        std::cout << "缓冲区3: '" << std::string(buffer3.data(), iov[2].iov_len) << "'\n";
    }
    
    // 创建多个缓冲区用于聚集写入
    const char* write_buf1 = "Part 1: ";
    const char* write_buf2 = "Scatter/Gather ";
    const char* write_buf3 = "I/O Demo\n";
    
    std::array<struct iovec, 3> write_iov;
    write_iov[0].iov_base = const_cast<char*>(write_buf1);
    write_iov[0].iov_len = strlen(write_buf1);
    write_iov[1].iov_base = const_cast<char*>(write_buf2);
    write_iov[1].iov_len = strlen(write_buf2);
    write_iov[2].iov_base = const_cast<char*>(write_buf3);
    write_iov[2].iov_len = strlen(write_buf3);
    
    // 打开文件用于写入
    int write_fd = open(TEST_FILE2.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (write_fd == -1) {
        print_error("open", errno);
        close(fd);
        return;
    }
    
    // 使用writev进行聚集写入
    ssize_t total_written = writev(write_fd, write_iov.data(), write_iov.size());
    if (total_written == -1) {
        print_error("writev", errno);
    } else {
        std::cout << "聚集写入: 总写入 " << total_written << " 字节\n";
    }
    
    // 关闭文件
    close(fd);
    close(write_fd);
}

// 演示直接I/O
void demo_direct_io() {
    std::cout << "直接I/O演示:\n";
    
    // 直接I/O需要缓冲区对齐到页面大小
    long page_size = sysconf(_SC_PAGESIZE);
    std::cout << "系统页面大小: " << page_size << " 字节\n";
    
    // 分配对齐的缓冲区
    void* aligned_buffer = nullptr;
    posix_memalign(&aligned_buffer, page_size, page_size);
    if (!aligned_buffer) {
        std::cerr << "posix_memalign 失败\n";
        return;
    }
    
    // 准备写入数据
    const char* write_data = "Direct I/O Test Data\n";
    strncpy(static_cast<char*>(aligned_buffer), write_data, page_size - 1);
    
    // 打开文件，设置O_DIRECT标志进行直接I/O
    int fd = open("./direct_io_test.txt", O_WRONLY | O_CREAT | O_TRUNC | O_DIRECT, 0644);
    if (fd == -1) {
        print_error("open", errno);
        free(aligned_buffer);
        return;
    }
    
    // 写入数据
    ssize_t written = write(fd, aligned_buffer, page_size);
    if (written == -1) {
        print_error("write (direct I/O)", errno);
    } else {
        std::cout << "直接I/O: 写入 " << written << " 字节\n";
    }
    
    // 关闭文件
    close(fd);
    free(aligned_buffer);
    
    // 清理测试文件
    unlink("./direct_io_test.txt");
}

// 演示文件系统操作
void demo_file_system_operations() {
    std::cout << "2. 文件系统操作演示\n";
    std::cout << "-----------------------------------\n";
    
    // 演示目录操作
    demo_dir_operations();
    std::cout << "\n";
    
    // 演示文件属性修改
    demo_file_attributes();
    std::cout << "\n";
    
    // 演示链接和符号链接
    demo_links_and_symlinks();
    std::cout << "\n";
    
    // 演示挂载信息查询
    demo_mount_info();
}

// 演示目录操作
void demo_dir_operations() {
    std::cout << "目录操作演示:\n";
    
    // 打开目录
    DIR* dir = opendir(TEST_DIR.c_str());
    if (!dir) {
        print_error("opendir", errno);
        return;
    }
    
    // 读取目录内容
    std::cout << "目录 " << TEST_DIR << " 中的内容:\n";
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::cout << "  " << entry->d_name;
        
        // 判断文件类型
        switch (entry->d_type) {
            case DT_REG: std::cout << " (普通文件)\n";
                break;
            case DT_DIR: std::cout << " (目录)\n";
                break;
            case DT_LNK: std::cout << " (符号链接)\n";
                break;
            default: std::cout << " (其他类型: " << entry->d_type << ")\n";
                break;
        }
    }
    
    // 关闭目录
    closedir(dir);
    
    // 创建子目录
    std::string subdir = TEST_DIR + "/subdir";
    if (mkdir(subdir.c_str(), 0755) == 0) {
        std::cout << "成功创建子目录: " << subdir << std::endl;
    } else {
        print_error("mkdir", errno);
    }
    
    // 删除子目录
    if (rmdir(subdir.c_str()) == 0) {
        std::cout << "成功删除子目录: " << subdir << std::endl;
    } else {
        print_error("rmdir", errno);
    }
}

// 演示文件属性修改
void demo_file_attributes() {
    std::cout << "文件属性修改演示:\n";
    
    // 获取文件状态
    struct stat file_stat;
    if (stat(TEST_FILE1.c_str(), &file_stat) == -1) {
        print_error("stat", errno);
        return;
    }
    
    std::cout << "原文件权限: 0" << std::oct << (file_stat.st_mode & 0777) << std::dec << std::endl;
    
    // 修改文件权限
    if (chmod(TEST_FILE1.c_str(), 0600) == 0) {
        std::cout << "成功将文件权限修改为 0600\n";
    } else {
        print_error("chmod", errno);
    }
    
    // 恢复原权限
    if (chmod(TEST_FILE1.c_str(), 0644) == 0) {
        std::cout << "成功将文件权限恢复为 0644\n";
    } else {
        print_error("chmod", errno);
    }
    
    // 获取文件所有者
    std::cout << "文件所有者UID: " << file_stat.st_uid << ", GID: " << file_stat.st_gid << std::endl;
    
    // 修改文件访问和修改时间
    struct timespec times[2];
    times[0].tv_sec = time(nullptr);  // 访问时间
    times[0].tv_nsec = 0;
    times[1].tv_sec = time(nullptr); // 修改时间
    times[1].tv_nsec = 0;
    
    if (utimensat(AT_FDCWD, TEST_FILE1.c_str(), times, 0) == 0) {
        std::cout << "成功更新文件时间戳\n";
    } else {
        print_error("utimensat", errno);
    }
}

// 演示链接和符号链接
void demo_links_and_symlinks() {
    std::cout << "链接和符号链接演示:\n";
    
    // 创建硬链接
    if (link(TEST_FILE1.c_str(), HARD_LINK_NAME.c_str()) == 0) {
        std::cout << "成功创建硬链接: " << HARD_LINK_NAME << std::endl;
    } else {
        print_error("link", errno);
    }
    
    // 创建符号链接
    if (symlink(TEST_FILE1.c_str(), SYMLINK_NAME.c_str()) == 0) {
        std::cout << "成功创建符号链接: " << SYMLINK_NAME << std::endl;
    } else {
        print_error("symlink", errno);
    }
    
    // 读取符号链接目标
    char link_target[PATH_MAX];
    ssize_t len = readlink(SYMLINK_NAME.c_str(), link_target, sizeof(link_target) - 1);
    if (len != -1) {
        link_target[len] = '\0';
        std::cout << "符号链接 " << SYMLINK_NAME << " 指向: " << link_target << std::endl;
    } else {
        print_error("readlink", errno);
    }
    
    // 检查文件是否是符号链接
    struct stat link_stat;
    if (lstat(SYMLINK_NAME.c_str(), &link_stat) == 0) {
        if (S_ISLNK(link_stat.st_mode)) {
            std::cout << SYMLINK_NAME << " 是符号链接\n";
        }
    } else {
        print_error("lstat", errno);
    }
}

// 演示挂载信息
void demo_mount_info() {
    std::cout << "挂载信息查询演示:\n";
    
    // 打开/proc/mounts文件查看挂载信息
    std::ifstream mounts_file("/proc/mounts");
    if (mounts_file.is_open()) {
        std::cout << "/proc/mounts 内容 (前5行):\n";
        std::string line;
        int count = 0;
        while (std::getline(mounts_file, line) && count < 5) {
            std::cout << "  " << line << std::endl;
            count++;
        }
        mounts_file.close();
    } else {
        std::cerr << "无法打开 /proc/mounts\n";
    }
}

// 演示C++17文件系统库
void demo_std_filesystem() {
    std::cout << "3. C++17 文件系统库演示\n";
    std::cout << "-----------------------------------\n";
    
    // 演示路径操作
    demo_path_operations();
    std::cout << "\n";
    
    // 演示文件状态
    demo_file_status();
    std::cout << "\n";
    
    // 演示目录遍历
    demo_directory_traversal();
    std::cout << "\n";
    
    // 演示文件系统异常处理
    demo_filesystem_exceptions();
}

// 演示路径操作
void demo_path_operations() {
    std::cout << "路径操作演示:\n";
    
    // 创建路径对象
    fs::path p1 = "./test_dir/test_file.txt";
    fs::path p2 = "/home/user/documents/file.txt";
    
    std::cout << "路径 p1: " << p1 << std::endl;
    std::cout << "路径 p2: " << p2 << std::endl;
    
    // 路径组件
    std::cout << "p2 的根目录: " << p2.root_directory() << std::endl;
    std::cout << "p2 的根路径: " << p2.root_path() << std::endl;
    std::cout << "p2 的相对路径: " << p2.relative_path() << std::endl;
    std::cout << "p2 的父路径: " << p2.parent_path() << std::endl;
    std::cout << "p2 的文件名: " << p2.filename() << std::endl;
    std::cout << "p2 的文件名主干: " << p2.stem() << std::endl;
    std::cout << "p2 的扩展名: " << p2.extension() << std::endl;
    
    // 路径拼接
    fs::path p3 = p2.parent_path() / "new_file.txt";
    std::cout << "路径拼接: " << p3 << std::endl;
    
    // 路径比较
    std::cout << "p1 是否是绝对路径: " << p1.is_absolute() << std::endl;
    std::cout << "p2 是否是绝对路径: " << p2.is_absolute() << std::endl;
    
    // 路径转换
    std::cout << "p1 转换为字符串: " << p1.string() << std::endl;
    std::cout << "p1 转换为原生字符串: " << p1.native() << std::endl;
    
    // 规范化路径
    fs::path p4 = "./test_dir/../test_dir/test_file.txt";
    std::cout << "原始路径 p4: " << p4 << std::endl;
    std::cout << "规范化后 p4: " << fs::canonical(p4) << std::endl;
}

// 演示文件状态
void demo_file_status() {
    std::cout << "文件状态演示:\n";
    
    try {
        // 获取文件状态
        fs::path file_path = TEST_FILE1;
        fs::file_status status = fs::status(file_path);
        
        std::cout << "文件: " << file_path << std::endl;
        std::cout << "是否存在: " << fs::exists(status) << std::endl;
        std::cout << "是否是常规文件: " << fs::is_regular_file(status) << std::endl;
        std::cout << "是否是目录: " << fs::is_directory(status) << std::endl;
        std::cout << "是否是符号链接: " << fs::is_symlink(status) << std::endl;
        
        // 获取文件大小
        if (fs::is_regular_file(file_path)) {
            std::cout << "文件大小: " << fs::file_size(file_path) << " 字节\n";
        }
        
        // 获取文件时间
        auto ftime = fs::last_write_time(file_path);
        auto tp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
            ftime - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
        std::time_t cftime = std::chrono::system_clock::to_time_t(tp);
        std::cout << "最后修改时间: " << std::ctime(&cftime);
        
        // 获取权限
        std::cout << "文件权限: 0" << std::oct << (static_cast<uintmax_t>(fs::status(file_path).permissions()) & 0777) << std::dec << std::endl;
        
    } catch (const fs::filesystem_error& e) {
        std::cerr << "文件系统错误: " << e.what() << std::endl;
    }
}

// 演示目录遍历
void demo_directory_traversal() {
    std::cout << "目录遍历演示:\n";
    
    try {
        fs::path dir_path = TEST_DIR;
        
        // 方法1: 使用fs::directory_iterator
        std::cout << "使用 fs::directory_iterator 遍历 " << dir_path << ":\n";
        for (const auto& entry : fs::directory_iterator(dir_path)) {
            std::cout << "  " << entry.path().filename() << " (" 
                      << (fs::is_directory(entry.status()) ? "目录" : "文件") << ")\n";
        }
        
        // 方法2: 使用fs::recursive_directory_iterator（递归遍历）
    std::cout << "\n使用 fs::recursive_directory_iterator 递归遍历: " << std::endl;
    fs::recursive_directory_iterator it(dir_path);
    fs::recursive_directory_iterator end;
    
    while (it != end) {
        // 打印缩进，表示深度
        std::string indent(it.depth(), ' ');
        std::cout << indent << it->path().filename() << " (" 
                  << (fs::is_directory(it->status()) ? "目录" : "文件") << ")\n";
        ++it;
    }
        
    } catch (const fs::filesystem_error& e) {
        std::cerr << "目录遍历错误: " << e.what() << std::endl;
    }
}

// 演示文件系统异常处理
void demo_filesystem_exceptions() {
    std::cout << "文件系统异常处理演示:\n";
    
    try {
        // 尝试访问不存在的文件
        fs::path non_existent_path = "/path/to/non/existent/file.txt";
        fs::file_size(non_existent_path);
    } catch (const fs::filesystem_error& e) {
        std::cout << "捕获到 filesystem_error: " << e.what() << std::endl;
        std::cout << "错误码: " << e.code() << std::endl;
        std::cout << "路径1: " << e.path1() << std::endl;
        if (!e.path2().empty()) {
            std::cout << "路径2: " << e.path2() << std::endl;
        }
    }
    
    // 演示错误码处理
    std::error_code ec;
    fs::path non_existent_path = "/path/to/non/existent/file.txt";
    bool exists = fs::exists(non_existent_path, ec);
    if (ec) {
        std::cout << "\n使用 error_code 处理错误: " << ec.message() << std::endl;
    }
    std::cout << "文件是否存在: " << exists << std::endl;
}

// 辅助函数
void print_error(const std::string& operation, int err_num) {
    std::cerr << operation << " 失败: " << strerror(err_num) << " (错误码: " << err_num << ")\n";
}

void create_test_file(const std::string& filename, const std::string& content) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("无法创建测试文件: " + filename);
    }
    file << content;
    file.close();
}

void cleanup_test_files() {
    // 删除测试文件和目录
    std::vector<std::string> files_to_remove = {
        TEST_FILE1,
        TEST_FILE2,
        SYMLINK_NAME,
        HARD_LINK_NAME,
        TEST_DIR + "/subdir"
    };
    
    for (const auto& file : files_to_remove) {
        if (fs::exists(file)) {
            if (fs::is_directory(file)) {
                fs::remove(file);
            } else {
                std::remove(file.c_str());
            }
        }
    }
    
    // 删除测试目录
    if (fs::exists(TEST_DIR)) {
        fs::remove_all(TEST_DIR);
    }
}
