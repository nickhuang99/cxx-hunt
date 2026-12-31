#include <type_traits>
#include <cstdio>
template <class T> struct Always : std::true_type {};
template <class T> struct Never : std::false_type {};
int main() {
    std::printf("t=%d f=%d short=%d\n",
        (int)std::conjunction<std::true_type, std::true_type>::value,
        (int)std::conjunction<std::true_type, std::false_type>::value,
        (int)std::conjunction<Never<int>, std::true_type>::value);
    return 0;
}
