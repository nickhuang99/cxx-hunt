<source>:6:13: error: variable has incomplete type 'KT'
    6 | void skep(KT) {}
      |             ^
<source>:4:8: note: forward declaration of 'KT'
    4 | struct KT;
      |        ^
PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace and dumped files.
Stack dump:
0.	Program arguments: /cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24 -cc1 -triple spirv64-unknown-unknown -aux-triple x86_64-unknown-linux-gnu -fsycl-is-device -O2 -sycl-std=2020 -Wspir-compat -emit-llvm -disable-free -clear-ast-before-backend -disable-llvm-verifier -discard-value-names -main-file-name example.cpp -mrelocation-model static -mframe-pointer=all -fmath-errno -ffp-contract=on -fno-rounding-math -fno-verbose-asm -mconstructor-aliases -aux-target-cpu x86-64 -debug-info-kind=constructor -dwarf-version=5 -debugger-tuning=gdb -fdebug-compilation-dir=/app -fcoverage-compilation-dir=/app -resource-dir /cefs/29/298795863076895d237eac8f_clang-trunk-20261025/lib/clang/24 -internal-isystem /cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/../include -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../include/c++/17.0.0 -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../include/c++/17.0.0/x86_64-linux-gnu -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../include/c++/17.0.0/backward -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../include/c++/17.0.0 -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../include/c++/17.0.0/x86_64-linux-gnu -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../include/c++/17.0.0/backward -internal-isystem /cefs/29/298795863076895d237eac8f_clang-trunk-20261025/lib/clang/24/include -internal-isystem /cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/../include/x86_64-unknown-linux-gnu -internal-isystem /usr/local/include -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../x86_64-linux-gnu/include -internal-externc-isystem /usr/include/x86_64-linux-gnu -internal-externc-isystem /include -internal-externc-isystem /usr/include -internal-isystem /cefs/29/298795863076895d237eac8f_clang-trunk-20261025/lib/clang/24/include -internal-isystem /cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/../include/x86_64-unknown-linux-gnu -internal-isystem /usr/local/include -internal-isystem /opt/compiler-explorer/gcc-snapshot/lib/gcc/x86_64-linux-gnu/17.0.0/../../../../x86_64-linux-gnu/include -internal-externc-isystem /usr/include/x86_64-linux-gnu -internal-externc-isystem /include -internal-externc-isystem /usr/include -std=c++17 -fdeprecated-macro -ferror-limit 19 -fgpu-rdc --no-offloadlib -fgnuc-version=4.2.1 -fskip-odr-check-in-gmf -fcxx-exceptions -fexceptions -fcolor-diagnostics -mllvm --x86-asm-syntax=intel -o /tmp/example-9d8720.ll -x c++ <source>
1.	<source>:7:1: current parser token 'void'
2.	<source>:6:15: parsing function body 'skep'
 #0 0x00000000047b5648 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x47b5648)
 #1 0x00000000047b2a8d SignalHandler(int, siginfo_t*, void*) Signals.cpp:0:0
 #2 0x00000000047b2b88 SignalHandlerTerminate(int, siginfo_t*, void*) Signals.cpp:0:0
 #3 0x000070520a245330 (/lib/x86_64-linux-gnu/libc.so.6+0x45330)
 #4 0x0000000008c2b107 clang::SubobjectVisitorBase<llvm::make_const_ptr, (anonymous namespace)::KernelParamsChecker>::traverseRecord(clang::RecordDecl const*) SemaSYCL.cpp:0:0
 #5 0x0000000008c30db4 clang::SemaSYCL::BuildSYCLKernelCallStmt(clang::FunctionDecl*, clang::CompoundStmt*, clang::Expr*) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x8c30db4)
 #6 0x0000000008653a51 clang::Sema::ActOnFinishFunctionBody(clang::Decl*, clang::Stmt*, bool, bool) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x8653a51)
 #7 0x00000000083415b4 clang::Parser::ParseFunctionStatementBody(clang::Decl*, clang::Parser::ParseScope&) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x83415b4)
 #8 0x0000000008221e20 clang::Parser::ParseFunctionDefinition(clang::ParsingDeclarator&, clang::Parser::ParsedTemplateInfo const&, clang::LateParsedAttrList*) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x8221e20)
 #9 0x00000000082730f9 clang::Parser::ParseDeclGroup(clang::ParsingDeclSpec&, clang::DeclaratorContext, clang::ParsedAttributes&, clang::Parser::ParsedTemplateInfo&, clang::SourceLocation*, clang::Parser::ForRangeInit*) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x82730f9)
#10 0x0000000008218d97 clang::Parser::ParseDeclOrFunctionDefInternal(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec&, clang::AccessSpecifier) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x8218d97)
#11 0x0000000008219537 clang::Parser::ParseDeclarationOrFunctionDefinition(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*, clang::AccessSpecifier) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x8219537)
#12 0x0000000008224bc4 clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x8224bc4)
#13 0x0000000008225b37 clang::Parser::ParseTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x8225b37)
#14 0x00000000081ff18a clang::ParseAST(clang::Sema&, bool, bool) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x81ff18a)
#15 0x00000000051867c5 clang::CodeGenAction::ExecuteAction() (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x51867c5)
#16 0x00000000054b6a01 clang::FrontendAction::Execute() (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x54b6a01)
#17 0x0000000005448d55 clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x5448d55)
#18 0x000000000558bb6b clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x558bb6b)
#19 0x0000000001785f78 cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x1785f78)
#20 0x000000000177defb ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) driver.cpp:0:0
#21 0x0000000001780efc clang_main(int, char**, llvm::ToolContext const&) (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x1780efc)
#22 0x00000000016f8403 main (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x16f8403)
#23 0x000070520a22a1ca (/lib/x86_64-linux-gnu/libc.so.6+0x2a1ca)
#24 0x000070520a22a28b __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28b)
#25 0x000000000177d9a5 _start (/cefs/29/298795863076895d237eac8f_clang-trunk-20261025/bin/clang-24+0x177d9a5)
clang++: error: unable to execute command: Segmentation fault (core dumped)
clang++: error: clang frontend command failed with exit code -2 (use -v to see invocation)
Program terminated with signal SIGABRT (6)
Compiler returned: 134
