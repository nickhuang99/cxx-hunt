// 对照：走真实 libstdc++ 头文件，验证每个编译器的标准库路径是否配置正确。
// 这条红 = 该编译器根本看不到 <variant>，不是缺陷 —— 必须在 recipe 里记。
#include <variant>
#include <cstddef>
#include <type_traits>
int main() { std::variant<int, long> v{1}; return std::get<0>(v); }
