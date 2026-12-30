# p1164r1-create-directory-dr — DR17: Make std::create_directory() intuitive (P1164R1)

**判定：支持**

- **规范**：cppreference `filesystem/create_directory.html`；ISO `[fs.op.create.directory]`；P1164R1（C++17 DR，C++20 语义）。
- **为什么引入**：旧行为下 `create_directory` 对已存在目录返回 false 但 **不设 error_code**，对已存在文件却会报 error；P1164R1 统一为「已存在目录 → false 且 ec 清空；存在非目录 → false 且 ec 设置（EEXIST/EINVAL）」。
- **正例**：case.cpp：创建目录 → true；对已存在目录再 create_directory(ec) → false 且 `!ec`；对已存在文件 create_directory(ec2) → false 且 `bool(ec2)==true`；create_directories 已存在目录 → false 且 ec 清空；三方 cc=0 run_rc=0，stdout md5 d7e5b38f6959e27d484a5b9cd705d998 一致（`made=1 again=0 ec_clear=1 onfile=0 ec2_set=1 dirs=0 ec3_clear=1`）。
- **边界/负例**：已存在目录不再设 ec（P1164R1 的核心）；已存在文件设 ec。
- **FTM**：无独立宏。
- **结论**：支持。
