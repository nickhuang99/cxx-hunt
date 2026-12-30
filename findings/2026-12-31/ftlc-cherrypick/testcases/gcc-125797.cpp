#include <meta>
#include <concepts>

template<typename F>
requires (std::invocable<F &, const int &>)
constexpr void caller(F f, const int x) {
    f(x);
}

int main(int argc, char **) {
    caller([](auto) {
        (void) display_string_of(std::meta::current_function());
    }, argc);
}
