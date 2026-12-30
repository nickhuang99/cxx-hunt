`clang -O0 test.ll -o test.exe`, and the same with `-O2`.

**Expected:** exit code 5. **Actual:** exit code 0 here, with `-O0` and with `-O2`.

## Assembly (`-O0`, Windows)

