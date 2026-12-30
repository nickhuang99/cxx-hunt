#!/usr/bin/env python3
"""Produce verdict.md / issue-draft.md / dedup-search.txt / batch-result.tsv for cpp11-lib-batch-07."""
import os, re

HERE = os.path.dirname(os.path.abspath(__file__))
FTLC_VER = "ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8)"
GCC_VER = "gcc 16.2.0"
CLANG_VER = "clang 23.1.7"
ENV = ("ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / "
       "gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。"
       "clang 口径：-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu -isystem .../backward "
       "-isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm"
       "（brief 口径的 clang 头路径在本机不存在且缺 -lm 报 libm DSO，故改用 gcc16 头 + -lm；与 batch-06 做法不同，已实测三方输出一致）。")

# (slug, feature, paper, verdict, why, docs, basis)
F = [
 ("normal-distribution", "std::normal_distribution", "N1933",
  "DIFF",
  "[rand.dist.norm.normal] 29.6.8.5.1；正态分布（mean, stddev），C++11 随机数库标准化的一部分（N1933 随 C++11 入库）。",
  "numeric/random/normal_distribution.html",
  "case.cpp（参数、min/max 极端值、2 万样本均值/标准差、param 重设、param_type==、reset）三方 cc=0 run=0 同输出 md5 f43b66a491bd。"
  "DIFF：`probe_param_type.cpp`（以 qualified-id param_type 函数式转型做直接初始化：std::normal_distribution<double> d(std::normal_distribution<double>::param_type(1.5,2.5));）"
  "gcc/clang cc=0 运行 mean=1.5 stddev=2.5，ftlc cc=1 报 `error: expected ')' but found '('`；`min_repro.cpp`（去 std 的最小复现）gcc/clang cc=0、ftlc cc=1 同错。"
  "根因属前端通用缺陷（声明类型为 template-id 且圆括号初始化以该 qualified template-id 函数式转型开头，被误当函数声明），见 issue-draft.md，new issue（查重无相同条目）。"),
 ("lognormal-distribution", "std::lognormal_distribution", "N1933",
  "DIFF",
  "[rand.dist.norm.lognormal] 29.6.8.5.2；对数正态分布（m, s），保证输出 x>0。",
  "numeric/random/lognormal_distribution.html",
  "case.cpp（m/s、min/max、全正性、样本均值≈e^{m+s²/2}、param 重设、s=0 退化）三方 cc=0 run=0 同输出。"
  "DIFF：`probe_param_type.cpp` 以 `std::lognormal_distribution<double>::param_type` 函数式转型直接初始化 gcc/clang cc=0 输 m=1.5 s=2.5，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因（见 normal-distribution/issue-draft.md）。"),
 ("chi-squared-distribution", "std::chi_squared_distribution", "N1933",
  "DIFF",
  "[rand.dist.pois.chi2] 29.6.8.6.1；卡方分布（自由度 n）。",
  "numeric/random/chi_squared_distribution.html",
  "case.cpp（n、min/max、非负、均值/方差带（df=2 → mean 2 var 4）、n=1 正性、param 重设）三方 cc=0 run=0 同输出。"
  "DIFF：`probe_param_type.cpp`（`chi_squared_distribution<double>::param_type(3.5)` 函数式转型直接初始化）gcc/clang cc=0 输 n=3.5，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。"),
 ("cauchy-distribution", "std::cauchy_distribution", "N1933",
  "DIFF",
  "[rand.dist.norm.cauchy] 29.6.8.5.3；柯西分布（位置 a、尺度 b）。",
  "numeric/random/cauchy_distribution.html",
  "case.cpp（a/b、min/max、中位数≈0、对称性、尺度 b=10 时 IQR≈10×、param 重设）三方 cc=0 run=0 同输出。"
  "DIFF：`probe_param_type.cpp`（param_type 函数式转型直接初始化）gcc/clang cc=0 输 a=1.5 b=2.5，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。"),
 ("fisher-f-distribution", "std::fisher_f_distribution", "N1933",
  "DIFF",
  "[rand.dist.pois.fisher_f] 29.6.8.6.2；F 分布（自由度 m, n）。",
  "numeric/random/fisher_f_distribution.html",
  "case.cpp（m/n、min/max、正性、均值≈n/(n-2)=1.25、全新对象 ==/!=、param 重设、reset）三方 cc=0 run=0 同输出。"
  "（注意：libstdc++ 的 operator== 比较内部 gamma 分布状态，采样后不再相等，故相等只在未采样对象上判。）"
  "DIFF：`probe_param_type.cpp`（param_type 函数式转型直接初始化）gcc/clang cc=0 输 m=3.5 n=4.5，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。"),
 ("student-t-distribution", "std::student_t_distribution", "N1933",
  "DIFF",
  "[rand.dist.norm.t] 29.6.8.5.4；学生 t 分布（自由度 n）。",
  "numeric/random/student_t_distribution.html",
  "case.cpp（n、min/max、均值 0/方差 n/(n-2)=1.25 带、n=1 对称性、param 重设）三方 cc=0 run=0 同输出。"
  "DIFF：`probe_param_type.cpp`（param_type 函数式转型直接初始化）gcc/clang cc=0 输 n=3.5，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。"),
 ("discrete-distribution", "std::discrete_distribution", "N1933",
  "DIFF",
  "[rand.dist.samp.discrete] 29.6.8.7.1；离散分布（权重 w_i）。",
  "numeric/random/discrete_distribution.html",
  "case.cpp（probabilities() 归一化值、min/max、3 万样本频率、零权重不选中、默认构造单值、param 重设）三方 cc=0 run=0 同输出。"
  "DIFF：`probe_param_type.cpp`（`std::discrete_distribution<int>::param_type(w,w+3)` 函数式转型直接初始化）gcc/clang cc=0 输 size=3，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。"),
 ("piecewise-constant-distribution", "std::piecewise_constant_distribution", "N1933",
  "DIFF",
  "[rand.dist.samp.pconst] 29.6.8.7.2；分段常值分布（边界 b_i + 权重 w_i）。",
  "numeric/random/piecewise_constant_distribution.html",
  "case.cpp（densities()/intervals()、min/max、落域与各段频率、零权重段、density×width 和为 1、==）三方 cc=0 run=0 同输出。"
  "（注意：该类在标准里没有 probabilities() 成员——最初用例误用被三方一致拒绝，已删除改用 densities()×width。）"
  "DIFF：`probe_param_type.cpp`（param_type(b,b+3,w) 函数式转型直接初始化）gcc/clang cc=0 输 n=2，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。"),
 ("piecewise-linear-distribution", "std::piecewise_linear_distribution", "N1933",
  "DIFF",
  "[rand.dist.samp.plinear] 29.6.8.7.3；分段线性密度分布（边界 + 边界处权重）。",
  "numeric/random/piecewise_linear_distribution.html",
  "case.cpp（三角形密度 densities()、min/max、段概率 0.5/0.5、2 万样本峰值 7/16 与边缘 1/16 频率、常值权重→均匀密度、==）三方 cc=0 run=0 同输出。"
  "（注意：该类没有 probabilities() 成员；边缘概率理论值 2·(½·¼·¼)=1/16=0.0625。）"
  "DIFF：`probe_param_type.cpp`（param_type(b,b+3,w) 函数式转型直接初始化）gcc/clang cc=0 输 n=3，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。"),
 ("valarray-begin", "std::begin(std::valarray)", "C++11 [valarray.begin]",
  "支持",
  "[valarray.begin] 26.6.2.2 begin(valarray&)/begin(const valarray&)（C++11 新增的 valarray 自由 begin/end，使 valarray 可用于 range-for 与通用算法）。",
  "numeric/valarray/begin2.html",
  "case.cpp（*begin、distance、改值、const 重载、随机访问 b[2]/b+3、range-for、ADL、空 valarray begin==end、单元素）三方 cc=0 run=0 同输出 md5 dcc6abeac9cf。"),
 ("valarray-end", "std::end(std::valarray)", "C++11 [valarray.end]",
  "支持",
  "[valarray.end] 26.6.2.2 end(valarray&)/end(const valarray&)（C++11 配对新增，返回 one-past-last 迭代器）。",
  "numeric/valarray/end2.html",
  "case.cpp（*(e-1)、e-begin==size、end==begin+size、改末元素、const 重载、空 valarray、distance、valarray<double>）三方 cc=0 run=0 同输出 md5 4fb36417b9fa。"),
 ("uniform-int-distribution-operator-ltltgtgt", "operator<<,>> (std::uniform_int_distribution)", "N1933 [rand.dist.uint.ops]",
  "支持",
  "[rand.dist.uint.ops] 29.6.8.2.3；分布对象的流输入输出（文本表示，可往返重建对象状态）。",
  "numeric/uniform_int_distribution/operator_ltltgtgt.html",
  "case.cpp（<< 非空、>> 往返 ==、覆盖已有参数、空流置 failbit 且不改对象、宽字符流模板实例化、提取后生成序列一致）三方 cc=0 run=0 同输出 md5 7d5d9ba9d791。"),
 ("math-ceil", "std::ceil / ceilf / ceill", "C99/C++11 [c.math]",
  "支持",
  "[c.math] <cmath> 的 ceil 系列（ceilf/ceill 在 C++11 起有 std:: 限定名，见 C++11 标准库对 C99 数学函数的补全）。",
  "numeric/math/ceil.html",
  "case.cpp（正/负/整数、-0.5→-0.0 符号位、±0、ceilf/ceill、±inf/nan、大数 1e15+0.5、幂等、整型实参提升）三方 cc=0 run=0 同输出 md5 e7334b6a6c69。"),
 ("math-round", "std::round / roundf / roundl / lround / llround / lroundf / llroundf / lroundl / llroundl", "C99/C++11 [c.math]",
  "支持",
  "[c.math] C99 引入的 round 家族（半数远离零）+ lround/llround 整型返回重载，C++11 起 std:: 限定名可用。",
  "numeric/math/round.html",
  "case.cpp（±2.5、±2.4、-0.4→-0.0、roundf/roundl、六个 lround/llround 重载、±inf/nan、大数、整值）三方 cc=0 run=0 同输出 md5 3466e4cefabe。"),
 ("math-floor", "std::floor / floorf / floorl", "C99/C++11 [c.math]",
  "支持",
  "[c.math] <cmath> 的 floor 系列（floorf/floorl 自 C++11 有 std:: 限定名）。",
  "numeric/math/floor.html",
  "case.cpp（1.9/2.0/-1.2/-2.0、-0.5、-0.0 符号位、floorf/floorl、±inf/nan、大数、幂等、floor(x)<=x<floor(x)+1 取样断言）三方 cc=0 run=0 同输出 md5 108978760bba。"),
 ("math-abs", "std::abs(int)/std::abs(long)/std::abs(long long) + labs/llabs", "C99/C++11 [c.math.abs]",
  "支持",
  "[c.math.abs] 整数绝对值重载；C++11 起 long long 的 llabs 与 std::llabs 可用（随 C++11 long long 入库）。",
  "numeric/math/abs.html",
  "case.cpp（int/long/long long、labs/llabs、LLONG_MIN+1、0、INT_MAX/INT_MIN+1、浮点重载不歧义、C 名 abs/labs/llabs）三方 cc=0 run=0 同输出 md5 1b9f1ea2e038。"),
 ("poisson-distribution-operator-cmp", "operator==, operator!= (std::poisson_distribution)", "N1933",
  "支持",
  "[rand.dist.pois.poisson] 29.6.8.6.3 operator==/!=；两个分布对象参数与内部状态相同则相等。",
  "numeric/random/poisson_distribution/operator_cmp.html",
  "case.cpp（==、!=、不等、param 重设后相等、param_type 自身比较、拷贝后相等、对称性）三方 cc=0 run=0 同输出 md5 0089baacfe12。"
  "备注：同一分布类以 qualified-id param_type 函数式转型做直接初始化也会触发与 normal-distribution 相同的前端缺陷（见 issue-draft.md / task note），本 feature 的 operator== 本身不受影响。"),
 ("uniform-int-distribution-operator-call", "operator() (std::uniform_int_distribution)", "N1933",
  "支持",
  "[rand.dist.uint.eval] 29.6.8.2.2 operator()(g) 与 operator()(g, params)；从引擎取熵生成 [a,b] 均匀整数。",
  "numeric/uniform_int_distribution/operator()/operator().html",
  "case.cpp（min/max、范围、6 值全出现、同引擎状态确定性、params 重载不改对象参数、a==b 退化、负区间）三方 cc=0 run=0 同输出 md5 139587330879。"),
 ("huge-val", "HUGE_VALF / HUGE_VAL / HUGE_VALL", "C99/C++11 [c.math]",
  "支持",
  "[c.math] HUGE_VAL 系列宏：正浮点常量表达式，等于数学函数溢出时的返回值；HUGE_VALF/HUGE_VALL 自 C++11。",
  "numeric/math/HUGE_VAL.html",
  "case.cpp（三宏为正、≥各类型最大值、sizeof 类型（float/long double）、+inf 或 DBL_MAX、exp(1000) 溢出==HUGE_VAL、常量表达式可用）三方 cc=0 run=0 同输出 md5 d5d9fc6dedbd。"),
 ("infinity", "INFINITY", "C99/C++11 [c.math]",
  "支持",
  "[c.math] INFINITY 宏：float 类型的正无穷常量表达式（实现支持无穷时）；C++11 起在 <cmath> 可用。",
  "numeric/math/INFINITY.html",
  "case.cpp（isinf、>0、float 类型、== numeric_limits<float>::infinity()、inf+1==inf、-inf、inf-inf nan、>DBL_MAX、double 比较、isinf(double)）三方 cc=0 run=0 同输出 md5 a8c946455666。"),
]

