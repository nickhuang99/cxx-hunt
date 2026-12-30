# -*- coding: utf-8 -*-
"""probes / repro_min for the DIFF faces (run separately, -std=c++11 -O0)."""
P = {}
P['container/utility tuple get by type (C++14)'] = '''
#include <tuple>
#include <cstdio>
int main() {
    std::tuple<int, double> t(1, 2.5);
    double d = std::get<double>(t);   // std::get<T> is C++14 (N3421)
    std::printf("%.1f\\n", d);
    return 0;
}
'''
P['container/utility pair get by type (C++14)'] = '''
#include <utility>
#include <cstdio>
int main() {
    std::pair<int, double> p(1, 2.5);
    double d = std::get<double>(p);   // std::get<T>(pair) is C++14 (N3421)
    std::printf("%.1f\\n", d);
    return 0;
}
'''
P['io string_view in c++11'] = '''
#include <string_view>
#include <cstdio>
int main() {
    std::string_view v("abc");          // <string_view> is C++17 (P0254R2)
    std::printf("%zu\\n", v.size());
    return 0;
}
'''
P['thread shared_mutex in c++11'] = '''
#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;                // <shared_mutex> is C++17 (P0152R1)
    m.lock(); m.unlock();
    std::printf("ok\\n");
    return 0;
}
'''
P['thread scoped_lock in c++11'] = '''
#include <mutex>
#include <cstdio>
int main() {
    std::mutex a, b;
    std::scoped_lock lk(a, b);          // std::scoped_lock is C++17 (P0156R2)
    std::printf("ok\\n");
    return 0;
}
'''
P['thread uses_allocator packaged_task'] = '''
#include <future>
#include <memory>
#include <cstdio>
int main() {
    std::printf("alloc=%d nonalloc=%d\\n",
        (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int> >::value,
        (int)std::uses_allocator<std::packaged_task<int()>, int>::value);
    return 0;
}
'''
