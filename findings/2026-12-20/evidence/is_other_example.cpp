// cppreference / w/cpp/filesystem/is_other — Example (draft)
// Requirement: C++17 <filesystem>
// Design purpose: is_other(file_status) tells whether a file exists but is neither a regular
// file, a directory nor a symlink (e.g. a FIFO, socket or device).
#include <filesystem>
#include <iostream>

int main()
{
    using std::filesystem::file_status;
    using std::filesystem::file_type;

    std::cout << "regular file: " << std::filesystem::is_other(file_status(file_type::regular)) << '\n';
    std::cout << "directory:    " << std::filesystem::is_other(file_status(file_type::directory)) << '\n';
    std::cout << "fifo:         " << std::filesystem::is_other(file_status(file_type::fifo)) << '\n';
    std::cout << "not_found:    " << std::filesystem::is_other(file_status(file_type::not_found)) << '\n';
}
