#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <variant>

namespace file_stats {

struct ExtensionStatistics {
    std::uintmax_t file_count{0};
    std::uintmax_t total_bytes{0};
};

struct Statistics {
    std::uintmax_t file_count{0};
    std::uintmax_t total_bytes{0};
    std::map<std::string, ExtensionStatistics> by_extension;
};

enum class ErrorCode {
    not_found,
    not_directory,
    permission_denied,
    io_error
};

struct Error {
    ErrorCode code;
    std::string message;
};

using Result = std::variant<Statistics, Error>;

Result collect(const std::filesystem::path& directory, bool recursive);
std::string format(const Statistics& statistics);

}  // namespace file_stats
