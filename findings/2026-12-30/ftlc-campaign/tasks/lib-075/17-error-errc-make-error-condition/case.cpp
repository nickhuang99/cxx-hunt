#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::make_error_condition(std::errc::no_such_file_or_directory);
    std::printf("v=%d msg_nonempty=%d\n", ec.value(), (int)!ec.message().empty());
    return 0;
}
