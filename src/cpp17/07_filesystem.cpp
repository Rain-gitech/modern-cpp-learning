/*
理论摘要：
- filesystem::path 表示平台路径语义，不应当作普通字符串进行手工拼接。
- 目录枚举顺序未指定，需要稳定输出时必须显式排序。
- 文件系统是外部可变状态，先检查再操作仍可能发生 TOCTOU 竞态。
- 异常重载适合失败即终止；error_code 重载适合批处理和错误汇总。
- 常见陷阱：权限、符号链接、文件消失和路径编码都可能导致操作失败。
详细理论：docs/theory/cpp17.md - 24. filesystem
*/
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

using namespace std;

void printPathInfo(const fs::path& path) {
    cout << "Path: " << path << endl;
    cout << "  Root name: " << path.root_name() << endl;
    cout << "  Root directory: " << path.root_directory() << endl;
    cout << "  Parent path: " << path.parent_path() << endl;
    cout << "  Filename: " << path.filename() << endl;
    cout << "  Stem: " << path.stem() << endl;
    cout << "  Extension: " << path.extension() << endl;
}


int main() {
    cout << "=== C++17: std::filesystem ===" << endl;

    cout << "\n--- Path Operations ---" << endl;
    fs::path currentPath = fs::current_path();
    cout << "Current path: " << currentPath << endl;

    fs::path testPath = currentPath / "test_dir";
    cout << "Test path: " << testPath << endl;

    fs::path filePath = testPath / "example.txt";
    printPathInfo(filePath);

    cout << "\n--- Directory Operations ---" << endl;
    if (!fs::exists(testPath)) {
        if (fs::create_directory(testPath)) {
            cout << "Created directory: " << testPath << endl;
        }
    } else {
        cout << "Directory already exists: " << testPath << endl;
    }

    fs::path subDir = testPath / "subdir";
    if (fs::create_directories(subDir)) {
        cout << "Created nested directories: " << subDir << endl;
    }

    cout << "\n--- File Operations ---" << endl;
    {
        ofstream file(filePath);
        if (file.is_open()) {
            file << "Hello from std::filesystem!" << endl;
            file << "This is a test file." << endl;
            file.close();
            cout << "Created file: " << filePath << endl;
        }
    }

    if (fs::exists(filePath)) {
        cout << "File exists: " << filePath << endl;
        cout << "File size: " << fs::file_size(filePath) << " bytes" << endl;
    }

    fs::path copyPath = testPath / "example_copy.txt";
    fs::copy_file(filePath, copyPath, fs::copy_options::overwrite_existing);
    cout << "Copied file to: " << copyPath << endl;

    fs::path renamePath = testPath / "example_renamed.txt";
    fs::rename(copyPath, renamePath);
    cout << "Renamed to: " << renamePath << endl;

    cout << "\n--- Directory Iteration ---" << endl;
    cout << "Contents of " << testPath << ":" << endl;
    for (const auto& entry : fs::directory_iterator(testPath)) {
        cout << "  " << entry.path();
        if (entry.is_directory()) {
            cout << " [DIR]";
        } else if (entry.is_regular_file()) {
            cout << " [FILE, " << entry.file_size() << " bytes]";
        }
        cout << endl;
    }

    cout << "\n--- Recursive Directory Iteration ---" << endl;
    cout << "Recursive contents:" << endl;
    for (const auto& entry : fs::recursive_directory_iterator(testPath)) {
        cout << "  " << entry.path() << endl;
    }

    cout << "\n--- File Status ---" << endl;
    auto status = fs::status(filePath);
    cout << "File type: ";
    switch (status.type()) {
        case fs::file_type::regular: cout << "Regular file"; break;
        case fs::file_type::directory: cout << "Directory"; break;
        case fs::file_type::symlink: cout << "Symlink"; break;
        default: cout << "Other"; break;
    }
    cout << endl;

    auto perms = status.permissions();
    cout << "Permissions: ";
    if ((perms & fs::perms::owner_read) != fs::perms::none) cout << "r";
    if ((perms & fs::perms::owner_write) != fs::perms::none) cout << "w";
    if ((perms & fs::perms::owner_exec) != fs::perms::none) cout << "x";
    cout << endl;

    cout << "\n--- Space Info ---" << endl;
    auto spaceInfo = fs::space(currentPath);
    cout << "Space info for " << currentPath << ":" << endl;
    cout << "  Capacity: " << spaceInfo.capacity / (1024 * 1024) << " MB" << endl;
    cout << "  Free: " << spaceInfo.free / (1024 * 1024) << " MB" << endl;
    cout << "  Available: " << spaceInfo.available / (1024 * 1024) << " MB" << endl;

    cout << "\n--- Cleanup ---" << endl;
    if (fs::remove(renamePath)) {
        cout << "Removed: " << renamePath << endl;
    }
    if (fs::remove(filePath)) {
        cout << "Removed: " << filePath << endl;
    }
    if (fs::remove_all(testPath)) {
        cout << "Removed directory and contents: " << testPath << endl;
    }

    cout << "\n--- Key Features ---" << endl;
    cout << "1. Cross-platform path handling" << endl;
    cout << "2. Directory creation and iteration" << endl;
    cout << "3. File operations (copy, move, delete)" << endl;
    cout << "4. File status and permissions" << endl;
    cout << "5. Space information" << endl;
    cout << "6. Recursive directory traversal" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：列出给定目录直属的所有 .cpp 普通文件，并按路径排序。
任务 B：递归计算普通文件总字节数，使用 error_code 报告失败。
验收条件：输出不依赖目录枚举顺序，对符号链接和权限错误有明确策略。
参考答案：docs/solutions/cpp17.md - 24. filesystem
*/
