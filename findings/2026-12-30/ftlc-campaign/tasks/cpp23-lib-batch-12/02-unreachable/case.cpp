// feature: std::unreachable() (P0627R6, C++23)
// page: utility/unreachable (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/unreachable.html)
// ISO: [utility.syn] 22.2.1  — [[noreturn]] constexpr void unreachable(); (C++23 为 [[noreturn]] void unreachable();)
// why: 替换各编译器的 __builtin_unreachable/__assume，让「不可达分支」在标准层面可表达，
//      配合 [[noreturn]] 让优化器消除死分支并在调试构建里 trap。
// case: 典型用法（switch 全枚举 + default: std::unreachable()）
//       + 边界（仅未被调用的不可达分支走 unreachable；检查函数类型/地址可取）
#include <utility>
#include <cstdint>
#include <cstdio>

enum class Kind : int { a = 0, b = 1, c = 2 };

// [[noreturn]] 函数体内调用 unreachable —— 编译期需接受
[[noreturn]] void die() { std::unreachable(); }

int dispatch(Kind k) {
    switch (k) {
        case Kind::a: return 10;
        case Kind::b: return 20;
        case Kind::c: return 30;
    }
    // 合法但不可达：只有枚举不在上述三个值时才走到（不会发生）
    std::unreachable();
}

int main() {
    // 只走可达分支；不可达分支不得被求值（UB/trap）
    int sum = dispatch(Kind::a) + dispatch(Kind::b) + dispatch(Kind::c);
    // 边界: 函数指针可取（[[noreturn]] 是属性，不影响地址）
    void (*fp)() = &std::unreachable;
    bool has_fn = (fp != nullptr);
    // 边界: 不可达路径的调用存在于死分支（运行时条件恒假，不执行）
    bool flag = false;
    if (flag) { die(); }
    std::printf("sum=%d fn=%d\n", sum, (int)has_fn);
    return 0;
}
