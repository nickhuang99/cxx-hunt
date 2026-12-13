template <class... Fns>
struct var_fun_test;
template <class... Ret, class... Arg, bool... Noexcept>
struct var_fun_test<Ret(Arg) noexcept(Noexcept)...> {};
int main() { auto c = var_fun_test<void(int), void(int) noexcept>(); }
