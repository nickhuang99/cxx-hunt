#include <type_traits>
#include <cstddef>
#include <cstdio>

struct NullLike {};
struct Conv {
    operator std::nullptr_t() const { return nullptr; }
};

int main() {
    std::printf("nullptr=%d const_nullptr=%d cv=%d ptr=%d int0=%d int=0 %d arr=%d "
                "fn=%d member=%d void_t=%d func=%d conv=%d\n",
        int(std::is_null_pointer<decltype(nullptr)>::value),
        int(std::is_null_pointer<const std::nullptr_t>::value),
        int(std::is_null_pointer<volatile std::nullptr_t>::value),
        int(std::is_null_pointer<int*>::value),
        int(std::is_null_pointer<std::nullptr_t>::value),
        int(std::is_null_pointer<int>::value),
        int(std::is_null_pointer<int[3]>::value),
        int(std::is_null_pointer<void(*)()>::value),
        int(std::is_null_pointer<int NullLike::*>::value),
        int(std::is_null_pointer<void>::value),
        int(std::is_null_pointer<int()>::value),
        int(std::is_null_pointer<Conv>::value));
    // LWG2247: is_null_pointer<T> == is_same<remove_cv_t<T>, nullptr_t>
    static_assert(std::is_null_pointer<std::nullptr_t>::value, "nullptr_t is null pointer type");
    static_assert(std::is_null_pointer<const std::nullptr_t>::value, "cv-qualified too");
    static_assert(!std::is_null_pointer<int*>::value, "int* is not std::nullptr_t");
    static_assert(!std::is_null_pointer<void*>::value, "void* is not std::nullptr_t");
#ifdef __cpp_lib_is_null_pointer
    std::printf("ftm=%ldL\n", (long)__cpp_lib_is_null_pointer);
#else
    std::printf("ftm=absent\n");
#endif
    return 0;
}
