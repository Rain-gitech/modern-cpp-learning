#include "file_stats/file_stats.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <variant>

namespace {

int exitCode(file_stats::ErrorCode code) {
    switch (code) {
        case file_stats::ErrorCode::not_found:
            return 2;
        case file_stats::ErrorCode::not_directory:
            return 3;
        case file_stats::ErrorCode::permission_denied:
            return 4;
        case file_stats::ErrorCode::io_error:
            return 5;
    }
    return EXIT_FAILURE;
}

void printUsage(const char* program) {
    std::cerr << "Usage: " << program << " <directory> [--recursive]\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    bool recursive = false;
    if (argc == 3) {
        if (std::string{argv[2]} != "--recursive") {
            printUsage(argv[0]);
            return EXIT_FAILURE;
        }
        recursive = true;
    }

    const auto result = file_stats::collect(std::filesystem::path{argv[1]}, recursive);
    if (const auto* error = std::get_if<file_stats::Error>(&result)) {
        std::cerr << "Error: " << error->message << '\n';
        return exitCode(error->code);
    }

    std::cout << file_stats::format(std::get<file_stats::Statistics>(result));
    return EXIT_SUCCESS;
}
