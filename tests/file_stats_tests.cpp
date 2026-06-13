#include "file_stats/file_stats.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace {

class TempDirectory {
public:
    TempDirectory()
        : path_(fs::temp_directory_path() / "modern_cpp_file_stats_tests") {
        std::error_code error;
        fs::remove_all(path_, error);
        fs::create_directories(path_ / "nested");
    }

    ~TempDirectory() {
        std::error_code error;
        fs::remove_all(path_, error);
    }

    const fs::path& path() const noexcept {
        return path_;
    }

private:
    fs::path path_;
};

void writeFile(const fs::path& path, const std::string& contents) {
    std::ofstream output{path, std::ios::binary};
    output << contents;
}

void expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void testNonRecursiveStatistics() {
    TempDirectory directory;
    writeFile(directory.path() / "alpha.txt", "abc");
    writeFile(directory.path() / "README", "12345");
    writeFile(directory.path() / "nested" / "beta.cpp", "1234567");

    const auto result = file_stats::collect(directory.path(), false);
    expect(std::holds_alternative<file_stats::Statistics>(result),
           "valid directory should produce statistics");

    const auto& statistics = std::get<file_stats::Statistics>(result);
    expect(statistics.file_count == 2, "non-recursive scan should ignore nested files");
    expect(statistics.total_bytes == 8, "non-recursive byte total should be exact");
    expect(statistics.by_extension.at(".txt").file_count == 1, "txt group should exist");
    expect(statistics.by_extension.at("<none>").total_bytes == 5,
           "files without extension should use <none>");
}

void testRecursiveStatistics() {
    TempDirectory directory;
    writeFile(directory.path() / "alpha.txt", "abc");
    writeFile(directory.path() / "nested" / "beta.cpp", "1234567");

    const auto result = file_stats::collect(directory.path(), true);
    const auto& statistics = std::get<file_stats::Statistics>(result);
    expect(statistics.file_count == 2, "recursive scan should include nested files");
    expect(statistics.total_bytes == 10, "recursive byte total should be exact");
    expect(statistics.by_extension.at(".cpp").file_count == 1, "cpp group should exist");
}

void testInvalidPaths() {
    TempDirectory directory;
    const auto missing = file_stats::collect(directory.path() / "missing", false);
    expect(std::get<file_stats::Error>(missing).code == file_stats::ErrorCode::not_found,
           "missing path should return not_found");

    const auto file_path = directory.path() / "single.txt";
    writeFile(file_path, "x");
    const auto file = file_stats::collect(file_path, false);
    expect(std::get<file_stats::Error>(file).code == file_stats::ErrorCode::not_directory,
           "file path should return not_directory");
}

#ifndef _WIN32
void testPermissionDenied() {
    TempDirectory directory;
    const auto restricted = directory.path() / "restricted";
    fs::create_directory(restricted);
    fs::permissions(restricted, fs::perms::none);

    const auto result = file_stats::collect(restricted, false);

    fs::permissions(restricted, fs::perms::owner_all);
    expect(std::holds_alternative<file_stats::Error>(result),
           "inaccessible directory should produce an error");
    expect(std::get<file_stats::Error>(result).code == file_stats::ErrorCode::permission_denied,
           "inaccessible directory should return permission_denied");
}
#endif

void testStableFormatting() {
    file_stats::Statistics statistics;
    statistics.file_count = 3;
    statistics.total_bytes = 15;
    statistics.by_extension[".txt"] = {2, 10};
    statistics.by_extension[".cpp"] = {1, 5};

    const auto output = file_stats::format(statistics);
    expect(output.find(".cpp: files=1, bytes=5") < output.find(".txt: files=2, bytes=10"),
           "extension output should be sorted");
}

}  // namespace

int main() {
    testNonRecursiveStatistics();
    testRecursiveStatistics();
    testInvalidPaths();
#ifndef _WIN32
    testPermissionDenied();
#endif
    testStableFormatting();
    std::cout << "All file_stats tests passed\n";
}
