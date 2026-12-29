# GCC 14.4.0 纯 bootstrap 结果（nick 2026-12-29 令，/mnt/sda2 新树）

## 命令（原样）
```
cd /mnt/sda2/clangdev/gccdev-bootstrap/build/gcc-14.4.0 && make -j3
```
- configure：06:02:54 rc=0（见 pure-bootstrap-plan-gcc-clang.md；无 --disable-bootstrap → 默认 --enable-bootstrap）
- 构建：06:03:00 → 08:33:17（**2h30m17s**），BUILD_RC=0，日志 /mnt/sda2/clangdev/gccdev-bootstrap/log/gcc-14.4.0-build.log（17589 行）
- stage1→stage2→stage3 全过；`stage_current` = stage3、`stage_final` = stage3；prev-gcc 已生成
- **Comparing stages 2 and 3 → Comparison successful.**（log 行 18284-18285）
- install：09:46:21 → 09:46:49 rc=0，prefix /mnt/sda2/clangdev/gccdev-bootstrap/install/gcc-14.4.0，**g++ (GCC) 14.4.0**
- 冒烟：`int main(){return 42;}` → rc=42（真实运行 OK）
- 唯一 ignored error：`x86_64-pc-linux-gnu/bits/largefile-config.h Error 1 (ignored)`（libstdc++ 配置脚本 expect，官方惯例，非失败）

## 正在跑
- `make -j3 -k check`（unit gopi-pure-gcc144-check，MainPID 1735257，09:4x 起）；日志 /mnt/sda2/clangdev/gccdev-bootstrap/log/gcc-14.4.0-check.log；三份 .sum（gcc/g++/libstdc++）完成后按 FAIL 数分类。
