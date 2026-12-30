// P0258R2 — std::has_unique_object_representations (C++17)
#include <type_traits>
#include <cstdio>
#include <cstdint>
#include <string>

struct Empty {};
struct S2 { int a; int b; };
struct Padded { char c; int i; };          // padding -> not unique
struct Float { float f; };                 // float may have distinct representations of 0
struct WithNSDMI { int a = 1; };           // C++14 NSDMI: not unique in C++17 (until C++20? see note)
enum Unscoped { A, B };
enum class Scoped : int { X };
struct Arr { int a[2]; };

template <typename T>
void show(const char* name) {
    std::printf("%s %d\n", name, (int)std::has_unique_object_representations<T>::value);
}

int main() {
    static_assert(std::has_unique_object_representations<int>::value, "int");
    static_assert(!std::has_unique_object_representations<float>::value, "float no");
    static_assert(!std::has_unique_object_representations<double>::value, "double no");
    static_assert(std::has_unique_object_representations<unsigned char>::value, "uchar");
    static_assert(!std::has_unique_object_representations<int&>::value, "reference no");
    static_assert(std::has_unique_object_representations<void*>::value == std::is_pointer<void*>::value, "");

    show<bool>("bool");
    show<int>("int");
    show<char>("char");
    show<float>("float");
    show<double>("double");
    show<Empty>("Empty");
    show<S2>("S2");
    show<Padded>("Padded");
    show<Float>("Float");
    show<WithNSDMI>("WithNSDMI");
    show<Unscoped>("Unscoped");
    show<Scoped>("Scoped");
    show<Arr>("Arr");
    show<std::string>("string");
    show<void>("void");
    show<int&>("int&");
    show<int&&>("int&&");
    // array of unique types is unique
    static_assert(std::has_unique_object_representations<int[3]>::value, "int[3]");
    // const-qualified type has same answer
    static_assert(std::has_unique_object_representations<const int>::value, "const int");
    return 0;
}
