template <typename T>
void foo (T t) {
        auto g = [](int i) { return i * 2; };
        auto lambda = [&](auto x) -> int requires (sizeof(g(0)) > 0) { return 0;};
        lambda(42);
}	

int main()
{
  foo (1);
}
