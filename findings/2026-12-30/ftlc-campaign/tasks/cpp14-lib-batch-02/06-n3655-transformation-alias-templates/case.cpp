#include <type_traits>
#include <cstdio>


static void chk(const char* name, bool v) { std::printf("%s=%d ", name, int(v)); }

int main() {
    typedef const volatile int CVI;

    chk("rc",  std::is_same<std::remove_const_t<const int>, int>::value);
    chk("rv",  std::is_same<std::remove_volatile_t<volatile int>, int>::value);
    chk("rcv", std::is_same<std::remove_cv_t<CVI>, int>::value);
    chk("ac",  std::is_same<std::add_const_t<int>, const int>::value);
    chk("av",  std::is_same<std::add_volatile_t<int>, volatile int>::value);
    chk("acv", std::is_same<std::add_cv_t<int>, const volatile int>::value);
    chk("rr",  std::is_same<std::remove_reference_t<int&>, int>::value);
    chk("rrc", std::is_same<std::remove_reference_t<const int&&>, const int>::value);
    chk("alr", std::is_same<std::add_lvalue_reference_t<int>, int&>::value);
    chk("arr", std::is_same<std::add_rvalue_reference_t<int&&>, int&&>::value);
    chk("ms",  std::is_same<std::make_signed_t<unsigned>, int>::value);
    chk("mu",  std::is_same<std::make_unsigned_t<int>, unsigned>::value);
    chk("re",  std::is_same<std::remove_extent_t<int[3]>, int>::value);
    chk("rae", std::is_same<std::remove_all_extents_t<int[3][4]>, int>::value);
    chk("alr_void", std::is_same<std::add_lvalue_reference_t<void>, void>::value);
    std::printf("\n");

    // alias templates usable in template template / partial specialization positions
    static_assert(std::is_same<std::remove_cv_t<const int>, int>::value, "alias in constant expression");
    return 0;
}
