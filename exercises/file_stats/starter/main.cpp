#include <filesystem>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <directory> [--recursive]\n";
        return 1;
    }

    const std::filesystem::path directory{argv[1]};
    // 练习：按照上级 README 的五个阶段补充数据模型、扫描、格式化和错误处理。
    std::cout << "Directory: " << directory << '\n';
    return 0;
}
