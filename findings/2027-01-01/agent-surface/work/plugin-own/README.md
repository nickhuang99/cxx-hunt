# 自写 plugin ini（provider）: __import("config.ini") → 编译期类型化常量

文件：ini.cpp（放进 plugins/ini/ini.cpp，plugins/ftlc_plugins.inc 加一行 #include "ini/ini.cpp"，用 FTLC=0.5.10 sh plugins/build.sh 重建）。
实测命令与输出（HP 本机，ftlc 0.5.10 官方 x64 源码树 /tmp/d19/agent/fp）：

    $ FTLC=./ftlc sh plugins/build.sh   # rc=0；--plugins 多出: ini  provider .ini
    $ ./ftlc-plugins -O2 -o app app.cpp && ./app
    logscan top=2 rate=0.25 verbose=1 level=ERROR
    max_bytes=4096 ports=3:80,443,8080 tags=2:b
    $ ./ftlc-plugins --plugin-trace -fsyntax-only app.cpp
    app.cpp:3:10: plugin ini: provider app.ini -> namespace ini_global { static constexpr std::string_view name = "logscan" ; static constexpr long top = 2 ; ...

语法：key = value（值自动判定 bool/int/hex/float/quoted-string/裸字符串），[section] → namespace ini_<section>，
数组 [80, 443, 8080] → long ports[] = {...}，字符串数组 → std::string_view tags[]，; 与 # 注释。
错误诊断（均落在 .ini 的行列 + note: in expansion of provider from plugin ini + 指向 __import 行）：

| 输入 | ftlc 诊断 |
|---|---|
| 重复 key name = "y" | bad.ini:2:1: error: duplicate key 'name' in section 'global' |
| 混合数组 ports = [80, "x"] | bad3.ini:2:1: error: array 'ports' has mixed element types |
| 空 section [ ] | bad4.ini:1:2: error: section name '' is not an identifier |
| 非法数字 max_bytes = 12abc | bad2.ini:2:13: error: invalid number '12abc' |
| 用户代码类型不符 long x = ini_global::name; | app2.cpp:4:67: error: cannot convert 'const std::string_view' to 'long'（编译器自身检查） |

踩坑记录：
1. 第一版把 namespace ini_ + name + " {" 拆成 3 个 out.code()，插件拼出错误（报 expected '{' but found 'identifier'）——一个 piece 内必须完整闭合；改成单个 out.code("namespace ini_"+name+" {", at) 后正常。
2. 数组里类型混合、以及 12abc（先判 int 失败又被当裸字符串）需要插件自己检查，否则会静默生成 std::string_view = "12abc"；加强后报错如上。
3. 编译器对 __import 产出的代码照样做类型检查（app2.cpp 实测），插件只负责生成。

文件清单：ini.cpp（插件）、app.ini/app.cpp（成功用例）、bad.ini/bad.cpp、bad2.ini/bad2.cpp、bad3.ini/bad3.cpp、app2.cpp（4 个错误路径）。
