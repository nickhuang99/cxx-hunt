Assertion failed: (TokNo < getNumConcatenated() && "Invalid byte number!"), function getLocationOfByte, file Expr.cpp, line 1361.
PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace and dumped files.
Stack dump:
0.	Program arguments: clang --target=s390x-ibm-zos -fsyntax-only asmdiag.c 
1.	test1.c:3:38: current parser token ';'
2.	test1.c:1:20: parsing function body 'f'
3.	test1.c:1:20: in compound statement ('{}')
 #0 0x0000000103843680 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/Users/abhina/build/bin/clang-22+0x102e73680)
 #1 0x0000000103840c38 llvm::sys::RunSignalHandlers() (/Users/abhina/build/bin/clang-22+0x102e70c38)
 #2 0x0000000103842480 llvm::sys::CleanupOnSignal(unsigned long) (/Users/abhina/build/bin/clang-22+0x102e72480)
 #3 0x000000010377c2b8 CrashRecoverySignalHandler(int) (/Users/abhina/build/bin/clang-22+0x102dac2b8)
 #4 0x00000001989c8624 (/usr/lib/system/libsystem_platform.dylib+0x1804ac624)
 #5 0x000000019898e88c (/usr/lib/system/libsystem_pthread.dylib+0x18047288c)
 #6 0x0000000198897c60 (/usr/lib/system/libsystem_c.dylib+0x18037bc60)
 #7 0x0000000198896eec (/usr/lib/system/libsystem_c.dylib+0x18037aeec)
 #8 0x0000000107ed079c clang::StringLiteral::getLocationOfByte(unsigned int, clang::SourceManager const&, clang::LangOptions const&, clang::TargetInfo const&, unsigned int*, unsigned int*) const (.cold.7) (/Users/abhina/build/bin/clang-22+0x10750079c)
 #9 0x0000000107343134 clang::StringLiteral::getLocationOfByte(unsigned int, clang::SourceManager const&, clang::LangOptions const&, clang::TargetInfo const&, unsigned int*, unsigned int*) const (/Users/abhina/build/bin/clang-22+0x106973134)
