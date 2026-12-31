// conversion_plus_call_constexpr.cpp
int main() {
    auto a = []consteval{return 3;};
    constexpr auto b = (+a)();
}
