#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <type_traits>

struct S1 { char a; };
struct S2 { short a; };
struct S3 { char a[3]; };
struct S4 { int a; };
struct S5 { char a[5]; };
struct S6 { char a[6]; };
struct S8 { long long a; };
struct S12 { int a, b, c; };
struct S16 { long long a, b; };
struct S16a { int a[4]; };
struct S24 { long long a, b, c; };
struct S32 { long long a, b, c, d; };
struct alignas(16) A16 { char a[16]; };
struct alignas(32) A32 { char a[32]; };
struct Packed { char a; int b; } __attribute__((packed));
struct WithFloat { float x; };
struct WithDouble { double x; };
struct WithPtr { void* p; };

static std::string g_out;
static void probe(const char* name, const char* extra = "")
{
    (void)name; (void)extra;
}

template <class T>
void row(const char* name)
{
    alignas(std::atomic_ref<T>::required_alignment > alignof(T) ? std::atomic_ref<T>::required_alignment : alignof(T)) unsigned char buf[sizeof(T)] = {};
    T* p = reinterpret_cast<T*>(buf);
    std::atomic_ref<T> r(*p);
    std::printf("%-24s size=%2zu align=%2zu req_align=%2zu always_lock_free=%d is_lock_free=%d atomic_always=%d\n",
        name, sizeof(T), alignof(T),
        std::atomic_ref<T>::required_alignment,
        (int)std::atomic_ref<T>::is_always_lock_free,
        (int)r.is_lock_free(),
        (int)std::atomic<T>::is_always_lock_free);
}

#define ROW(T) row<T>(#T)

int main()
{
    ROW(bool);
    ROW(char);
    ROW(signed char);
    ROW(unsigned char);
    ROW(wchar_t);
    ROW(char16_t);
    ROW(char32_t);
    ROW(short);
    ROW(unsigned short);
    ROW(int);
    ROW(unsigned int);
    ROW(long);
    ROW(unsigned long);
    ROW(long long);
    ROW(unsigned long long);
    ROW(float);
    ROW(double);
    ROW(long double);
    ROW(void*);
    ROW(int*);
    ROW(S1); ROW(S2); ROW(S3); ROW(S4); ROW(S5); ROW(S6); ROW(S8);
    ROW(S12); ROW(S16); ROW(S16a); ROW(S24); ROW(S32);
    ROW(A16); ROW(A32); ROW(Packed);
    ROW(WithFloat); ROW(WithDouble); ROW(WithPtr);
    return 0;
}
