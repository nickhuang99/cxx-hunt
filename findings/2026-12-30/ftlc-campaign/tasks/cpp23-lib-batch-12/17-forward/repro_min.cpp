// repro_min — ftlc std::forward<const int&> 丢失引用（返回 const int 而非 const int&）
#include <utility>
#include <type_traits>
int main() {
    const int ci = 5;
    static_assert(std::is_same_v<decltype(std::forward<const int&>(ci)), const int&>);
}
