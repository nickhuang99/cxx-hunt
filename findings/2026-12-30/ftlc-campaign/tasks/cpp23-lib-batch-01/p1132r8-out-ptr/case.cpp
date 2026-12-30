// P1132R8 std::out_ptr() / std::inout_ptr()
#include <memory>
#include <cstdio>
static void make_raw(int** out) { *out = new int(42); }
static void reset_raw(int** io) { delete *io; *io = new int(7); }
int main() {
    std::unique_ptr<int> up;
    make_raw(std::out_ptr(up));
    std::printf("%d\n", *up);
    reset_raw(std::inout_ptr(up));
    std::printf("%d\n", *up);
    // shared_ptr requires an explicit deleter (P1132R8: out_ptr(shared_ptr, d))
    std::shared_ptr<int> sp;
    make_raw(std::out_ptr(sp, std::default_delete<int>{}));
    std::printf("%d %ld\n", *sp, sp.use_count());
    int* raw = nullptr;
    make_raw(std::out_ptr(raw));
    std::printf("%d\n", raw ? *raw : -1);
    delete raw;
}
