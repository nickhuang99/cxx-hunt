#include <cstdio>
int main() {
#ifdef __cpp_lib_text_encoding
    std::printf("text_encoding=defined\n");
#else
    std::printf("text_encoding=missing\n");
#endif
    return 0;
}
