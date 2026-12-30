clang++: /root/llvm-project/llvm/tools/clang/lib/AST/Expr.cpp:119: const clang::Expr* clang::Expr::skipRValueSubobjectAdjustments(llvm::SmallVectorImpl<const clang::Expr*>&, llvm::SmallVectorImpl<clang::SubobjectAdjustment>&) const: Assertion `BO->getRHS()->isPRValue()' failed.
PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace and dumped files.
Stack dump:
0.	Program arguments: /opt/compiler-explorer/clang-assertions-trunk/bin/clang++ -g -o /app/output.s -mllvm --x86-asm-syntax=intel -fno-verbose-asm -S --gcc-toolchain=/opt/compiler-explorer/gcc-snapshot -fcolor-diagnostics -fno-crash-diagnostics -fsyntax-only <source>
1.	<source>:5:15: current parser token ';'
2.	<source>:3:46: parsing function body 'f'
3.	<source>:3:46: in compound statement ('{}')
 #0 0x0000000005189be8 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5189be8)
 #1 0x0000000005186e44 llvm::sys::RunSignalHandlers() (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5186e44)
 #2 0x000000000518747c llvm::sys::CleanupOnSignal(unsigned long) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x518747c)
 #3 0x00000000050bbd68 CrashRecoverySignalHandler(int) CrashRecoveryContext.cpp:0:0
 #4 0x00007bc6e1645330 (/lib/x86_64-linux-gnu/libc.so.6+0x45330)
 #5 0x00007bc6e169e8fc pthread_kill (/lib/x86_64-linux-gnu/libc.so.6+0x9e8fc)
 #6 0x00007bc6e164527e raise (/lib/x86_64-linux-gnu/libc.so.6+0x4527e)
 #7 0x00007bc6e16288ff abort (/lib/x86_64-linux-gnu/libc.so.6+0x288ff)
 #8 0x00007bc6e162881b (/lib/x86_64-linux-gnu/libc.so.6+0x2881b)
 #9 0x00007bc6e163b517 (/lib/x86_64-linux-gnu/libc.so.6+0x3b517)
#10 0x0000000009ced398 clang::Expr::skipRValueSubobjectAdjustments(llvm::SmallVectorImpl<clang::Expr const*>&, llvm::SmallVectorImpl<clang::SubobjectAdjustment>&) const (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x9ced398)
#11 0x0000000008820861 clang::sema::visitLocalsRetainedByReferenceBinding(llvm::SmallVectorImpl<clang::sema::(anonymous namespace)::IndirectLocalPathEntry>&, clang::Expr*, clang::sema::(anonymous namespace)::ReferenceKind, llvm::function_ref<bool (llvm::SmallVectorImpl<clang::sema::(anonymous namespace)::IndirectLocalPathEntry>&, clang::Expr*, clang::sema::(anonymous namespace)::ReferenceKind)>) CheckExprLifetime.cpp:0:0
#12 0x00000000088213b6 clang::sema::visitLocalsRetainedByReferenceBinding(llvm::SmallVectorImpl<clang::sema::(anonymous namespace)::IndirectLocalPathEntry>&, clang::Expr*, clang::sema::(anonymous namespace)::ReferenceKind, llvm::function_ref<bool (llvm::SmallVectorImpl<clang::sema::(anonymous namespace)::IndirectLocalPathEntry>&, clang::Expr*, clang::sema::(anonymous namespace)::ReferenceKind)>) CheckExprLifetime.cpp:0:0
#13 0x00000000088217b0 clang::sema::checkExprLifetimeImpl(clang::Sema&, clang::InitializedEntity const*, clang::InitializedEntity const*, clang::sema::(anonymous namespace)::LifetimeKind, clang::sema::AssignedEntity const*, clang::sema::CapturingEntity const*, clang::Expr*) CheckExprLifetime.cpp:0:0
#14 0x0000000008821b9a clang::sema::checkInitLifetime(clang::Sema&, clang::InitializedEntity const&, clang::Expr*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x8821b9a)
#15 0x00000000081f6143 clang::InitializationSequence::Perform(clang::Sema&, clang::InitializedEntity const&, clang::InitializationKind const&, llvm::MutableArrayRef<clang::Expr*>, clang::QualType*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x81f6143)
#16 0x0000000007ef64a7 clang::Sema::AddInitializerToDecl(clang::Decl*, clang::Expr*, bool) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7ef64a7)
#17 0x0000000007ae2601 clang::Parser::ParseDeclarationAfterDeclaratorAndAttributes(clang::Declarator&, clang::Parser::ParsedTemplateInfo const&, clang::Parser::ForRangeInit*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7ae2601)
#18 0x0000000007b032a2 clang::Parser::ParseDeclGroup(clang::ParsingDeclSpec&, clang::DeclaratorContext, clang::ParsedAttributes&, clang::Parser::ParsedTemplateInfo&, clang::SourceLocation*, clang::Parser::ForRangeInit*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7b032a2)
#19 0x0000000007b047de clang::Parser::ParseSimpleDeclaration(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&, clang::ParsedAttributes&, bool, clang::Parser::ForRangeInit*, clang::SourceLocation*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7b047de)
#20 0x0000000007b04cbc clang::Parser::ParseDeclaration(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&, clang::ParsedAttributes&, clang::SourceLocation*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7b04cbc)
#21 0x0000000007bb82d4 clang::Parser::ParseStatementOrDeclarationAfterAttributes(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, clang::ParsedAttributes&, clang::ParsedAttributes&, llvm::ArrayRef<clang::LabelDecl*>) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7bb82d4)
#22 0x0000000007bb8b9e clang::Parser::ParseStatementOrDeclaration(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, llvm::ArrayRef<clang::LabelDecl*>) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7bb8b9e)
#23 0x0000000007bc12bb clang::Parser::ParseCompoundStatementBody(bool, bool*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7bc12bb)
#24 0x0000000007bc1b1c clang::Parser::ParseFunctionStatementBody(clang::Decl*, clang::Parser::ParseScope&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7bc1b1c)
#25 0x0000000007ab7c7e clang::Parser::ParseFunctionDefinition(clang::ParsingDeclarator&, clang::Parser::ParsedTemplateInfo const&, clang::LateParsedAttrList*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7ab7c7e)
#26 0x0000000007b03df2 clang::Parser::ParseDeclGroup(clang::ParsingDeclSpec&, clang::DeclaratorContext, clang::ParsedAttributes&, clang::Parser::ParsedTemplateInfo&, clang::SourceLocation*, clang::Parser::ForRangeInit*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7b03df2)
#27 0x0000000007bcd1f0 clang::Parser::ParseDeclarationAfterTemplate(clang::DeclaratorContext, clang::Parser::ParsedTemplateInfo&, clang::ParsingDeclRAIIObject&, clang::SourceLocation&, clang::ParsedAttributes&, clang::AccessSpecifier) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7bcd1f0)
#28 0x0000000007bda7a3 clang::Parser::ParseTemplateDeclarationOrSpecialization(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&, clang::AccessSpecifier) (.part.0) ParseTemplate.cpp:0:0
#29 0x0000000007bdab9a clang::Parser::ParseDeclarationStartingWithTemplate(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7bdab9a)
#30 0x0000000007b04e60 clang::Parser::ParseDeclaration(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&, clang::ParsedAttributes&, clang::SourceLocation*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7b04e60)
#31 0x0000000007ab8f90 clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7ab8f90)
#32 0x0000000007ab9e65 clang::Parser::ParseTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7ab9e65)
#33 0x0000000007a95e51 clang::ParseAST(clang::Sema&, bool, bool) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x7a95e51)
#34 0x0000000005fcf828 clang::FrontendAction::Execute() (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5fcf828)
#35 0x0000000005f5ad5d clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5f5ad5d)
#36 0x00000000060a6a78 clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x60a6a78)
#37 0x0000000001824068 cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x1824068)
#38 0x000000000181a3ba ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) driver.cpp:0:0
#39 0x000000000181a543 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::'lambda'(llvm::SmallVectorImpl<char const*>&)>(long, llvm::SmallVectorImpl<char const*>&) driver.cpp:0:0
#40 0x0000000005d1e259 void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const::'lambda'()>(long) Job.cpp:0:0
#41 0x00000000050bc164 llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x50bc164)
#42 0x0000000005d1edc5 clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const (.part.0) Job.cpp:0:0
#43 0x0000000005cd9b42 clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5cd9b42)
#44 0x0000000005cdd8fc clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&, bool) const (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5cdd8fc)
#45 0x0000000005ce9965 clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5ce9965)
#46 0x000000000181fae4 clang_main(int, char**, llvm::ToolContext const&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x181fae4)
#47 0x00000000017c614c main (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x17c614c)
#48 0x00007bc6e162a1ca (/lib/x86_64-linux-gnu/libc.so.6+0x2a1ca)
#49 0x00007bc6e162a28b __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28b)
#50 0x0000000001819d65 _start (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x1819d65)
clang++: error: clang frontend command failed due to signal (use -v to see invocation)
Program terminated with signal SIGABRT (6)
