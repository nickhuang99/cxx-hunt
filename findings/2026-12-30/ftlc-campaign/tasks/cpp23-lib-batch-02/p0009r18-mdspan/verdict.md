# p0009r18-mdspan — std::mdspan (P0009R18 + P2599R2 + P2604R0)

**判定：支持**

- **规范**：cppreference `container/mdspan.html`；P0009R18、P2599R2（operator[] 下标/数组）、P2604R0（layout_stride）。
- **为什么引入**：非拥有多维数组视图（view），提供多维下标与可定制 layout/accessor，用于高性能数值计算。
- **正例**：case.cpp：dextents 2x3 遍历求和 21、operator[1,2]=6、operator[array{1,0}]=4、layout_stride mapping{2,2} strides{3,1} 读 20,40；三方 cc=0 run_rc=0 md5 fae54f956fb1befeceabd5f070ae1a55 一致。
- **边界/负例**：neg_operator_call.cpp：`m(0,0)` 调用形式 → 三方都拒（mdspan 无 operator()，只有 operator[]）cc=1。
- **FTM**：`__cpp_lib_mdspan`：ftlc **未定义**，gcc=202207L，clang=202207L → 属已知 #701（宏未定义），功能实测可用，不另报。
- **结论**：支持 — 功能支持；__cpp_lib_mdspan 缺(ftlc) vs 202207L(gcc/clang) 属 #701。
