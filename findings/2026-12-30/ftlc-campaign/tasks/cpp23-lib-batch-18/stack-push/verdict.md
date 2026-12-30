# stack-push — 判定: 支持

**特性**：stack::push | **page**：`stack/push` | **paper**：C++98 [stack.adaptor]
**为什么引入**：为什么引入：stack 基本接口 push（拷贝/移动两个重载，等价 c.push_back）。
**引用**：cppreference 本地镜像 `en/cpp/container/stack/push.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | c1f6fe9e44aa2c4154167c93919baea2 | `'top=43 size=3\ncopy_top=43\n43 7 42 left=1\nss=2,0,hello\nmv=9\nsv_top=6 sv_size=2\n'` |
| clang 23.1.7 | 0 | 0 | c1f6fe9e44aa2c4154167c93919baea2 | `'top=43 size=3\ncopy_top=43\n43 7 42 left=1\nss=2,0,hello\nmv=9\nsv_top=6 sv_size=2\n'` |
| ftlc 0.5.5 | 0 | 0 | c1f6fe9e44aa2c4154167c93919baea2 | `'top=43 size=3\ncopy_top=43\n43 7 42 left=1\nss=2,0,hello\nmv=9\nsv_top=6 sv_size=2\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（c1f6fe9e44aa2c4154167c93919baea2）。
