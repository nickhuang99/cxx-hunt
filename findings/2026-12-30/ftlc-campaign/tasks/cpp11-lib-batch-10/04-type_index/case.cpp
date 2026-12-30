// type_index (C++11, <typeindex>) — cppreference: cpp/types/type_index
// 引入动机：type_info 不可拷贝且比较语义有限，type_index 把它包装成可用作关联容器键的值类型。
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <map>
#include <string>
#include <cstdio>
#include <functional>

struct A { virtual ~A() {} };
struct B : A {};
struct C : A {};

int main() {
    std::unordered_map<std::type_index, std::string> names;
    names[std::type_index(typeid(int))] = "int";
    names[std::type_index(typeid(double))] = "double";
    names[std::type_index(typeid(A))] = "A";
    names[std::type_index(typeid(B))] = "B";
    names[std::type_index(typeid(C))] = "C";
    std::printf("size=%d\n", (int)names.size());
    std::printf("find_int=%s\n", names[std::type_index(typeid(int))].c_str());
    std::printf("find_double=%s\n", names[std::type_index(typeid(double))].c_str());
    // 多态对象取动态类型
    A *pa = new B;
    std::printf("dyn=%s\n", names[std::type_index(typeid(*pa))].c_str());
    delete pa;
    // 比较运算符
    std::type_index ti(typeid(int)), td(typeid(double));
    std::printf("cmp %d %d %d %d\n", ti == td, ti != td, (int)(ti < td) + (int)(td < ti), ti == std::type_index(typeid(int)));
    // type_index 可拷贝、可赋值
    std::type_index copy = ti; copy = td;
    std::printf("copy %d\n", copy == td);
    // hash_code、name 非空（name 内容实现定义，只判非空）
    std::printf("hash_nonzero %d\n", (ti.hash_code() != 0 || td.hash_code() != 0) ? 1 : 0);
    std::printf("name_nonempty %d\n", std::string(ti.name()).empty() ? 0 : 1);
    // std::hash<type_index> + std::map (operator<)
    std::hash<std::type_index> h; std::printf("hash_eq %d\n", h(ti) == h(std::type_index(typeid(int))) ? 1 : 0);
    std::map<std::type_index, int> ordered;
    ordered[ti] = 1; ordered[td] = 2;
    std::printf("ordered %d %d\n", (int)ordered.size(), ordered[std::type_index(typeid(double))]);
    return 0;
}
