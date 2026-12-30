# 10-header-numbers - header/numbers

**判定：支持**

- **feature**：header/numbers（P0631R8）
- **page**：cppreference `en/cpp/header/numbers.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/numbers.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | df9174d14985 | `pi=3.1415926536\npif=3.1415927 pid=3.141592653589793\ne=2.7182818285 phi=1.6180339887\nln2=0.6931471806 ln10=2.3025850930\nsqrt2=1.4142135624 sqrt3=1.7320508076\ninv` |
| clang | 0 | 0 | df9174d14985 | `pi=3.1415926536\npif=3.1415927 pid=3.141592653589793\ne=2.7182818285 phi=1.6180339887\nln2=0.6931471806 ln10=2.3025850930\nsqrt2=1.4142135624 sqrt3=1.7320508076\ninv` |
| ftlc | 0 | 0 | df9174d14985 | `pi=3.1415926536\npif=3.1415927 pid=3.141592653589793\ne=2.7182818285 phi=1.6180339887\nln2=0.6931471806 ln10=2.3025850930\nsqrt2=1.4142135624 sqrt3=1.7320508076\ninv` |
- **三方同输出**：true
- **备注**：<numbers>: pi/pi_v<float>/pi_v<double>/e/phi/ln2/ln10/sqrt2/sqrt3/inv_pi/inv_sqrtpi/egamma, static_assert range, sizeof(pi)==8.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
