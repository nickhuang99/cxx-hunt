<!-- doc-class: normative -->
# 12-17 两份上游草稿复核（保持 DRAFT NOT SUBMITTED）

复核对象：
- `findings/gcc-129335-fix/comment-draft.md` — 1783 B，md5 `3a38a51dce27b59cc99b8245d16d73d2`
- `findings/i139387-fix/PR-draft.md` — 3059 B，md5 `570a5e238c3222e60aacab80f9619062`

## 事实逐条复核（本机实测）

### 129335 草稿
- 数字「4766 PASS / 113 XFAIL / 16 UNSUPPORTED / 0 FAIL」与 12-15 的 15.3.0 bootstrap
  `g++ cpp23` 实测一致（g++.sum 405744 B，grep -c '^FAIL:' = 0）✓
- 用例 `class-deduction-inherited11.C`（80 行）在草稿目录内 ✓
- 状态仍为 DRAFT NOT SUBMITTED；等操作员授权（不变）

### i139387 草稿
- 崩溃范围复核（本机 12 个 clang）：**clang 13.0.1 / 14.0.6 / 16.0.6(install 树，未打补丁)
  rc=139 SIGSEGV；clang 15.0.7 rc=1（不崩）；17.0.6、20.1.8、21.1.8、22.1.8、23.1.7(pristine)
  全 rc=1（不崩）**
  - 注：`/mnt/sda1/gccdev/clangdev/build/clang-16.0.6/bin/clang++` 的 rc=1 且输出
    「declarator requires an identifier」= 打补丁后的行为（草稿里 "Patched clang-16" 那行）；
    未打补丁的 install 树 clang-16.0.6 才是 rc=139 的崩溃版。两行与实测吻合 ✓
- 15.0.7 也被测到 rc=1（不崩）——草稿正文的「Unpatched clang-16 crash」表只列 16，未冲突
- **pristine 23.1.7 不影响结论**：崩溃区间仍是 13–14 + 16（15 起另有诊断路径），
  pristine 23.1.7 rc=1 不崩 ✓
- 状态仍为 DRAFT — NOT SUBMITTED；等操作员授权（不变）

## 结论
两份草稿事实复核通过，不改一字；仍 DRAFT NOT SUBMITTED，不发。
（发送与否由操作员裁决；本轮未向上游提交任何内容。）
