// minimal repro: 已删除函数在 static_assert 内的 decltype(...) 未求值操作数中被调用
// gcc/clang 正确诊断为 use of deleted function；ftlc 内部吞掉错误并接受该 ill-formed 程序。
// 与具体库无关：任何 `= delete` 的函数都复现 (std::as_const(const T&&) 只是其中一个实例)。
void f(int) = delete;
static_assert(sizeof(decltype(f(0))) == 1, "il-formed; never reached");
int main() { return 0; }
