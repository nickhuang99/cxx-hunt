// N3778 — Sized deallocation (C++14): operator delete(void*, std::size_t)
// and operator delete[](void*, std::size_t) are preferred (usual deallocation
// functions) when deleting objects of a class that declares them, and the size
// passed is the size of the object being deleted.
#include <cstdio>
#include <cstddef>
#include <cstdlib>
#include <new>

struct Sized {
    int a, b, c;
    static int last_size; static int calls; static int array_calls; static int array_size;
    static void* operator new(std::size_t n) { void* p = std::malloc(n); if (!p) throw std::bad_alloc(); return p; }
    static void operator delete(void* p, std::size_t n) { ++calls; last_size = (int)n; std::free(p); }
    static void* operator new[](std::size_t n) { void* p = std::malloc(n); if (!p) throw std::bad_alloc(); return p; }
    static void operator delete[](void* p, std::size_t n) { ++array_calls; array_size = (int)n; std::free(p); }
};
int Sized::last_size = 0; int Sized::calls = 0; int Sized::array_calls = 0; int Sized::array_size = 0;

int main() {
    Sized* p = new Sized; delete p;
    int c1 = Sized::calls, s1 = Sized::last_size;
    Sized* a = new Sized[3]; delete[] a;
    int c2 = Sized::array_calls, s2 = Sized::array_size;
    std::printf("sizeof=%zu calls=%d last=%d acalls=%d asize=%d\n",
                sizeof(Sized), c1, s1, c2, s2);
    return 0;
}
