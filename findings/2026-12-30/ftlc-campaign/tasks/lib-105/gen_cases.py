# -*- coding: utf-8 -*-
# auto-assembled by wave3 seg1 (lib-101..112): page rows from pages.tsv, code from harvest/manual
STD = 'C++26'
CASES = [
    ('execution-then', 'std::execution::then', 'P2300R10', 'execution/then', '', '#include <execution>\n#include <cstdio>\nint main(){ auto s = std::execution::then(std::execution::just(1), [](int x){ return x + 1; }); (void)s; printf("ok\\n"); }'),
    ('execution-upon-error', 'std::execution::upon_error', 'P2300R10 (C++26)', 'execution/upon error', '', '#include <execution>\nint main(){ auto s = std::execution::upon_error(std::execution::just_error(1), [](int e){ return e+1; }); (void)s; }'),
    ('execution-upon-stopped', 'std::execution::upon_stopped', 'P2300R10 (C++26)', 'execution/upon stopped', '', '#include <execution>\nint main(){ auto s = std::execution::upon_stopped(std::execution::just(1), []{ return 2; }); (void)s; }'),
    ('execution-when-all', 'std::execution::when_all', 'P2300R10 (C++26)', 'execution/when all', '', '#include <execution>\nint main(){ auto s = std::execution::when_all(std::execution::just(1), std::execution::just(2)); (void)s; }'),
    ('filesystem-path-formatter', 'std::formatter<std::filesystem::path>', 'P2845R8', 'filesystem/path/formatter', '', '#include <filesystem>\n#include <format>\n#include <cstdio>\nint main(){ auto s = std::format("{}", std::filesystem::path("/tmp/a.txt"));\n  printf("[%s]\\n", s.c_str()); }'),
    ('filesystem-path-formatter-v2', 'std::formatter<std::filesystem::path>', 'P2845R8', 'filesystem/path/formatter', '', '#include <filesystem>\n#include <format>\n#include <cstdio>\nint main(){ auto s = std::format("{}", std::filesystem::path("/tmp/a.txt"));\n  printf("[%s]\\n", s.c_str()); }'),
    ('filesystem-path-hash', 'std::hash<std::filesystem::path>', 'N/A (C++17)', 'filesystem/path/hash', '', '#include <filesystem>\n#include <cstdio>\nint main(){ std::filesystem::path p("x/y");\n  std::hash<std::filesystem::path> h;\n  printf("%d\\n", (int)(h(p) == h(p))); }'),
    ('header-cerrno', '<cerrno> header', 'N/A (C header)', 'header/cerrno', '', '#include <cerrno>\n#include <cstdio>\nint main(){ errno = 0; printf("%d\\n", (int)errno); }'),
    ('header-complex', '<complex> header', 'N/A', 'header/complex', '', '#include <complex>\n#include <cstdio>\nint main(){ std::complex<double> z(1,2); z *= 2.0; printf("%.1f %.1f\\n", z.real(), z.imag()); }'),
    ('header-debugging', '<debugging> header', 'P2546R5', 'header/debugging', '', '#include <debugging>\n#include <cstdio>\nint main(){ std::is_debugger_present(); printf("ok\\n"); }'),
    ('header-forward-list', '<forward_list>', 'N3337 23.3.4', 'header/forward list', '', '#include <forward_list>\n#include <cstdio>\nint main() {\n    std::forward_list<int> f; f.push_front(1); f.push_front(2); f.push_front(3);\n    int n = 0; for (std::forward_list<int>::iterator i = f.begin(); i != f.end(); ++i) ++n;\n    printf("%d %d\\n", n, f.front());\n    return 0;\n}\n'),
    ('header-future', '<future> header', 'N/A (C++11 header)', 'header/future', '', '#include <future>\n#include <cstdio>\nint main(){ std::promise<int> p; auto f = p.get_future(); p.set_value(7);\n  printf("%d\\n", f.get()); }'),
    ('header-hazard-pointer', 'Standard library header <hazard_pointer>', 'P2530R3 (C++26)', 'header/hazard pointer', '', '#include <hazard_pointer>\nint main(){ auto& hp = std::hazard_pointer::make(); (void)hp; }'),
    ('header-inplace-vector', 'Standard library header <inplace_vector>', 'P0843R14 (C++26)', 'header/inplace vector', '', '#include <inplace_vector>\n#include <cstdio>\nint main(){ std::inplace_vector<int, 4> v; v.push_back(3); std::printf("%zu %d\\n", v.size(), v[0]); }'),
    ('header-linalg', '<linalg> header', 'P1673R13', 'header/linalg', '', '#include <linalg>\n#include <cstdio>\nint main(){ printf("ok\\n"); }'),
    ('header-mutex', '<mutex> header', 'N/A (C++11 header)', 'header/mutex', '', '#include <mutex>\n#include <cstdio>\nint main(){ std::mutex m; std::lock_guard<std::mutex> g(m); printf("ok\\n"); }'),
    ('header-random', '<random> header (C++26 additions)', 'P2075R6 etc.', 'header/random', '', '#include <random>\n#include <cstdio>\nint main(){ std::mt19937 g(1); printf("%u\\n", g()); }'),
    ('header-rcu', '<rcu> header', 'P2545R4', 'header/rcu', '', '#include <rcu>\n#include <cstdio>\nint main(){ printf("ok\\n"); }'),
    ('header-regex', '<regex> header', 'N/A (C++11 header)', 'header/regex', '', '#include <regex>\n#include <cstdio>\nint main(){ std::regex re("a+"); printf("%d\\n", (int)std::regex_match(std::string("aaa"), re)); }'),
    ('header-simd', '<simd> header', 'P1928R15', 'header/simd', '', '#include <simd>\n#include <cstdio>\nint main(){ printf("ok\\n"); }'),
]
