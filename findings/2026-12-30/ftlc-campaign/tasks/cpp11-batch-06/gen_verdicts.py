#!/usr/bin/env python3
"""Generate verdict.md + batch-result.tsv from result.txt (reads actual md5s, no invented numbers)."""
import os, re
HERE = os.path.dirname(os.path.abspath(__file__))
ENV = ("ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / "
       "gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。"
       "clang 口径：-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include "
       "-isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm（brief 口径的 clang 在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头并因缺 -lm 报 libm DSO，故补 -nostdinc++、显式 /usr/include 与 -lm；gcc/ftlc 无此问题）。")
META = {
 "floating-point-environment": dict(feature="Floating-point environment", paper="N1933", slug="fe", why="C++11 把 C99 浮点环境（<cfenv>：舍入模式、异常标志、save/restore）纳入标准库，[cfenv] 29.3；动机是在 C++ 里可靠地控制/恢复 FPU 状态、检测 over/underflow/invalid。",
   docs="numeric/fenv.html, numeric/fenv/fegetenv.html ... feupdateenv.html, FE_DFL_ENV.html", verdict="支持",
   basis="case.cpp（fegetenv/fesetround/feraiseexcept/fetestexcept/feclearexcept/fesetenv/FE_DFL_ENV + 真实 1/0 触发 FE_DIVBYZERO）与 probe_extra.cpp（fesetexceptflag/feholdexcept/feupdateenv/四种舍入模式/FE_DFL_ENV 清标志）三方 cc=0 run=0 且 stdout 逐字节相同。注意：-O2 下 #pragma STDC FENV_ACCESS ON 常折叠丢弃 FE_OVERFLOW 属已关闭 known #725（-O0 同批口径下三方一致，probe_fenv_access_overflow.cpp）。",
   notes="case md5 %s agree (fenv get/set/round/raise/test/restore + real 1/0); probe_extra agree; -O2 FENV_ACCESS fold = known #725 closed (-O0 agree)"),
 "discard-block-engine": dict(feature="discard_block_engine", paper="N1933", slug="db", why="TR1→C++11 随机数库引入引擎适配器，[rand.adapt.disc] 29.5.5.2；每 p 个基引擎值只用前 r 个以打破基引擎的线性相关性（ranlux 类）。",
   docs="numeric/random/discard_block_engine.html", verdict="DIFF",
   basis="case.cpp 三方一致（构造/参数/比较/输出范围/discard）。DIFF：probe_invalid_params.cpp 实例化 std::discard_block_engine<std::minstd_rand,2,3>（r>p，违反 [rand.adapt.disc]/4 0<r<=p）：gcc/clang 编译拒绝，ftlc 接受并运行 rc=0 → known #1002（open，item 4），不新开 issue。",
   notes="case md5 %s agree; DIFF probe_invalid_params r>p accepted by ftlc -> known #1002 item4 (open), no new issue"),
 "independent-bits-engine": dict(feature="independent_bits_engine", paper="N1933", slug="ib", why="[rand.adapt.ibits] 29.5.5.3；把基引擎输出打包重切成指定 w 位的均匀值，给任意位宽的均匀整数生成器。",
   docs="numeric/random/independent_bits_engine.html", verdict="DIFF",
   basis="case.cpp 三方一致（w=8 打 unsigned char、w=33 跨两字、w=1 纯比特检查、discard）。DIFF：probe_invalid_params.cpp 实例化 std::independent_bits_engine<std::minstd_rand,33,unsigned>（w>digits，违反 [rand.adapt.ibits]/5）：gcc/clang 编译拒绝，ftlc 接受 rc=0 → known #1002（open，item 5），不新开 issue。",
   notes="case md5 %s agree; DIFF probe_invalid_params w>digits accepted by ftlc -> known #1002 item5 (open), no new issue"),
 "shuffle-order-engine": dict(feature="shuffle_order_engine", paper="N1933", slug="so", why="[rand.adapt.shuf] 29.5.5.4；以长度 k 的缓冲置换基引擎输出顺序（shuffle order），提升低质量基引擎的统计性质。",
   docs="numeric/random/shuffle_order_engine.html", verdict="DIFF",
   basis="case.cpp 三方一致。DIFF：probe_invalid_params.cpp 实例化 std::shuffle_order_engine<std::minstd_rand,0>（k=0 违反 [rand.adapt.shuf]/4 k>0）：gcc/clang 编译拒绝，ftlc 接受 rc=0 → known #1002（open，item 3），不新开 issue。",
   notes="case md5 %s agree; DIFF probe_invalid_params k=0 accepted by ftlc -> known #1002 item3 (open), no new issue"),
 "generate-canonical": dict(feature="generate_canonical", paper="N1933", slug="gc", why="[rand.util.canonical] 29.5.7；把任意 UniformRandomBitGenerator 输出映射到 [0,1) 的实数值，供 uniform_real_distribution 等复用。",
   docs="numeric/random/generate_canonical.html", verdict="支持",
   basis="case.cpp（double/53 位 10000 次全在 [0,1)、均值 0.4~0.6、bits=24、float/10）三方一致；另探针（9 个引擎的 canonical 双精度/float/long double）gcc==ftlc 逐字节一致；clang 与二者差异来自 clang 用 /usr/include/c++/11 旧 libstdc++ 头（同源不同版本），非 ftlc 差异。",
   notes="case md5 %s agree (double/53, bits24, float/10); probe gcc==ftlc on 9 engines (clang uses c++11 libstdc++ headers -> differs from gcc, not ftlc)"),
 "uniform-int-distribution": dict(feature="uniform_int_distribution", paper="N1933", slug="ui", why="[rand.dist.uni.int] 29.6.8.2.1；在闭区间 [a,b] 上产生均匀整数，替代有模偏差的 rand()%N。",
   docs="numeric/random/uniform_int_distribution.html", verdict="支持",
   basis="case.cpp（1..6 骰子 6000 次全面命中、range/min/max、long long 默认全范围、退化 a==b）；另探针补充 param_type 相等/带 param 调用/reset/各种 result_type 的 min/max（gcc==clang==ftlc）。三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (dice faces, long long full range, a==b); probe param_type/stream/reset agree"),
 "uniform-real-distribution": dict(feature="uniform_real_distribution", paper="N1933", slug="ur", why="[rand.dist.uni.real] 29.6.8.2.2；在 [a,b) 上产生均匀实数连续分布。",
   docs="numeric/random/uniform_real_distribution.html", verdict="支持",
   basis="case.cpp（[0,1) 5000 次半开区间、均值带、负区间、float、param 重设）三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree ([0,1) half-open, negative range, float, reparam); probe stream/reset agree"),
 "random-device": dict(feature="random_device", paper="N1933", slug="rd", why="[rand.device] 29.5.7；提供非确定性均匀随机位生成器（OS 熵源），C++11 正式纳入。",
   docs="numeric/random/random_device.html", verdict="DIFF",
   basis="case.cpp 三方一致（entropy>=0、min=0 max=UINT_MAX、两次输出不全为 0）。DIFF：min_repro_copy.cpp 复制构造 std::random_device（[rand.device] 明确 = delete）gcc/clang 编译拒绝、ftlc 接受并运行（输出 copied ...）；probe_copyability.cpp static_assert(!is_copy_constructible) gcc/clang cc=0、ftlc cc=1。→ known #1080（open，item 3，已含 copy/move 可复制），不新开 issue。另 probe_token.cpp：非法 token 构造 gcc/clang 抛异常（bad-token-threw=1），ftlc 不抛（bad-token-threw=0）——token 语义 implementation-defined（[rand.device]/3-4 的 Throws 也属 implementation-defined 范围；#1080 未列），按能力记录但不单独判 DIFF，不新开。",
   notes="case md5 %s agree; DIFF copy ctor accepted by ftlc (min_repro_copy.cpp, probe_copyability static_assert) -> known #1080 item3 (open); bad token not thrown (impl-defined, noted) no new issue"),
 "linear-congruential-engine": dict(feature="linear_congruential_engine", paper="N1933", slug="lcg", why="[rand.eng.lcong] 29.5.4.2；标准化的线性同余引擎（minstd_rand0/minstd_rand 预定义）。",
   docs="numeric/random/linear_congruential_engine.html", verdict="DIFF",
   basis="case.cpp 三方一致（参数常量、seed=0 当 1、首值 16807、discard、流往返、seed_seq）。DIFF：probe_invalid_params.cpp（a>=m 的非法实例化，[rand.eng.lcong]/3）gcc/clang 拒绝、ftlc 接受 rc=0 → known #1002 item 2；probe_seedseq_2p32.cpp（m=2^32 时 seed_seq k 应为 1，[rand.eng.lcong]/6 产生 4 字）gcc==clang 输出 3820020411 1920232872，ftlc 输出 87908366 439541831 → known #1002 item 1（open）。均不新开 issue。",
   notes="case md5 %s agree; DIFF probe_invalid_params a>=m accepted -> known #1002 item2; DIFF probe_seedseq_2p32 m=2^32 seed_seq k wrong -> known #1002 item1 (both open), no new issue"),
 "mersenne-twister-engine": dict(feature="mersenne_twister_engine", paper="N1933", slug="mt", why="[rand.eng.mers] 29.5.4.3；标准化的梅森旋转引擎（mt19937 等），C++11 要求其逐位序列标准化（可复现）。",
   docs="numeric/random/mersenne_twister_engine.html", verdict="DIFF",
   basis="case.cpp 三方一致（min/max、默认种子 5489 等价、首值 3499211612、state_size 624、discard(10000) 等价、6696 字节流往返恢复、mt19937_64）。DIFF：probe_narrow.cpp 窄无符号型（unsigned short, w=8）实例化 gcc==clang 输出 max=255 130 108 185 3 58，ftlc 输出 max=65535 63611 64862 33047 64867 33754（超出 [0,2^w-1]）→ known #1080（open，item 1），不新开 issue。",
   notes="case md5 %s agree (seed 5489, v1=3499211612, discard, 6696B stream restore); DIFF probe_narrow u16/w8 out of range -> known #1080 item1 (open), no new issue"),
 "subtract-with-carry-engine": dict(feature="subtract_with_carry_engine", paper="N1933", slug="swc", why="[rand.eng.sub] 29.5.4.4；带进位减法引擎，ranlux24_base/ranlux48_base 的基础。",
   docs="numeric/random/subtract_with_carry_engine.html", verdict="DIFF",
   basis="case.cpp 三方一致（min/max、lag 常量 10/24、种子可复现、seed 负值、流往返、discard(100)、ranlux48_base 范围）。DIFF：min_repro_invalid_lags.cpp 实例化 subtract_with_carry_engine<unsigned,24,10,5>（s>r 违反 [rand.eng.sub]/5 0<s<r）gcc/clang 拒绝、ftlc 接受 rc=0 → known #1141（open，item 4 类），不新开 issue。",
   notes="case md5 %s agree (lags, stream restore, discard, ranlux48_base); DIFF min_repro_invalid_lags s>r accepted by ftlc -> known #1141 (open), no new issue"),
 "bernoulli-distribution": dict(feature="bernoulli_distribution", paper="N1933", slug="be", why="[rand.dist.bern.bernoulli] 29.6.8.3.1；伯努利分布（true 概率 p）。",
   docs="numeric/random/bernoulli_distribution.html", verdict="支持", basis="case.cpp（p=0.5 双结果、p=1 全 true、p=0 全 false、min/max、param 重设）+ 探针流序列化/stream-eq/reset/param 相等：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (p .5/1/0, param); probe stream-eq/reset agree"),
 "binomial-distribution": dict(feature="binomial_distribution", paper="N1933", slug="bi", why="[rand.dist.bern.bin] 29.6.8.3.2；二项分布 B(t,p)（n 次独立伯努利成功计数）。",
   docs="numeric/random/binomial_distribution.html", verdict="支持", basis="case.cpp（4000 次范围/均值带、t/p/min/max、t=1、param 重设）+ 探针 p0/p1 边界与 stream-eq/reset：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (mean band, t/p, param); probe p0/p1 boundary agree"),
 "negative-binomial-distribution": dict(feature="negative_binomial_distribution", paper="N1933", slug="nb", why="[rand.dist.bern.negbin] 29.6.8.3.3；负二项分布（成功 k 次前的失败计数）。",
   docs="numeric/random/negative_binomial_distribution.html", verdict="支持", basis="case.cpp（非负/均值带/k、p、min/max、k=1 退化、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (nonneg mean band, k/p, param)"),
 "geometric-distribution": dict(feature="geometric_distribution", paper="N1933", slug="ge", why="[rand.dist.bern.geo] 29.6.8.3.4；几何分布（首次成功前的失败计数）。",
   docs="numeric/random/geometric_distribution.html", verdict="支持", basis="case.cpp（非负/均值带、p、min/max、p 接近 1 时多为 0、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。注意 p=1.0 是 libstdc++ 的 assert 非法参数（gcc 运行 abort），用例改用 p=.999999 以保三方都可运行。",
   notes="case md5 %s agree (mean band, p near 1, param; p=1.0 invalid per libstdc++ assert)"),
 "poisson-distribution": dict(feature="poisson_distribution", paper="N1933", slug="po", why="[rand.dist.pois.poisson] 29.6.8.4.1；泊松分布（单位时间事件数，均值 mean）。",
   docs="numeric/random/poisson_distribution.html", verdict="支持", basis="case.cpp（均值带、nonneg、mean、min/max、大均值 1000 的正态近似路径、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (mean band, large mean 1000, param)"),
 "exponential-distribution": dict(feature="exponential_distribution", paper="N1933", slug="ex", why="[rand.dist.pois.exp] 29.6.8.4.2；指数分布（率 lambda）。",
   docs="numeric/random/exponential_distribution.html", verdict="支持", basis="case.cpp（非负、均值 1/lambda 带、lambda/min、float、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (mean 1/lambda band, lambda, float, param)"),
 "gamma-distribution": dict(feature="gamma_distribution", paper="N1933", slug="ga", why="[rand.dist.pois.gamma] 29.6.8.4.3；伽马分布（形状 alpha、尺度 beta）。",
   docs="numeric/random/gamma_distribution.html", verdict="支持", basis="case.cpp（非负、均值 alpha*beta 带、alpha/beta、alpha<1 分支均值带、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (mean alpha*beta band, alpha<1 branch, param)"),
 "weibull-distribution": dict(feature="weibull_distribution", paper="N1933", slug="we", why="[rand.dist.pois.weibull] 29.6.8.4.4；威布尔分布（形状 a、尺度 b）。",
   docs="numeric/random/weibull_distribution.html", verdict="支持", basis="case.cpp（非负、均值带 ≈0.886、a/b、min、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (mean band 0.886, a/b, param)"),
 "extreme-value-distribution": dict(feature="extreme_value_distribution", paper="N1933", slug="ev", why="[rand.dist.pois.extreme] 29.6.8.4.5；极值分布（Gumbel，位置 a、尺度 b）。",
   docs="numeric/random/extreme_value_distribution.html", verdict="支持", basis="case.cpp（有限值、均值 ≈0.577 带、a/b、平移缩放均值带 ≈11.15、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。",
   notes="case md5 %s agree (Gumbel mean band, shifted 11.15, param)"),
}
STD = {"fe":"[cfenv] 29.3","gc":"[rand.util.canonical] 29.5.6","rd":"[rand.device] 29.5.7","lcg":"[rand.eng.lcong] 29.5.4.2","mt":"[rand.eng.mers] 29.5.4.3","swc":"[rand.eng.sub] 29.5.4.4","db":"[rand.adapt.disc] 29.5.5.2","ib":"[rand.adapt.ibits] 29.5.5.3","so":"[rand.adapt.shuf] 29.5.5.4","ui":"[rand.dist.uni.int] 29.6.8.2.1","ur":"[rand.dist.uni.real] 29.6.8.2.2","be":"[rand.dist.bern.bernoulli] 29.6.8.3.1","bi":"[rand.dist.bern.bin] 29.6.8.3.2","nb":"[rand.dist.bern.negbin] 29.6.8.3.3","ge":"[rand.dist.bern.geo] 29.6.8.3.4","po":"[rand.dist.pois.poisson] 29.6.8.4.1","ex":"[rand.dist.pois.exp] 29.6.8.4.2","ga":"[rand.dist.pois.gamma] 29.6.8.4.3","we":"[rand.dist.pois.weibull] 29.6.8.4.4","ev":"[rand.dist.pois.extreme] 29.6.8.4.5"}
ISO = {"fe":"cfenv.html","db":"rand.adapt.disc.html","ib":"rand.adapt.ibits.html","so":"rand.adapt.shuf.html","gc":"rand.util.canonical.html","rd":"rand.device.html","lcg":"rand.eng.lcong.html","mt":"rand.eng.mers.html","swc":"rand.eng.sub.html"}
ORDER = list(META.keys())

