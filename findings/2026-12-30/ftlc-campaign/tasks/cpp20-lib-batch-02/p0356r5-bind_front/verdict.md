# p0356r5-bind_front — 支持

**feature**：std::bind_front() · **paper**：P0356R5
- **规范/为什么引入**：cppreference `utility/functional/bind_front.html` + P0356R5: `bind_front(f, args...)` binds leading arguments, forwarding the rest at call time (replaces bind with placeholders).
- **用例**：`case.cpp`: bind_front free function with 1 and 2 bound args, member function pointer + object, std::ref-bound reference arg, lambda + string.
- **实测**：three-way identical: cc=0, run_rc=0, md5 a14f211274084251737dbab691dc9bf0.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
