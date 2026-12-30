// std::any (P0220R1) — C++17: 类型擦除、bad_any_cast、空/指针形式、reset/swap/emplace。
#include <any>
#include <string>
#include <cstdio>
#include <utility>
#include <type_traits>
#include <vector>

int main() {
    std::any a;
    std::printf("empty=%d\n", (int)!a.has_value());
    a = 42;
    std::printf("v=%d\n", std::any_cast<int>(a));
    std::printf("type==typeid(int)=%d\n", (int)(a.type() == typeid(int)));
    try {
        (void)std::any_cast<std::string>(a);   // 类型不匹配 -> bad_any_cast
        std::printf("no-throw\n");
    } catch (const std::bad_any_cast&) {
        std::printf("bad_any_cast\n");
    }
    // 指针形式: 类型不匹配返回 nullptr
    std::printf("ptr_ok=%d ptr_null=%d\n",
                (int)(std::any_cast<int>(&a) != nullptr),
                (int)(std::any_cast<double>(&a) == nullptr));
    std::any b = std::string("abc");
    std::printf("b_size=%zu\n", std::any_cast<std::string&>(b).size());
    a.swap(b);
    std::printf("after_swap a_is_string=%d b_is_int=%d\n",
                (int)(a.type() == typeid(std::string)),
                (int)(b.type() == typeid(int)));
    a.reset();
    std::printf("after_reset=%d\n", (int)a.has_value());
    // emplace / in_place_type
    std::any v(std::in_place_type<std::vector<int>>, {1,2,3});
    std::printf("vec_size=%zu\n", std::any_cast<std::vector<int>&>(v).size());
    auto& vec = v.emplace<std::vector<int>>(5, 7);
    std::printf("vec2_size=%zu v0=%d\n", vec.size(), vec[0]);
    // 拷贝: 深层拷贝
    std::any c = v;
    std::printf("copy_type_same=%d\n", (int)(c.type() == v.type()));
    // 空 any 的 any_cast 指针为 nullptr
    std::any empty;
    std::printf("null_any_ptr=%d\n", (int)(std::any_cast<int>(&empty) == nullptr));
    // 大对象 (堆分配) 也正确
    std::any big = std::string(200, 'x');
    std::printf("big_len=%zu\n", std::any_cast<std::string&>(big).size());
    return 0;
}
