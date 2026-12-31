# wave-4 段 3/3 补跑汇总 — lib-169 / lib-170 / lib-171 / lib-172（80 行 not_run → 80 行真判定）

- 环境：ftlc 0.5.9 official (/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux, FTLC_NOCACHE=1) / gcc 16.2.0 (/mnt/sda1/gccdev/install/bin/g++, LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64) / clang 22.1.8 (/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++, gcc 16.2.0 libstdc++ 头) / -std=c++11 -O0
- 方法：逐 slug 三方编译+运行，输出 md5 三方一致 → 支持；不等 → DIFF（本次 0 例）；三方同拒 → 拒绝（本次 0 例）。
- 脚本：`tasks/wave4-lib169-172-run.py`（读已有 case.cpp + batch-result.tsv 的 feature/paper + pages.tsv 的 page，重跑三方并回写 9 列 TSV / result.txt / verdict.md）。
- 修正 2 处 case 生成缺陷（该批 case.cpp 在 wave-2 产出时因模板转义带了字面 `\\n`，printf 会打印反斜杠 n）：
  - lib-169 04..15, 18, 19（14 例）、lib-172 03,04,06,07,08（5 例）：字面 `\\n` → `\n`，重跑。
  - lib-169 16-numeric-complex-conj：`double r = std::conj(3.0);` 在 C++11 下 `std::conj(double)` 返回 `std::complex<double>`（C++11 起合例共轭重载），三方同报错（gcc/clang/ftlc cc=1）→ 判「拒绝」是 case 写错；改为 `std::complex<double> r = std::conj(3.0);` 重跑，三方 cc=0 run=0 md5 一致 → 支持。
- 结果：80/80 支持（cc=0 run=0，三方 stdout md5 相同）；0 DIFF，0 拒绝，0 ftlc-unsupported，0 行残留 not_run/99/124。

## lib-169（20 行，全部 wave-4 段 3/3 补跑）

