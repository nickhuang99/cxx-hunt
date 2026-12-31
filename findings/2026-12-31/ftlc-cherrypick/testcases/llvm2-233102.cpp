manuel@Hexem(~) cat > t.cpp
template <typename T>
void crasher(T&& fn) noexcept(noexcept([_ = fn] {})) {}
manuel@Hexem(~) clang --analyze -std=c++20 -Xanalyzer -analyzer-checker=optin.performance t.cpp
manuel@Hexem(~) cat > t.cpp
void crasher(auto&& fn) noexcept(noexcept([_ = fn] {})) {}
manuel@Hexem(~) clang --analyze -std=c++20 -Xanalyzer -analyzer-checker=optin.performance t.cpp
PLEASE submit a bug report to https://github.com/Homebrew/homebrew-core/issues and include the crash backtrace and dumped files.
Stack dump:
0.	Program arguments: clang --analyze -std=c++20 -Xanalyzer -analyzer-checker=optin.performance t.cpp
1.	<eof> parser at end of file
 #0 0x0000000115427138 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libLLVM.23.1.dylib+0x147138)
 #1 0x0000000115426874 llvm::sys::CleanupOnSignal(unsigned long) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libLLVM.23.1.dylib+0x146874)
 #2 0x00000001196781f4 (anonymous namespace)::CrashRecoveryContextImpl::HandleCrash(int, unsigned long) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libLLVM.23.1.dylib+0x43981f4)
 #3 0x00000001196782f4 CrashRecoverySignalHandler(int) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libLLVM.23.1.dylib+0x43982f4)
 #4 0x000000019895c144 (/usr/lib/system/libsystem_platform.dylib+0x180898144)
 #5 0x0000000106f99efc clang::ASTContext::getTypeInfoInChars(clang::Type const*) const (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x369efc)
 #6 0x0000000106f99efc clang::ASTContext::getTypeInfoInChars(clang::Type const*) const (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x369efc)
 #7 0x000000010742958c (anonymous namespace)::ItaniumRecordLayoutBuilder::LayoutField(clang::FieldDecl const*, bool) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x7f958c)
 #8 0x000000010741894c clang::ASTContext::getASTRecordLayout(clang::RecordDecl const*) const (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x7e894c)
 #9 0x00000001089d25c4 (anonymous namespace)::PaddingChecker::visitRecord(clang::RecordDecl const*, unsigned long long) const (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1da25c4)