DIFF_SLUGS = [f[0] for f in F if f[3] == "DIFF"]

def parse_result(slug):
    t = open(os.path.join(HERE, slug, "result.txt")).read()
    secs = re.split(r'^## ', t, flags=re.M)[1:]
    out = {}
    for s in secs:
        name = s.split('\n')[0].strip()
        d = {}
        for k in ("gcc", "clang", "ftlc"):
            m = re.search(r'^%s\s+cc=(\d+) run=(\S+).*?md5=(\S+)' % k, s, re.M)
            if m: d[k] = (m.group(1), m.group(2), m.group(3))
        d["same"] = (re.search(r'same_out=(\w+)', s) or [None, "?"])[1]
        out[name] = d
    return out

DEDUP = """# GitHub 查重记录（curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+<kw>"，匿名 API，间隔 >=4s）
# 查询时间 2026-12-30（本 run）

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+qualified-id+template+typedef+parenthesized+initializer+rejected"
total 0

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+qualified+template-id+declarator"
total 1
  #1276 open C++: missing 'typename' diagnostic before a dependent qualified-id in an expression context (P0634R3 context-restricted)
  （不相关：缺 typename 诊断）

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+expected+%27%29%27+but+found+%27%28%27"
total 156（该错误串普遍）
  相关命中：
  #688  closed  C++ direct initialization starting with a cast of a call or parenthesized expression is parsed as a declaration
       （不同形状：函数式转型的实参里出现调用的情形；我们的用例实参是字面量，仍被拒）
  #1186 open    C++: namespace-qualified dependent enumerator in direct initialization is rejected
       （相邻触发：`d::M<T> result(d::M<T>::null);` 报 expected ')' but found '::'；我们是 `T x(Q<T>::T2(3))` 报 expected ')' but found '('）
  其余（#933/#228/#255/#1068/#1254/#307/#1252）不相关。

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+functional+cast+declaration"
total 5（#688 closed、#72、#681 closed、#684 closed、#701 open）
  无本形状条目。

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+expected+%27%29%27+but+found+%27%28%27+template+typedef"
（速率受限，未取得；以同错误串查询（156 条）人工筛过前 8 条，无本形状）

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+param_type"
total 0

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+direct-initialization+qualified-id"
total 0

$ curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+most-vexing"
total 0

结论：未发现同形状条目（与 #688 形状不同、与 #1186 触发词不同/报错 token 不同），按 new issue 起稿。
"""

