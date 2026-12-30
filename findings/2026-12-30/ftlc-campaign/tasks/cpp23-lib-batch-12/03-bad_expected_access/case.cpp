// feature: std::bad_expected_access (P0323R12, C++23)
// page: utility/expected/bad_expected_access (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/expected/bad_expected_access.html)
// ISO: [expected.bad] 22.8.x
// why: expected::value() 在对象持有 unexpected 时以异常报告；普通 E 经
//      bad_expected_access<E> 携带错误值，void 的 E 经公共基类 bad_expected_access<void>。
// case: 典型用法（value() 抛异常被 bad_expected_access<E>/<void>/std::exception& 三种捕获）
//       + 边界（直接构造、what() 非空、error() 引用语义、E 为不同类型）
#include <expected>
#include <cstdio>
#include <exception>
#include <string>
#include <utility>

int main() {
    std::expected<int, int> ex = std::unexpected(7);

    // (1) 捕获为 bad_expected_access<int>，检查 error() 与 what()
    int caught_e = 0; bool base_ok = false; bool what_nonnull = false;
    try {
        (void)ex.value();
    } catch (const std::bad_expected_access<int>& e) {
        caught_e = e.error();
        what_nonnull = (e.what() != nullptr);
    } catch (...) { caught_e = -1; }
    std::printf("caught_e=%d\n", caught_e);

    // (2) 捕获为公共基类 bad_expected_access<void>（应能接住所有具体化）
    try {
        (void)ex.value();
    } catch (const std::bad_expected_access<void>&) {
        base_ok = true;
    } catch (...) { base_ok = false; }

    // (3) 捕获为 std::exception&
    bool exc_ok = false;
    try {
        (void)ex.value();
    } catch (const std::exception&) { exc_ok = true; }
    catch (...) { exc_ok = false; }

    // (4) 边界: 直接构造 bad_expected_access<std::string> 并读 error()
    std::bad_expected_access<std::string> bea(std::string("boom"));
    bool direct_ok = (bea.error() == "boom") && (bea.what() != nullptr);

    // (5) 边界: expected<void,E>::value() 同样抛 bad_expected_access<E>
    std::expected<void, std::string> ve = std::unexpected(std::string("ve"));
    bool void_ok = false;
    try { ve.value(); }
    catch (const std::bad_expected_access<std::string>& e) { void_ok = (e.error() == "ve"); }

    std::printf("base=%d exc=%d what=%d direct=%d void=%d\n",
                (int)base_ok, (int)exc_ok, (int)what_nonnull, (int)direct_ok, (int)void_ok);
    return 0;
}
