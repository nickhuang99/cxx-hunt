PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace, preprocessed source, and associated run script.
Stack dump:
0.	Program arguments: /install/bin/clang-19.bolt -cc1 -triple x86_64-unknown-linux-gnu -emit-obj -dumpdir prog- -disable-free -clear-ast-before-backend -disable-llvm-verifier -discard-value-names -main-file-name prog_joined.cpp -mrelocation-model pic -pic-level 2 -pic-is-pie -mframe-pointer=all -fmath-errno -ffp-contract=on -fno-rounding-math -mconstructor-aliases -funwind-tables=2 -target-cpu x86-64 -tune-cpu generic -debug-info-kind=line-tables-only -dwarf-version=5 -debugger-tuning=gdb -fdebug-compilation-dir=/leetcode/user_code/runcode_1791148274.2278383_as8ilJ9N2d_interpret_task -fcoverage-compilation-dir=/leetcode/user_code/runcode_1791148274.2278383_as8ilJ9N2d_interpret_task -resource-dir /install/lib/clang/19 -include-pch precompiled/headers.pch -D asm=error -D JSMN_PARENT_LINKS -internal-isystem /usr/lib/gcc/x86_64-linux-gnu/14/../../../../include/c++/14 -internal-isystem /usr/lib/gcc/x86_64-linux-gnu/14/../../../../include/x86_64-linux-gnu/c++/14 -internal-isystem /usr/lib/gcc/x86_64-linux-gnu/14/../../../../include/c++/14/backward -internal-isystem /install/lib/clang/19/include -internal-isystem /usr/local/include -internal-isystem /usr/lib/gcc/x86_64-linux-gnu/14/../../../../x86_64-linux-gnu/include -internal-externc-isystem /usr/include/x86_64-linux-gnu -internal-externc-isystem /include -internal-externc-isystem /usr/include -O2 -Wno-deprecated -Werror=return-type -Wno-write-strings -Wno-vla-cxx-extension -std=c++23 -fno-gnu-keywords -ftemplate-depth=128 -ferror-limit 1 -fsanitize=address,alignment,array-bounds,bool,builtin,enum,float-cast-overflow,function,integer-divide-by-zero,nonnull-attribute,null,object-size,pointer-overflow,return,returns-nonnull-attribute,shift-base,shift-exponent,signed-integer-overflow,unreachable,vla-bound,vptr -fsanitize-system-ignorelist=/install/lib/clang/19/share/asan_ignorelist.txt -fno-sanitize-memory-param-retval -fsanitize-address-use-after-scope -fsanitize-address-globals-dead-stripping -fno-assume-sane-operator-new -fgnuc-version=4.2.1 -fno-implicit-modules -fskip-odr-check-in-gmf -fcxx-exceptions -fexceptions -vectorize-loops -vectorize-slp -fno-validate-pch -faddrsig -D__GCC_HAVE_DWARF2_CFI_ASM=1 -o /tmp/prog_joined-08fe2b.o -x c++ prog_joined.cpp
1.	<eof> parser at end of file
2.	Per-file LLVM IR generation
 #0 0x000056542dcf70c5 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/install/bin/clang-19.bolt+0x42f70c5)
 #1 0x000056542dcf6d30 llvm::sys::RunSignalHandlers() (/install/bin/clang-19.bolt+0x42f6d30)
 #2 0x000056542dcf703a SignalHandler(int) ld-temp.o:0:0
 #3 0x00007f6088fe7330 (/lib/x86_64-linux-gnu/libc.so.6+0x45330)
 #4 0x000056543006c756 clang::CodeGen::CodeGenTypes::ConvertTypeForMem(clang::QualType) (/install/bin/clang-19.bolt+0x666c756)
 #5 0x000056543024e706 clang::CodeGen::CodeGenModule::GetAddrOfGlobal(clang::GlobalDecl, clang::CodeGen::ForDefinition_t) (/install/bin/clang-19.bolt+0x684e706)
 #6 0x000056543024e511 clang::CodeGen::CodeGenModule::EmitDeferred() (/install/bin/clang-19.bolt+0x684e511)
 #7 0x00005654309664b7 clang::CodeGen::CodeGenModule::Release() (/install/bin/clang-19.bolt+0x6f664b7)
 #8 0x0000565430966372 (anonymous namespace)::CodeGeneratorImpl::HandleTranslationUnit(clang::ASTContext&) ld-temp.o:0:0
 #9 0x00005654303f090a clang::BackendConsumer::HandleTranslationUnit(clang::ASTContext&) (/install/bin/clang-19.bolt+0x69f090a)
#10 0x000056542fed188c clang::ParseAST(clang::Sema&, bool, bool) (/install/bin/clang-19.bolt+0x64d188c)
#11 0x00005654308b0730 clang::FrontendAction::Execute() (/install/bin/clang-19.bolt+0x6eb0730)
#12 0x00005654308b0671 clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (/install/bin/clang-19.bolt+0x6eb0671)
#13 0x00005654308aec96 clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (/install/bin/clang-19.bolt+0x6eaec96)
#14 0x000056543063288a cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/install/bin/clang-19.bolt+0x6c3288a)
#15 0x0000565430631c35 ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&) ld-temp.o:0:0
#16 0x00005654310bdde5 clang_main(int, char**, llvm::ToolContext const&) (.cold.0) bolt-pseudo.o:0:0
#17 0x000056543062fcd2 main (/install/bin/clang-19.bolt+0x6c2fcd2)
#18 0x00007f6088fcc1ca (/lib/x86_64-linux-gnu/libc.so.6+0x2a1ca)
#19 0x00007f6088fcc28b __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28b)
#20 0x000056543059c4ab _start (/install/bin/clang-19.bolt+0x6b9c4ab)
clang++: error: unable to execute command: Segmentation fault (core dumped)
clang++: error: clang frontend command failed due to signal (use -v to see invocation)
clang version 19.1.3 (https://ghp.ci/https://github.com/llvm/llvm-project.git ab51eccf88f5321e7c60591c5546b254b6afab99)
Target: x86_64-unknown-linux-gnu
Thread model: posix
InstalledDir: /install/bin
clang++: note: diagnostic msg:
********************

PLEASE ATTACH THE FOLLOWING FILES TO THE BUG REPORT:
Preprocessed source(s) and associated run script(s) are located at:
clang++: note: diagnostic msg: /tmp/prog_joined-fd1117.cpp
clang++: note: diagnostic msg: /tmp/prog_joined-fd1117.sh
clang++: note: diagnostic msg:

********************