| slug | feature | gcc cc | clang cc | ftlc cc | run_same | verdict | 输出 |
|---|---|---|---|---|---|---|---|
| 01-named-req-valueswappable | ValueSwappable | 0 | 0 | 0 | true | 支持 | `3 2 1` |
| 02-numeric | Numerics library (index) | 0 | 0 | 0 | true | 支持 | `s=10 ip=30` |
| 03-numeric | Numerics library (index) | 0 | 0 | 0 | true | 支持 | `s=10 ip=30` |
| 04-numeric-complex-acos | std::acos(std::complex) | 0 | 0 | 0 | true | 支持 | `re=1.069187473519 im=-0.281396056245` |
| 05-numeric-complex-acos | std::acos(std::complex) | 0 | 0 | 0 | true | 支持 | `re=1.069187473519 im=-0.281396056245` |
| 06-numeric-complex-acosh | std::acosh(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.281396056245 im=1.069187473519` |
| 07-numeric-complex-acosh | std::acosh(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.281396056245 im=1.069187473519` |
| 08-numeric-complex-asin | std::asin(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.501608853276 im=0.281396056245` |
| 09-numeric-complex-asin | std::asin(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.501608853276 im=0.281396056245` |
| 10-numeric-complex-asinh | std::asinh(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.492675683421 im=0.224328452635` |
| 11-numeric-complex-asinh | std::asinh(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.492675683421 im=0.224328452635` |
| 12-numeric-complex-atan | std::atan(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.484254490330 im=0.200586618131` |
| 13-numeric-complex-atan | std::atan(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.484254490330 im=0.200586618131` |
| 14-numeric-complex-atanh | std::atanh(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.500370000053 im=0.314398143208` |
| 15-numeric-complex-atanh | std::atanh(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.500370000053 im=0.314398143208` |
| 16-numeric-complex-conj | std::conj(std::complex) | 0 | 0 | 0 | true | 支持 | `re=1.500000000000 im=2.500000000000 rr=3.000000000000 ri=-0.000000000000` |
| 17-numeric-complex-proj | std::proj(std::complex) | 0 | 0 | 0 | true | 支持 | `re=1.000000000000 im=2.000000000000 inf_re=inf inf_im=0.000000000000` |
| 18-numeric-complex-tan | std::tan(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.504500702699 im=0.312420692503` |
| 19-numeric-complex-tanh | std::tanh(std::complex) | 0 | 0 | 0 | true | 支持 | `re=0.485487281024 im=0.198055449951` |
| 20-numeric-fenv-fe-dfl-env | FE_DFL_ENV | 0 | 0 | 0 | true | 支持 | `get=0 set_dfl=0 ok=1` |

## lib-170（20 行，全部 wave-4 段 3/3 补跑）

| slug | feature | gcc cc | clang cc | ftlc cc | run_same | verdict | 输出 |
|---|---|---|---|---|---|---|---|
| 01-numeric-fenv-fe-exceptions | FE_DIVBYZERO / FE_INEXACT / FE_INVALID / FE_OVERFLOW / FE_UNDERFLOW / FE_ALL_EXCEPT | 0 | 0 | 0 | true | 支持 | `got=1 clear=1` |
| 02-numeric-fenv-fe-round | FE_DOWNWARD / FE_TONEAREST / FE_TOWARDZERO / FE_UPWARD | 0 | 0 | 0 | true | 支持 | `up=1 down=1 default_nearest=1` |
| 03-numeric-fenv-feclearexcept | std::feclearexcept | 0 | 0 | 0 | true | 支持 | `rc=0 before=1 after=0` |
| 04-numeric-fenv-feenv | std::fegetenv / std::fesetenv | 0 | 0 | 0 | true | 支持 | `get=0 set=0 restored=1` |
| 05-numeric-fenv-feexceptflag | std::fegetexceptflag / std::fesetexceptflag | 0 | 0 | 0 | true | 支持 | `get=0 set=0 restored=1` |
| 06-numeric-fenv-feholdexcept | std::feholdexcept | 0 | 0 | 0 | true | 支持 | `rc=0 cleared=1 restored=1` |
| 07-numeric-fenv-feraiseexcept | std::feraiseexcept | 0 | 0 | 0 | true | 支持 | `rc=0 both=1` |
| 08-numeric-fenv-feround | std::fegetround / std::fesetround | 0 | 0 | 0 | true | 支持 | `towardzero=1 restored=1` |
| 09-numeric-fenv-fetestexcept | std::fetestexcept | 0 | 0 | 0 | true | 支持 | `underflow_only=1 none=0` |
| 10-numeric-fenv-feupdateenv | std::feupdateenv | 0 | 0 | 0 | true | 支持 | `rc=0 inexact_kept=1` |
| 11-numeric-math-acos | std::acos | 0 | 0 | 0 | true | 支持 | `acos=1.047197551197` |
| 12-numeric-math-acosh | std::acosh | 0 | 0 | 0 | true | 支持 | `acosh=1.316957896925` |
| 13-numeric-math-acosh | std::acosh | 0 | 0 | 0 | true | 支持 | `acosh=1.316957896925` |
| 14-numeric-math-asin | std::asin | 0 | 0 | 0 | true | 支持 | `asin=0.523598775598` |
| 15-numeric-math-asinh | std::asinh | 0 | 0 | 0 | true | 支持 | `asinh=1.443635475179` |
| 16-numeric-math-asinh | std::asinh | 0 | 0 | 0 | true | 支持 | `asinh=1.443635475179` |
| 17-numeric-math-atan | std::atan | 0 | 0 | 0 | true | 支持 | `atan=0.463647609001` |
| 18-numeric-math-atan2 | std::atan2, std::atan2f, std::atan2l | 0 | 0 | 0 | true | 支持 | `q1=0.463647609001 q2=2.677945044589` |
| 19-numeric-math-atanh | std::atanh | 0 | 0 | 0 | true | 支持 | `atanh=0.549306144334` |
| 20-numeric-math-atanh | std::atanh | 0 | 0 | 0 | true | 支持 | `atanh=0.549306144334` |

## lib-171（20 行，全部 wave-4 段 3/3 补跑）

| slug | feature | gcc cc | clang cc | ftlc cc | run_same | verdict | 输出 |
|---|---|---|---|---|---|---|---|
| 01-numeric-math-cbrt | std::cbrt | 0 | 0 | 0 | true | 支持 | `cbrt=1.259921049895` |
| 02-numeric-math-cbrt | std::cbrt | 0 | 0 | 0 | true | 支持 | `cbrt=1.259921049895` |
| 03-numeric-math-copysign | std::copysign, std::copysignf, std::copysignl | 0 | 0 | 0 | true | 支持 | `a=-2.000000000000 signbit_a=1 b=3.000000000000` |
| 04-numeric-math-copysign | std::copysign, std::copysignf, std::copysignl | 0 | 0 | 0 | true | 支持 | `a=-2.000000000000 signbit_a=1 b=3.000000000000` |
| 05-numeric-math-cos | std::cos | 0 | 0 | 0 | true | 支持 | `cos=0.877582561890` |
| 06-numeric-math-cosh | std::cosh | 0 | 0 | 0 | true | 支持 | `cosh=1.127625965206` |
| 07-numeric-math-div | std::div, std::ldiv, std::lldiv, std::imaxdiv | 0 | 0 | 0 | true | 支持 | `d=3/2 l=3/2 ll=3/2` |
| 08-numeric-math-div | std::div, std::ldiv, std::lldiv, std::imaxdiv | 0 | 0 | 0 | true | 支持 | `d=3/2 l=3/2 ll=3/2` |
| 09-numeric-math-div | std::div, std::ldiv, std::lldiv, std::imaxdiv | 0 | 0 | 0 | true | 支持 | `d=3/2 l=3/2 ll=3/2` |
| 10-numeric-math-div | std::div, std::ldiv, std::lldiv, std::imaxdiv | 0 | 0 | 0 | true | 支持 | `d=3/2 l=3/2 ll=3/2` |
| 11-numeric-math-div | std::div, std::ldiv, std::lldiv, std::imaxdiv | 0 | 0 | 0 | true | 支持 | `d=3/2 l=3/2 ll=3/2` |
| 12-numeric-math-erf | std::erf | 0 | 0 | 0 | true | 支持 | `erf=0.520499877813` |
| 13-numeric-math-erf | std::erf | 0 | 0 | 0 | true | 支持 | `erf=0.520499877813` |
| 14-numeric-math-erfc | std::erfc | 0 | 0 | 0 | true | 支持 | `erfc=0.479500122187` |
| 15-numeric-math-erfc | std::erfc | 0 | 0 | 0 | true | 支持 | `erfc=0.479500122187` |
| 16-numeric-math-fpclassify | std::fpclassify | 0 | 0 | 0 | true | 支持 | `zero=1 normal=1 inf=1 nan=1` |
| 17-numeric-math-frexp | std::frexp | 0 | 0 | 0 | true | 支持 | `m=0.500000000000 e=4` |
| 18-numeric-math-hypot | std::hypot | 0 | 0 | 0 | true | 支持 | `hypot=5.000000000000` |
| 19-numeric-math-hypot | std::hypot | 0 | 0 | 0 | true | 支持 | `hypot=5.000000000000` |
| 20-numeric-math-ilogb | std::ilogb | 0 | 0 | 0 | true | 支持 | `ilogb=3` |

## lib-172（20 行，全部 wave-4 段 3/3 补跑）

| slug | feature | gcc cc | clang cc | ftlc cc | run_same | verdict | 输出 |
|---|---|---|---|---|---|---|---|
| 01-numeric-math-ilogb | std::ilogb | 0 | 0 | 0 | true | 支持 | `ilogb=3` |
| 02-numeric-math-isfinite | std::isfinite | 0 | 0 | 0 | true | 支持 | `one=1 inf=0 nan=0` |
| 03-numeric-math-isgreater | std::isgreater | 0 | 0 | 0 | true | 支持 | `isgreater_eq=0 nan=0 eq2=0` |
| 04-numeric-math-isgreaterequal | std::isgreaterequal | 0 | 0 | 0 | true | 支持 | `isgreaterequal_eq=1 nan=0 eq2=1` |
| 05-numeric-math-isinf | std::isinf | 0 | 0 | 0 | true | 支持 | `inf=1 one=0 nan=0` |
| 06-numeric-math-isless | std::isless | 0 | 0 | 0 | true | 支持 | `isless_eq=0 nan=0 eq2=0` |
| 07-numeric-math-islessequal | std::islessequal | 0 | 0 | 0 | true | 支持 | `islessequal_eq=1 nan=0 eq2=1` |
| 08-numeric-math-islessgreater | std::islessgreater | 0 | 0 | 0 | true | 支持 | `islessgreater_eq=0 nan=0 eq2=0` |
| 09-numeric-math-isnan | std::isnan | 0 | 0 | 0 | true | 支持 | `nan=1 one=0` |
| 10-numeric-math-isnormal | std::isnormal | 0 | 0 | 0 | true | 支持 | `one=1 zero=0 inf=0` |
| 11-numeric-math-isunordered | std::isunordered | 0 | 0 | 0 | true | 支持 | `nn=0 nan=1` |
| 12-numeric-math-ldexp | std::ldexp | 0 | 0 | 0 | true | 支持 | `ldexp=6.000000000000` |
| 13-numeric-math-ldexp | std::ldexp | 0 | 0 | 0 | true | 支持 | `ldexp=6.000000000000` |
| 14-numeric-math-lgamma | std::lgamma | 0 | 0 | 0 | true | 支持 | `lgamma=-0.120782237635` |
| 15-numeric-math-lgamma | std::lgamma | 0 | 0 | 0 | true | 支持 | `lgamma=-0.120782237635` |
| 16-numeric-math-logb | std::logb | 0 | 0 | 0 | true | 支持 | `logb=3.000000000000` |
| 17-numeric-math-logb | std::logb | 0 | 0 | 0 | true | 支持 | `logb=3.000000000000` |
| 18-numeric-math-modf | std::modf | 0 | 0 | 0 | true | 支持 | `ip=2.000000000000 fp=0.750000000000` |
| 19-numeric-math-modf | std::modf | 0 | 0 | 0 | true | 支持 | `ip=2.000000000000 fp=0.750000000000` |
| 20-numeric-math-nearbyint | std::nearbyint, std::nearbyintf, std::nearbyintl | 0 | 0 | 0 | true | 支持 | `a=2.000000000000 b=-2.000000000000` |
