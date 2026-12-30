# p1209r0-erase-erase_if — Consistent container erasure (P1209R0 + P1115R3)

**判定：支持**

- **规范**：cppreference `container/vector/erase` (free function `std::erase`/`std::erase_if`)、`container/forward_list/erase`；ISO `[container.erasure]`；P1209R0（std::erase/erase_if 自由函数）+ P1115R3（forward_list/std::forward_list 的 erase 补充）。
- **为什么引入**：不同容器删除元素写法各异（remove/erase idiom、map 要 key 迭代），统一为 `std::erase(c, v)` / `std::erase_if(c, pred)` 并返回删除个数。
- **正例**：case.cpp：vector(erase+erase_if)、deque、list、forward_list（P1115R3）、string、map/set/unordered_map(erase_if) 八种容器；三方 cc=0 run_rc=0，stdout md5 0708c851929aff49656c40a09b1eb489 一致（`vec n=3 size=3 vec_ei=3 size=3 deque=2 list=2 fl=2 str=4 s=aacc map=2 size=1 set=2 um=1`）。
- **边界/负例**：const 容器调用 std::erase 的探针（n01.cpp）三方同拒 cc=1（p1209 约束 non-const）。
- **FTM**：`__cpp_lib_erase_if` 三方同为 202002L。
- **结论**：支持。
