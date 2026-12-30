// [[deprecated]] feature-test macro via __has_cpp_attribute (C++14 value 201309).
#if defined(__has_cpp_attribute)
#if __has_cpp_attribute(deprecated) >= 201309
#define OK 1
#else
#define OK 0
#endif
#else
#define OK 0
#endif
int main() { return OK ? 0 : 1; }