def parse(d):
    s = open(os.path.join(HERE, d, "result.txt")).read()
    out = {}
    for blk in s.split("## ")[1:]:
        name = blk.split("\n")[0].strip()
        r = {}
        for k in ("gcc", "clang", "ftlc"):
            m = re.search(r"^%s\s+cc=(\d+) run=(\S+) stdout=.*md5=(\S+)" % k, blk, re.M)
            r[k] = (int(m.group(1)), m.group(2), m.group(3)) if m else None
        out[name] = r
    return out

def main():
    rows = []
    for d in ORDER:
        m = META[d]; r = parse(d); c = r["case.cpp"]
        gcc_cc, clang_cc, ftlc_cc = c["gcc"][0], c["clang"][0], c["ftlc"][0]
        run_same = "true" if (c["gcc"][1] == c["clang"][1] == c["ftlc"][1] and c["gcc"][2] == c["clang"][2] == c["ftlc"][2]) else "false"
        md5 = c["gcc"][2]
        L = ["# %s — %s" % (d, m["feature"]), "", "**判定：%s**" % m["verdict"], ""]
        L.append("- **规范**：%s；C++11 标准库 Numerics 章节 %s；论文 %s（C++11 随机数库的标准化提案是 N1932 工作稿 + N1933 理由书，fenv 随 C99 纳入 <cfenv>）；cppreference `cpp/%s`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（%s）。" % (m["feature"], STD[m["slug"]], m["paper"], m["docs"], ISO.get(m["slug"], "rand.dist.*.html / rand.device.html")))
        L.append("- **为什么引入**：%s" % m["why"])
        L.append("- **用例**：`case.cpp`（典型用法 + 边界/反例）；本目录其余 `*.cpp` 为探针/最小复现，见 result.txt 的 ## 分节。")
        L.append("- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：gcc_cc=%d clang_cc=%d ftlc_cc=%d；run: gcc=%s clang=%s ftlc=%s；case.cpp stdout md5 gcc=%s clang=%s ftlc=%s（run_same=%s）。" % (gcc_cc, clang_cc, ftlc_cc, c["gcc"][1], c["clang"][1], c["ftlc"][1], c["gcc"][2], c["clang"][2], c["ftlc"][2], run_same))
        L.append("- **判定依据**：%s" % m["basis"])
        if m["verdict"] == "DIFF":
            L.append("- **DIFF 材料**：最小复现与探针 `.cpp` 见本目录；GitHub 查重记录 `dedup-search.txt`；`issue-draft.md`（known issue，不新开）。")
        L.append("- **环境**：" + ENV)
        open(os.path.join(HERE, d, "verdict.md"), "w").write("\n".join(L) + "\n")
        note = (m["notes"] % md5).replace("\t", " ")
        rows.append("\t".join([d, m["feature"], m["paper"], str(gcc_cc), str(clang_cc), str(ftlc_cc), run_same, m["verdict"], note]))
    open(os.path.join(HERE, "batch-result.tsv"), "w").write("\n".join(rows) + "\n")
    print("rows", len(rows))
if __name__ == "__main__":
    main()
