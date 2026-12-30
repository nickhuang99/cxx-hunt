The effect is the same as in #256333: if a thread is stopped there and its stack is unwound with `RtlVirtualUnwind`, Windows doesn't recognize the epilogue and returns a wrong caller. The [x64 Windows ABI](https://learn.microsoft.com/en-us/cpp/build/prolog-and-epilog) allows only `ret` or `jmp` after the pops.

#256337 doesn't fix this, it only moves `vzeroupper`.

MRE on Godbolt: https://godbolt.org/z/eP77W33Gj

### MRE and analysis collected by Claude

`clang --target=x86_64-pc-windows-msvc -O2 -fzero-call-used-regs=used-gpr -S repro.c`

