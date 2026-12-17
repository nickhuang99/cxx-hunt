<!-- doc-class: normative -->
# 12-18 笔记 09：cppreference「Run this code」机制已查明（godbolt 后端）+ 记为长期 to-do

## 一、机制（实测：读站点 gadget 源码，不是推测）

cppreference 的 `Template:example` 模板（`Template:example?action=raw`，574 B）输出
`<div class="t-example-live-link">…<div class="coliru-btn coliru-btn-run-init">Run this code</div>`，
按钮由扩展 gadget `ext.gadget.ColiruCompiler` 接管。该 gadget 的源码（MediaWiki: 页面经
`load.php?modules=ext.gadget.ColiruCompiler&raw=1` 取到，15,657 B）明文给出后端：

- `XMLHttpRequest.open('POST','https://godbolt.org/api/compiler/'+compilerId+'/compile')`
- body = `{source: <代码>, options: {userArguments: '-std=c++20 -O2 -Wall -Wextra -pedantic -pthread …',
  compilerOptions: {}, filters: {execute: true}, executeParameters: {args:'', stdin:''},
  libraries: [{id:'boost', version:'190'}]}, lang: 'c++'}`
- 「Share」按钮 → `POST https://godbolt.org/api/shortener` 生成 godbolt 短链。
- 编译器下拉列表（C++ 侧，`compiler_list_cxx`）的 id：`g132`（GCC 13.2 C++98…23 各档）、`g142`
  （GCC 14.2 C++23）、`g152`（GCC 15.2 C++23）、`clang1701`（clang 17 各档）、`clang1810`（clang 18）、
  `clang2010`（clang 20）、`gsnapshot`（GCC trunk C++29 -freflection）、`clang_trunk`、`vcpp_v19_latest_x64`。
- 默认编译器由 `{{example|compiler=gcc|…}}` 的 `data-compiler` 决定（cxx_defaults: gcc/clang/msvc）。
- 所以「Run this code」= **浏览器直接把代码 POST 到 godbolt 编译并执行，返回 stdout 填进页面**；
  站点服务器自己并不跑代码，这就解释了为什么它需要浏览器 JS。

## 二、对我们提交例子的意义（观察到的事实）

- 例子页面上那个可点击运行按钮是自动出现的——只要用 `{{example |code= … |output= … }}` 写的例子就有按钮，
  不用我们自己加任何东西。今天我提交的 `cpp/container/stack` revid 191927 已经用了该模板，因此页面
  渲染后同样带「Run this code」。
- 可点击运行的价值：任何人（包括维护者）都能一键在自己选的编译器版本上复跑，输出若有出入立刻可见，
  这正是操作员说的「更有可信度」。

## 三、记为长期 to-do（不勉强现在做）

- [ ] **TODO（长期，碰到再研究）**：研究 cppreference 上那些「做得很好」的可点击运行例子，总结其写法
  约定（自定义编译器提示 `compiler=`、是否用 `|p=true` 标 Possible output、多段输出、依赖标准库新特性
  时选哪个 std、是否要写 `std=` 字段等），以便我们写的例子更符合社区惯例。
- [ ] 可选：验证 godbolt API 直连（POST /api/compiler/g152/compile，filters.execute=true）在本机可达的
  情况下，能否把我们的矩阵 TSV 做成「当页可运行」的读法——纯研究，不阻塞日常交付。

## 四、今天提交例子的链接（给操作员）

- 页面：https://en.cppreference.com/w/cpp/container/stack
- 永久链接（那条编辑）：https://en.cppreference.com/w/index.php?title=cpp/container/stack&oldid=191927

注：浏览器首次打开可能看到 Cloudflare/页面缓存里的旧版（我这边 curl 读到的 HTML 带
`cf-cache-status: HIT`、`last-modified: 2026-12-10`），用上面的 oldid 永久链接可直达新 revision；
API 侧 `action=parse&oldid=191927` 实测渲染已含 `size: 3`。
