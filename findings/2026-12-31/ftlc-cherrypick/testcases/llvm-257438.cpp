clang: <llvm-project>/llvm/lib/IR/IRBuilder.cpp:553: llvm::CallInst* llvm::IRBuilderBase::CreateThreadLocalAddress(llvm::Value*): Assertion `isa<GlobalValue>(Ptr) && cast<GlobalValue>(Ptr)->isThreadLocal() && "threadlocal_address only applies to thread local variables."' failed.
PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace and dumped files.
Stack dump:
0.	Program arguments: <llvm-project>/build/bin/clang -O0 -c -fno-crash-diagnostics repro.c -o /dev/null
1.	<eof> parser at end of file
2.	repro.c:3:5: LLVM IR generation of declaration 'get'
3.	repro.c:3:5: Generating code for declaration 'get'
 #0 0x000056123c089019 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (<llvm-project>/build/bin/clang+0x515e019)
 #1 0x000056123c085d0c llvm::sys::RunSignalHandlers() (<llvm-project>/build/bin/clang+0x515ad0c)
 #2 0x000056123c0865c8 llvm::sys::CleanupOnSignal(unsigned long) (<llvm-project>/build/bin/clang+0x515b5c8)
 #3 0x000056123bfb4258 CrashRecoverySignalHandler(int) CrashRecoveryContext.cpp:0:0
 #4 0x00007f5841842520 (/usr/lib/x86_64-linux-gnu/libc.so.6+0x42520)
 #5 0x00007f58418969fc __pthread_kill_implementation ./nptl/pthread_kill.c:44:76
 #6 0x00007f58418969fc __pthread_kill_internal ./nptl/pthread_kill.c:78:10
 #7 0x00007f58418969fc pthread_kill ./nptl/pthread_kill.c:89:10
 #8 0x00007f5841842476 gsignal ./signal/../sysdeps/posix/raise.c:27:6
 #9 0x00007f58418287f3 abort ./stdlib/abort.c:81:7
#10 0x00007f584182871b _nl_load_domain ./intl/loadmsgcat.c:1177:9
#11 0x00007f5841839e96 (/usr/lib/x86_64-linux-gnu/libc.so.6+0x39e96)
#12 0x000056123b87699f llvm::IRBuilderBase::CreateThreadLocalAddress(llvm::Value*) (<llvm-project>/build/bin/clang+0x494b99f)
#13 0x000056123c9b7f2f clang::CodeGen::CodeGenFunction::EmitDeclRefLValue(clang::DeclRefExpr const*) (<llvm-project>/build/bin/clang+0x5a8cf2f)
#14 0x000056123c9c2674 clang::CodeGen::CodeGenFunction::EmitLValueHelper(clang::Expr const*, clang::CodeGen::KnownNonNull_t) (<llvm-project>/build/bin/clang+0x5a97674)
#15 0x000056123c9c30ae void llvm::function_ref<void ()>::callback_fn<clang::CodeGen::CodeGenFunction::EmitLValue(clang::Expr const*, clang::CodeGen::KnownNonNull_t)::'lambda'()>(long) CGExpr.cpp:0:0
#16 0x0000561240f963e5 clang::StackExhaustionHandler::runWithSufficientStackSpace(clang::SourceLocation, llvm::function_ref<void ()>) (<llvm-project>/build/bin/clang+0xa06b3e5)
#17 0x000056123c987b9e clang::CodeGen::CodeGenFunction::EmitLValue(clang::Expr const*, clang::CodeGen::KnownNonNull_t) (<llvm-project>/build/bin/clang+0x5a5cb9e)
#18 0x000056123c9aceb0 clang::CodeGen::CodeGenFunction::EmitCheckedLValue(clang::Expr const*, clang::CodeGen::CodeGenFunction::TypeCheckKind) (<llvm-project>/build/bin/clang+0x5a81eb0)
#19 0x000056123ca16abb (anonymous namespace)::ScalarExprEmitter::EmitLoadOfLValue(clang::Expr const*) CGExprScalar.cpp:0:0
#20 0x000056123ca12c6b (anonymous namespace)::ScalarExprEmitter::Visit(clang::Expr*) CGExprScalar.cpp:0:0
#21 0x000056123ca1729b (anonymous namespace)::ScalarExprEmitter::VisitCastExpr(clang::CastExpr*) CGExprScalar.cpp:0:0
#22 0x000056123ca163cd clang::CodeGen::CodeGenFunction::EmitScalarExpr(clang::Expr const*, bool) (<llvm-project>/build/bin/clang+0x5aeb3cd)
#23 0x000056123c56acd8 clang::CodeGen::CodeGenFunction::EmitReturnStmt(clang::ReturnStmt const&) (<llvm-project>/build/bin/clang+0x563fcd8)
#24 0x000056123c57c61c clang::CodeGen::CodeGenFunction::EmitCompoundStmtWithoutScope(clang::CompoundStmt const&, bool, clang::CodeGen::AggValueSlot) (<llvm-project>/build/bin/clang+0x565161c)
#25 0x000056123c5f66a8 clang::CodeGen::CodeGenFunction::EmitFunctionBody(clang::Stmt const*) (<llvm-project>/build/bin/clang+0x56cb6a8)
#26 0x000056123c60a424 clang::CodeGen::CodeGenFunction::GenerateCode(clang::GlobalDecl, llvm::Function*, clang::CodeGen::CGFunctionInfo const&) (<llvm-project>/build/bin/clang+0x56df424)
#27 0x000056123c674a9a clang::CodeGen::CodeGenModule::EmitGlobalFunctionDefinition(clang::GlobalDecl, llvm::GlobalValue*) (<llvm-project>/build/bin/clang+0x5749a9a)
#28 0x000056123c66e7e5 clang::CodeGen::CodeGenModule::EmitGlobalDefinition(clang::GlobalDecl, llvm::GlobalValue*) (<llvm-project>/build/bin/clang+0x57437e5)
#29 0x000056123c66f163 clang::CodeGen::CodeGenModule::EmitGlobal(clang::GlobalDecl) (<llvm-project>/build/bin/clang+0x5744163)
#30 0x000056123c67a685 clang::CodeGen::CodeGenModule::EmitTopLevelDecl(clang::Decl*) (.part.0) CodeGenModule.cpp:0:0
#31 0x000056123cbbf801 (anonymous namespace)::CodeGeneratorImpl::HandleTopLevelDecl(clang::DeclGroupRef) ModuleBuilder.cpp:0:0
#32 0x000056123cbafb10 clang::BackendConsumer::HandleTopLevelDecl(clang::DeclGroupRef) (<llvm-project>/build/bin/clang+0x5c84b10)
#33 0x000056123e750403 clang::ParseAST(clang::Sema&, bool, bool) (<llvm-project>/build/bin/clang+0x7825403)
#34 0x000056123cf16061 clang::FrontendAction::Execute() (<llvm-project>/build/bin/clang+0x5feb061)
#35 0x000056123ce9d37d clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (<llvm-project>/build/bin/clang+0x5f7237d)
#36 0x000056123cfec8c0 clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (<llvm-project>/build/bin/clang+0x60c18c0)
#37 0x000056123856704a cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (<llvm-project>/build/bin/clang+0x163c04a)
#38 0x000056123855dd2a ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) driver.cpp:0:0
#39 0x000056123855dec3 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::'lambda'(llvm::SmallVectorImpl<char const*>&)>(long, llvm::SmallVectorImpl<char const*>&) driver.cpp:0:0
#40 0x000056123cc3cc9d void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const::'lambda'()>(long) Job.cpp:0:0
#41 0x000056123bfb4640 llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (<llvm-project>/build/bin/clang+0x5089640)
#42 0x000056123cc3daf3 clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const (.part.0) Job.cpp:0:0
#43 0x000056123cbf6977 clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (<llvm-project>/build/bin/clang+0x5ccb977)
#44 0x000056123cbfa624 clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&, bool) const (<llvm-project>/build/bin/clang+0x5ccf624)
#45 0x000056123cc09a04 clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&) (<llvm-project>/build/bin/clang+0x5cdea04)
#46 0x0000561238563524 clang_main(int, char**, llvm::ToolContext const&) (<llvm-project>/build/bin/clang+0x1638524)
#47 0x000056123850e323 main (<llvm-project>/build/bin/clang+0x15e3323)
#48 0x00007f5841829d90 __libc_start_call_main ./csu/../sysdeps/nptl/libc_start_call_main.h:58:16
#49 0x00007f5841829e40 call_init ./csu/../csu/libc-start.c:128:20
#50 0x00007f5841829e40 __libc_start_main ./csu/../csu/libc-start.c:379:5
#51 0x000056123855d355 _start (<llvm-project>/build/bin/clang+0x1632355)
clang: error: clang frontend command failed due to signal (use -v to see invocation)
