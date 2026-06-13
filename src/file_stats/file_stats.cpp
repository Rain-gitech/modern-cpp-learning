#include "file_stats/file_stats.h"

#include <sstream>
#include <system_error>

namespace file_stats {
namespace {

std::string extensionOf(const std::filesystem::path& path) {
    const auto extension = path.extension().string();
    return extension.empty() ? "<none>" : extension;
}

Error fromErrorCode(const std::error_code& error) {
    const auto code = error == std::errc::permission_denied
                          ? ErrorCode::permission_denied
                          : ErrorCode::io_error;
    return {code, error.message()};
}

void addFile(Statistics& statistics, const std::filesystem::directory_entry& entry,
             std::error_code& error) {
    const auto bytes = entry.file_size(error);
    if (error) {
        return;
    }

    ++statistics.file_count;
    statistics.total_bytes += bytes;

    auto& extension = statistics.by_extension[extensionOf(entry.path())];
    ++extension.file_count;
    extension.total_bytes += bytes;
}

template <typename Iterator>
Result collectWithIterator(const std::filesystem::path& directory) {
    Statistics statistics;
    std::error_code error;
    Iterator current{directory, std::filesystem::directory_options::none, error};
    const Iterator end;
    if (error) {
        return fromErrorCode(error);
    }

    while (current != end) {
        if (current->is_regular_file(error)) {
            addFile(statistics, *current, error);
        }
        if (error) {
            return fromErrorCode(error);
        }
        current.increment(error);
        if (error) {
            return fromErrorCode(error);
        }
    }
    return statistics;
}

}  // namespace

Result collect(const std::filesystem::path& directory, bool recursive) {
    std::error_code error;
    const bool exists = std::filesystem::exists(directory, error);
    if (error) {
        return fromErrorCode(error);
    }
    if (!exists) {
        return Error{ErrorCode::not_found, "Path does not exist: " + directory.string()};
    }
    if (!std::filesystem::is_directory(directory, error)) {
        if (error) {
            return fromErrorCode(error);
        }
        return Error{ErrorCode::not_directory, "Path is not a directory: " + directory.string()};
    }

    if (recursive) {
        return collectWithIterator<std::filesystem::recursive_directory_iterator>(directory);
    }
    return collectWithIterator<std::filesystem::directory_iterator>(directory);
}

std::string format(const Statistics& statistics) {
    std::ostringstream output;
    output << "Total files: " << statistics.file_count << '\n'
           << "Total bytes: " << statistics.total_bytes << '\n'
           << "By extension:\n";
    for (const auto& [extension, values] : statistics.by_extension) {
        output << "  " << extension << ": files=" << values.file_count
               << ", bytes=" << values.total_bytes << '\n';
    }
    return output.str();
}

}  // namespace file_stats
