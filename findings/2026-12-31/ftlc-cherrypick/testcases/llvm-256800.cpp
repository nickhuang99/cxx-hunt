[Run it on Compiler Explorer, trunk, `-O0` beside `-O2`](https://godbolt.org/z/oGr4Yv3Wj), and [the assembly](https://godbolt.org/z/4sT4ns5oq)

## Expected behaviour

The program prints `ok`, as it does with `llc -O0`.

## Actual behaviour

Segmentation fault at `-O1` and `-O2`. `swifttailcc` does the same. The code of `f`:

