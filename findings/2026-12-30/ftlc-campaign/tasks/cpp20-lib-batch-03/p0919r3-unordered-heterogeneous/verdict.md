# p0919r3-unordered-heterogeneous — Heterogeneous lookup for unordered associative containers (P0919R3 + P1690R1)

**判定：支持**

- **规范**：cppreference `container/unordered_map/find.html`、`container/unordered_set/contains.html`、`operator==`；ISO `[unord.req]`；P0919R3（透明 hash/eq 异构 find/count/equal_range）+ P1690R1（unordered 的异构 contains）。
- **为什么引入**：有透明 Hash/KeyEqual（`is_transparent`）时，可直接用 `string_view`/`const char*` 查找 `unordered_map<string,...>`，避免临时 string 分配。
- **正例**：case.cpp：带 `is_transparent` 的 SvHash/SvEq，`unordered_map::find(string_view)`、`count(string_view)`、`find(const char*)`，`unordered_set::find(string_view)` 与 P1690R1 的 `contains(string_view)`；三方 cc=0 run_rc=0，stdout md5 337097bd5eed8ab1e398de342574587d 一致（`found=2 missing=0 cnt=1 cit=1 s_has=1 s_has_c=1 left=2 plain=1`）。
- **边界/负例**：无 `is_transparent` 的普通 `unordered_set<string>` 只能同类型 find（仍正常）；缺失 key 返回 end。
- **备注**：C++23 P2077R3 的 unordered 异构 `erase`/`extract` 在 `-std=c++20` 下三方都拒（gcc/clang cc=1；ftlc 亦拒，只接受 `std::erase` 自由函数），不属于本批 P0919R3/P1690R1 范围。
- **FTM**：`__cpp_lib_generic_unordered_lookup` 三方同为 201811L。
- **结论**：支持。
