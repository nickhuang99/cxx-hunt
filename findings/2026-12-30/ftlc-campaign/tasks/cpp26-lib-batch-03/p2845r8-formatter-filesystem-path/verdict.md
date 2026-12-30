# p2845r8-formatter-filesystem-path — std::formatter<std::filesystem::path>

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path.html (formatting); ISO [fs.path.formatter]
- **为什么引入**：path gets a formatter so std::format/print can print paths, with {:?} giving the escaped-quoted debug form.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: format("{}", path) -> /a/b/"q"\x.txt and {:?} -> "/a/b/\"q\"\\x.txt", size 14. gcc=0 ftlc=0 identical md5 356e381e89a9b2cec68e8381530202c5; clang23-libstdc++11 cc=1 (no <format>), clang16h cc=0 identical.
- **备注**：gcc==ftlc==clang16h identical. __cpp_lib_format_path missing ftlc vs 202403L gcc → known #701.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
