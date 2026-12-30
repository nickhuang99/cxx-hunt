// probe (08-file-type): sizeof(file_type) — the library synopsis [fs.enum.file.type] does not fix the
// underlying type (cppreference: enum class file_type { none = /* unspecified */, ... }).
// libstdc++ declares `enum class file_type : signed char` (sizeof 1); a scoped enum without fixed
// underlying type is int (sizeof 4). Recorded, NOT a DIFF: implementation freedom.
#include <filesystem>
#include <cstdio>
int main(){
  std::printf("sizeof_file_type=%d\n", (int)sizeof(std::filesystem::file_type));
  std::printf("sizeof_perms=%d sizeof_copy_options=%d sizeof_perm_options=%d sizeof_directory_options=%d\n",
              (int)sizeof(std::filesystem::perms), (int)sizeof(std::filesystem::copy_options),
              (int)sizeof(std::filesystem::perm_options), (int)sizeof(std::filesystem::directory_options));
  return 0;
}