#10 0x0000000106c50198 clang::Sema::ActOnGCCAsmStmt(clang::SourceLocation, bool, bool, unsigned int, unsigned int, clang::IdentifierInfo**, llvm::MutableArrayRef<clang::Expr*>, llvm::MutableArrayRef<clang::Expr*>, clang::Expr*, llvm::MutableArrayRef<clang::Expr*>, unsigned int, clang::SourceLocation) (/Users/abhina/build/bin/clang-22+0x106280198)
#11 0x000000010664bde4 clang::Parser::ParseAsmStatement(bool&) (/Users/abhina/build/bin/clang-22+0x105c7bde4)
#12 0x000000010663bc00 clang::Parser::ParseStatementOrDeclarationAfterAttributes(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, clang::ParsedAttributes&, clang::ParsedAttributes&, clang::LabelDecl*) (/Users/abhina/build/bin/clang-22+0x105c6bc00)
#13 0x0000000106639d3c clang::Parser::ParseStatementOrDeclaration(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, clang::LabelDecl*) (/Users/abhina/build/bin/clang-22+0x105c69d3c)
#14 0x0000000106645748 clang::Parser::ParseCompoundStatementBody(bool) (/Users/abhina/build/bin/clang-22+0x105c75748)
#15 0x0000000106647140 clang::Parser::ParseFunctionStatementBody(clang::Decl*, clang::Parser::ParseScope&) (/Users/abhina/build/bin/clang-22+0x105c77140)
#16 0x00000001066636b4 clang::Parser::ParseFunctionDefinition(clang::ParsingDeclarator&, clang::Parser::ParsedTemplateInfo const&, clang::LateParsedAttrList*) (/Users/abhina/build/bin/clang-22+0x105c936b4)
#17 0x0000000106577250 clang::Parser::ParseDeclGroup(clang::ParsingDeclSpec&, clang::DeclaratorContext, clang::ParsedAttributes&, clang::Parser::ParsedTemplateInfo&, clang::SourceLocation*, clang::Parser::ForRangeInit*) (/Users/abhina/build/bin/clang-22+0x105ba7250)
#18 0x0000000106662874 clang::Parser::ParseDeclOrFunctionDefInternal(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec&, clang::AccessSpecifier) (/Users/abhina/build/bin/clang-22+0x105c92874)
#19 0x00000001066621d8 clang::Parser::ParseDeclarationOrFunctionDefinition(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*, clang::AccessSpecifier) (/Users/abhina/build/bin/clang-22+0x105c921d8)
#20 0x0000000106661298 clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) (/Users/abhina/build/bin/clang-22+0x105c91298)
#21 0x000000010665efc4 clang::Parser::ParseTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) (/Users/abhina/build/bin/clang-22+0x105c8efc4)
#22 0x000000010665ea28 clang::Parser::ParseFirstTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) (/Users/abhina/build/bin/clang-22+0x105c8ea28)
#23 0x000000010655a250 clang::ParseAST(clang::Sema&, bool, bool) (/Users/abhina/build/bin/clang-22+0x105b8a250)
#24 0x00000001044aced8 clang::FrontendAction::Execute() (/Users/abhina/build/bin/clang-22+0x103adced8)
#25 0x000000010443a614 clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (/Users/abhina/build/bin/clang-22+0x103a6a614)
#26 0x000000010452895c clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (/Users/abhina/build/bin/clang-22+0x103b5895c)
#27 0x00000001009d67fc cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/Users/abhina/build/bin/clang-22+0x1000067fc)
#28 0x00000001009d49e8 ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) (/Users/abhina/build/bin/clang-22+0x1000049e8)
#29 0x00000001009d6290 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::$_0>(long, llvm::SmallVectorImpl<char const*>&) (/Users/abhina/build/bin/clang-22+0x100006290)
#30 0x0000000104279b6c void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const::$_0>(long) (/Users/abhina/build/bin/clang-22+0x1038a9b6c)
#31 0x000000010377bfb0 llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (/Users/abhina/build/bin/clang-22+0x102dabfb0)
#32 0x00000001042794d8 clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const (/Users/abhina/build/bin/clang-22+0x1038a94d8)
#33 0x00000001042403dc clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (/Users/abhina/build/bin/clang-22+0x1038703dc)
#34 0x0000000104240b74 clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&, bool) const (/Users/abhina/build/bin/clang-22+0x103870b74)
#35 0x0000000104260184 clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&) (/Users/abhina/build/bin/clang-22+0x103890184)
#36 0x00000001009d3ab0 clang_main(int, char**, llvm::ToolContext const&) (/Users/abhina/build/bin/clang-22+0x100003ab0)
#37 0x00000001009e09e4 main (/Users/abhina/build/bin/clang-22+0x1000109e4)
#38 0x00000001985eeb98
clang: error: clang frontend command failed due to signal (use -v to see invocation)
clang version 24.0.0git (git@github.com:llvm/llvm-project.git 0f9087ea68864b75a8e472cb05ea4b610a34542a)
Target: s390x-ibm-zos
Thread model: posix
InstalledDir: /Users/abhina/build/bin
Build config: +assertions
clang: note: diagnostic msg:
********************

PLEASE ATTACH THE FOLLOWING CRASH REPRODUCER FILES TO THE BUG REPORT:
clang: note: diagnostic msg: /var/folders/wz/xcfxqqbx34vbl9p_1mj4krg80000gn/T/test1-cfee97.c
clang: note: diagnostic msg: /var/folders/wz/xcfxqqbx34vbl9p_1mj4krg80000gn/T/test1-cfee97.sh
clang: note: diagnostic msg: Crash backtrace is located in
clang: note: diagnostic msg: /Users/abhina/Library/Logs/DiagnosticReports/clang-22_<YYYY-MM-DD-HHMMSS>_<hostname>.crash
clang: note: diagnostic msg: (choose the .crash file that corresponds to your crash)
clang: note: diagnostic msg:
