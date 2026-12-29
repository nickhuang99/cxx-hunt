# [[nodiscard]] attribute — P0189R1 — 判定：支持

- feature: `[[nodiscard]] attribute`  paper: P0189R1
- 依据文档: cppreference `language/attributes/nodiscard.html`；ISO `[dcl.attr.nodiscard]`（`/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.nodiscard.html`：可加在函数 / lambda / class / enum 声明上，丢弃返回值时"encouraged to issue a warning"）
- 为什么引入: 对返回值有意义（错误码、句柄）的函数，调用方丢弃返回值时给出诊断而不改变合法性。

## 用例
`[[nodiscard]] int compute(int)`、`struct [[nodiscard]] Handle`、`[[nodiscard]] Handle make_handle(int)`；对使用/显式 `(void)` 丢弃/裸丢弃三种调用各一次。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `592c6199fa2ebcc66bed3e63148a035d`（输出 `12 7`）。
裸丢弃 `compute(2);` 时 ftlc 输出 `warning: ignoring return value of 'compute', declared with attribute 'nodiscard' [-Wunused-result]`，与 gcc/clang 同为警告不报错 → **支持**。
另测: `struct [[nodiscard]] S{...}` 构造函数返回值丢弃时 ftlc 也发 `warning: ... [-Wunused-result]`；`enum class [[nodiscard]] E` 也可用。`[[nodiscard]]` 写在语句上 clang 拒、gcc 与 ftlc 都收（gcc≠clang，不计入 ftlc 候选）。