ISSUE = """# issue-draft — ftlc rejects direct-initialization of a template-id type with a qualified template-id functional cast

状态：**候选新 bug（查重未见同形状）**，HP 复核后再决定是否提 issue。实测版本 ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。

## 最小复现（`min_repro.cpp`）

```cpp
template<class T> struct S { typedef int T2; };
int main() {
    S<int>::T2 x(S<int>::T2(3));
    return x == 3 ? 0 : 1;
}
```

命令与结果（-std=c++11 -O0，三方）：
- gcc 16.2.0 / clang 23.1.7：cc=0，run=0（x 被初始化为 3）
- ftlc 0.5.5：cc=1
  `min_repro.cpp:6:28: error: expected ')' but found '('`

## 真实世界形状（分布类 param_type 构造）

```cpp
#include <random>
std::normal_distribution<double> d(std::normal_distribution<double>::param_type(1.5, 2.5));
```

gcc/clang cc=0，运行 `mean=1.5 stddev=2.5`；ftlc cc=1 `error: expected ')' but found '('`。
本批次 9 个分布 feature 的 `probe_param_type.cpp` 都以此形状复现（normal / lognormal / chi_squared / cauchy / fisher_f / student_t / discrete / piecewise_constant / piecewise_linear）；
std 形状的最小版：`std::vector<int> v(std::vector<int>::size_type(3));` 同样 ftlc cc=1。

## 触发条件（实测缩小）

| 写法 | ftlc | gcc/clang |
|---|---|---|
| `S::T2 x(S::T2(3));`（非模板嵌套 typedef） | OK | OK |
| `S<int>::T2 x(S<int>::T2(3));` | **拒** | OK |
| `S<int>::T2 x = S<int>::T2(3);` | OK | OK |
| `S<int>::T2 x{S<int>::T2(3)};` | OK | OK |
| `S<int> s(S<int>::P(1.0));`（P 为嵌套类） | **拒** | OK |
| `std::vector<int> v(std::vector<int>::size_type(3));` | **拒** | OK |
| 同代码 -std=c++17/c++20/c++23 | 同样拒 | OK |

即：声明的类型说明符是 template-id（`S<int>` / `S<int>::T2`），而声明符括号里的初始化以**同一个 qualified template-id** 的函数式转型开头时，
ftlc 把 `x(...)` 解析成函数声明，在 `(` 处报错。改用花括号或 `=` 均可绕过。

## 标准依据

C++11 [dcl.init]/16（直接初始化）+ [expr.type.conv]（函数式转型 `T(expr)`）+ [dcl.ambig.res]/1：`T x(T(3));` 中 `T(3)` 不能是参数声明，因此是对象声明。
gcc 16.2.0 / clang 23.1.7 均接受（实测）。

## 源码线索（只读，未改）

`src/front/parse_decls.cpp` 的 `Parser::starts_with_functional_cast`（HEAD 04df8fc 第 2979 行起）与声明/函数二义消解路径：
非模板 `S::T2` 走得到正确路径，template-id `S<int>::T2` 的 `qual_chain` 之后未把 qualified template-id 识别为类型，声明被当成函数声明。
（此为定位线索，未提交补丁。）

## 查重

见 `dedup-search.txt`。与 closed #688（函数式转型实参含调用被解析为声明）形状不同；与 open #1186（`d::M<T> result(d::M<T>::null)` 报 `expected ')' but found '::'`）是相邻问题但报错 token 与构造不同。建议作为新 issue，正文交叉引用 #1186。

## Known 关系

- 非 FTM 问题，与 known #701（feature-test 宏）无关。
- 与 known #1002/#1080/#1141 无关。
"""

