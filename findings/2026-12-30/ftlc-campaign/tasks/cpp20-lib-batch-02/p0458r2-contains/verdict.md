# p0458r2-contains — 支持

**feature**：contains() member function of associative containers · **paper**：P0458R2
- **规范/为什么引入**：cppreference `container/associative_containers` + P0458R2: `contains(key)` on map/set/unordered_* returns bool (clearer than `count()!=0`).
- **用例**：`case.cpp`: contains() on map/set/unordered_map/unordered_set/multimap plus transparent `std::less<>` lookup with a string key on map<string,int,less<>>.
- **实测**：three-way identical: cc=0, run_rc=0, md5 4667fb41f4f094d5e23f7f3a2e2a1dec.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