#10 0x00000001089d2324 (anonymous namespace)::PaddingChecker::checkASTDecl(clang::TranslationUnitDecl const*, clang::ento::AnalysisManager&, clang::ento::BugReporter&) const::LocalVisitor::VisitRecordDecl(clang::RecordDecl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1da2324)
#11 0x00000001071463f8 clang::DynamicRecursiveASTVisitorBase<false>::TraverseCXXRecordDecl(clang::CXXRecordDecl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x5163f8)
#12 0x0000000107140448 clang::DynamicRecursiveASTVisitorBase<false>::TraverseDecl(clang::Decl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x510448)
#13 0x000000010714c610 clang::DynamicRecursiveASTVisitorBase<false>::TraverseLambdaExpr(clang::LambdaExpr*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x51c610)
#14 0x0000000108b84158 clang::RecursiveASTVisitor<(anonymous namespace)::Impl<false>>::TraverseStmt(clang::Stmt*, llvm::SmallVectorImpl<llvm::PointerIntPair<clang::Stmt*, 1u, bool, llvm::PointerLikeTypeTraits<clang::Stmt*>, llvm::PointerIntPairInfo<clang::Stmt*, 1u, llvm::PointerLikeTypeTraits<clang::Stmt*>>>>*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1f54158)
#15 0x0000000107150984 clang::DynamicRecursiveASTVisitorBase<false>::TraverseCXXNoexceptExpr(clang::CXXNoexceptExpr*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x520984)
#16 0x0000000108b84158 clang::RecursiveASTVisitor<(anonymous namespace)::Impl<false>>::TraverseStmt(clang::Stmt*, llvm::SmallVectorImpl<llvm::PointerIntPair<clang::Stmt*, 1u, bool, llvm::PointerLikeTypeTraits<clang::Stmt*>, llvm::PointerIntPairInfo<clang::Stmt*, 1u, llvm::PointerLikeTypeTraits<clang::Stmt*>>>>*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1f54158)
#17 0x000000010714d828 clang::DynamicRecursiveASTVisitorBase<false>::TraverseConstantExpr(clang::ConstantExpr*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x51d828)
#18 0x0000000108b84158 clang::RecursiveASTVisitor<(anonymous namespace)::Impl<false>>::TraverseStmt(clang::Stmt*, llvm::SmallVectorImpl<llvm::PointerIntPair<clang::Stmt*, 1u, bool, llvm::PointerLikeTypeTraits<clang::Stmt*>, llvm::PointerIntPairInfo<clang::Stmt*, 1u, llvm::PointerLikeTypeTraits<clang::Stmt*>>>>*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1f54158)
#19 0x000000010715b2a8 clang::DynamicRecursiveASTVisitorBase<false>::TraverseFunctionProtoTypeLoc(clang::FunctionProtoTypeLoc, bool) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x52b2a8)
#20 0x0000000108b845a0 clang::RecursiveASTVisitor<(anonymous namespace)::Impl<false>>::TraverseFunctionHelper(clang::FunctionDecl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1f545a0)
#21 0x0000000107143bf4 clang::DynamicRecursiveASTVisitorBase<false>::TraverseFunctionDecl(clang::FunctionDecl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x513bf4)
#22 0x0000000107140448 clang::DynamicRecursiveASTVisitorBase<false>::TraverseDecl(clang::Decl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x510448)
#23 0x0000000107147e04 clang::DynamicRecursiveASTVisitorBase<false>::TraverseFunctionTemplateDecl(clang::FunctionTemplateDecl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x517e04)
#24 0x0000000107140448 clang::DynamicRecursiveASTVisitorBase<false>::TraverseDecl(clang::Decl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x510448)
#25 0x0000000107141d8c clang::DynamicRecursiveASTVisitorBase<false>::TraverseTranslationUnitDecl(clang::TranslationUnitDecl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x511d8c)
#26 0x0000000107140448 clang::DynamicRecursiveASTVisitorBase<false>::TraverseDecl(clang::Decl*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x510448)
#27 0x00000001096ce70c void clang::ento::check::ASTDecl<clang::TranslationUnitDecl>::_checkDecl<(anonymous namespace)::PaddingChecker>(void*, clang::Decl const*, clang::ento::AnalysisManager&, clang::ento::BugReporter&) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x2a9e70c)
#28 0x00000001088063f8 clang::ento::CheckerManager::runCheckersOnASTDecl(clang::Decl const*, clang::ento::AnalysisManager&, clang::ento::BugReporter&) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1bd63f8)
#29 0x0000000108a7fd30 (anonymous namespace)::AnalysisConsumer::HandleTranslationUnit(clang::ASTContext&) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1e4fd30)
#30 0x0000000106df9ad4 clang::ParseAST(clang::Sema&, bool, bool) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1c9ad4)
#31 0x00000001086a3a50 clang::FrontendAction::Execute() (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1a73a50)
#32 0x0000000108649020 clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1a19020)
#33 0x00000001086fb9a0 clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1acb9a0)
#34 0x0000000102479380 cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/opt/homebrew/Cellar/llvm/23.1.3_2/bin/clang-23+0x100005380)
#35 0x0000000102477508 ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) (/opt/homebrew/Cellar/llvm/23.1.3_2/bin/clang-23+0x100003508)
#36 0x0000000102478c80 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::$_0>(long, llvm::SmallVectorImpl<char const*>&) (/opt/homebrew/Cellar/llvm/23.1.3_2/bin/clang-23+0x100004c80)
#37 0x00000001083351e0 void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const::$_0>(long) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x17051e0)
#38 0x00000001153626dc llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libLLVM.23.1.dylib+0x826dc)
#39 0x0000000108334b60 clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x1704b60)
#40 0x00000001082fe0cc clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x16ce0cc)
#41 0x00000001082fe4cc clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&, bool) const (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x16ce4cc)
#42 0x000000010831b85c clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&) (/opt/homebrew/Cellar/llvm/23.1.3_2/lib/libclang-cpp.23.1.dylib+0x16eb85c)
#43 0x0000000102476484 clang_main(int, char**, llvm::ToolContext const&) (/opt/homebrew/Cellar/llvm/23.1.3_2/bin/clang-23+0x100002484)
#44 0x0000000102480a4c main (/opt/homebrew/Cellar/llvm/23.1.3_2/bin/clang-23+0x10000ca4c)
#45 0x000000019857be80
clang: error: clang frontend command failed due to signal (use -v to see invocation)
Homebrew clang version 23.1.3
Target: arm64-apple-darwin27.0.0
Thread model: posix
InstalledDir: /opt/homebrew/Cellar/llvm/23.1.3_2/bin
Configuration file: /opt/homebrew/Cellar/llvm/23.1.3_2/etc/clang/arm64-apple-darwin27.cfg
clang: note: diagnostic msg: 
********************

PLEASE ATTACH THE FOLLOWING CRASH REPRODUCER FILES TO THE BUG REPORT:
clang: note: diagnostic msg: /var/folders/d9/s7bm406x2nbd73w3j7ycr8vm0000gp/T/t-6f97df.cpp
clang: note: diagnostic msg: /var/folders/d9/s7bm406x2nbd73w3j7ycr8vm0000gp/T/t-6f97df.sh
clang: note: diagnostic msg: Crash backtrace is located in
clang: note: diagnostic msg: /Users/manuel/Library/Logs/DiagnosticReports/clang-23_<YYYY-MM-DD-HHMMSS>_<hostname>.crash
clang: note: diagnostic msg: (choose the .crash file that corresponds to your crash)
clang: note: diagnostic msg: 

********************
fish: Job 1, 'clang --analyze -std=c++20 -Xan…' terminated by signal SIGSEGV (Address boundary error)