def main():
    tsv = ["feature_id\tfeature\tpaper\tgcc_cc\tclang_cc\tftlc_cc\trun_same\tverdict\tnote"]
    for i, (slug, feat, paper, verdict, why, docs, basis) in enumerate(F, 1):
        r = parse_result(slug)
        c = r.get("case.cpp", {})
        gcc_cc, clang_cc, ftlc_cc = c["gcc"][0], c["clang"][0], c["ftlc"][0]
        run_same = c["same"]
        md5 = c["gcc"][2]
        if verdict == "DIFF":
            note = ("case md5 %s agree; DIFF probe_param_type/min_repro (qualified template-id functional cast in direct-initialization) "
                    "ftlc cc=1 gcc/clang cc=0 -> new issue-draft.md (no dup found); known #701 N/A" % md5)
            if slug in DIFF_SLUGS:
                open(os.path.join(HERE, slug, "issue-draft.md"), "w").write(ISSUE)
                open(os.path.join(HERE, slug, "dedup-search.txt"), "w").write(DEDUP)
        else:
            note = "case md5 %s agree (three-way cc=0 run=0 identical stdout)" % md5
            if slug == "poisson-distribution-operator-cmp":
                note += "; same front-end defect as normal-distribution DIFF exists for param_type ctor (noted, operator== itself OK)"
            if slug == "uniform-int-distribution-operator-call":
                note += "; same front-end defect noted for param_type ctor (operator() itself OK)"
        tsv.append("\t".join([str(i), feat, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note]))
        v = ["# %s — %s" % (slug, feat), "", "**判定：%s**" % verdict, ""]
        v.append("- **规范**：[%s]；论文 %s；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/%s`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。" % (feat, paper, docs))
        v.append("- **为什么引入**：%s" % why)
        v.append("- **用例**：`case.cpp`（典型用法 + 边界/反例）；`result.txt` 按 `## <file>` 分节记录每个 .cpp 的三方结果。")
        extra = [f for f in sorted(os.listdir(os.path.join(HERE, slug))) if f.endswith(".cpp") and f != "case.cpp"]
        if extra:
            v.append("- **附加用例**：%s" % "、".join("`%s`" % e for e in extra))
        v.append("- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：case.cpp gcc_cc=%s clang_cc=%s ftlc_cc=%s；run gcc=%s clang=%s ftlc=%s；stdout md5 gcc=%s clang=%s ftlc=%s（run_same=%s）。"
                 % (gcc_cc, clang_cc, ftlc_cc, c["gcc"][1], c["clang"][1], c["ftlc"][1], c["gcc"][2], c["clang"][2], c["ftlc"][2], run_same))
        v.append("- **判定依据**：%s" % basis)
        if verdict == "DIFF":
            v.append("- **DIFF 材料**：`min_repro.cpp`（最小复现：`S<int>::T2 x(S<int>::T2(3));` gcc/clang cc=0、ftlc cc=1 `expected ')' but found '('`）、`probe_param_type.cpp`（本 feature 的真实形状）、`issue-draft.md`、`dedup-search.txt`。")
        v.append("- **FTM**：无专属 feature-test 宏；FTM 值差异属 known #701，不重报。")
        v.append("- **环境**：%s" % ENV)
        open(os.path.join(HERE, slug, "verdict.md"), "w").write("\n".join(v) + "\n")
    open(os.path.join(HERE, "batch-result.tsv"), "w").write("\n".join(tsv) + "\n")
    print("rows", len(tsv) - 1)

if __name__ == "__main__":
    main()
