# cpp/string/basic_string/stof — example expanded (revid 192625, 2026-12-23T22:28:46Z)

Operator asked: cover all accepted floating-point forms, all errors, and the long-digit-string case.

## Accepted forms (per Template:cpp/string/cvt str2float, rev 181409)
decimal · sign/leading whitespace/exponent · hex float `0x1.8p1` · `INF`/`infinity` (case-insensitive)
· `NAN` / `NAN(char_sequence)`. All placed in the example.

## Errors (both thrown by stof/stod/stold)
- invalid_argument: `std::stod("abc")`
- out_of_range: `std::stod("1e400")` (DBL_MAX ≈ 1.8e308)
- long digit strings (measured on 4 compilers, GCC 11.4/16.2 + Clang 14/17):
  - `stof(std::string(200,'9'))`  → out_of_range (≈1e200 > FLT_MAX 3.4e38)
  - `stod(std::string(200,'9'))`  → ok, 1e+200
  - `stod(std::string(1000,'9'))` → out_of_range
  - length itself is unbounded: `stod("000…0001")` with 10000 zeros → ok 1, pos=10001
  - subnormal range `1e-310` → out_of_range (GCC glibc sets ERANGE; clang+libc++ same on godbolt)

## Verification
GCC 11.4/16.2, Clang 14/17: identical output for the example and for a 29-probe edge suite
(empty, whitespace, "+", ".", "1e", "0x", "1.", ".5", "0x1.8", "0x1.8p1", NAN(0x1234),
1e-400, 1e-50, 5000 digits, 1e10000, 0x1p99999, …).
