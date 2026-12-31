#include <filesystem>
#include <type_traits>
static_assert(std::is_nothrow_copy_constructible<std::filesystem::filesystem_error>::value,
              "filesystem_error copy ctor must be noexcept");
int main(){ return 0; }
