<source>:12:10: fatal error: 'missing' file not found
   12 | #include "missing"
      |          ^~~~~~~~~
PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace, preprocessed source, and associated run script.
Stack dump:
0.	Program arguments: /opt/compiler-explorer/clang-22.1.0/bin/clang++ -g -o /app/output.s -mllvm --x86-asm-syntax=intel -fno-verbose-asm -S --gcc-toolchain=/opt/compiler-explorer/gcc-16.2.0 -fcolor-diagnostics -fno-crash-diagnostics -std=c++26 -Wall -Wextra -O2 <source> -isystem/opt/compiler-explorer/libs/boost_1_76_0
1.	<source>:28:6: current parser token ','
2.	<source>:21:1: parsing function body 'C::f'
3.	<source>:21:1: in compound statement ('{}')
 #0 0x0000000003cdda28 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x3cdda28)
 #1 0x0000000003cdb3fc llvm::sys::CleanupOnSignal(unsigned long) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x3cdb3fc)
 #2 0x0000000003c204e8 CrashRecoverySignalHandler(int) CrashRecoveryContext.cpp:0:0
 #3 0x00007a650ce45330 (/lib/x86_64-linux-gnu/libc.so.6+0x45330)
 #4 0x0000000006d081ba clang::Sema::DeclareAggregateDeductionGuideFromInitList(clang::TemplateDecl*, llvm::MutableArrayRef<clang::QualType>, clang::SourceLocation) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6d081ba)
 #5 0x00000000068d9806 clang::Sema::DeduceTemplateSpecializationFromInitializer(clang::TypeSourceInfo*, clang::InitializedEntity const&, clang::InitializationKind const&, llvm::MutableArrayRef<clang::Expr*>)::'lambda0'(bool)::operator()(bool) const::'lambda'(clang::InitListExpr*)::operator()(clang::InitListExpr*) const SemaInit.cpp:0:0
 #6 0x00000000068da09d clang::Sema::DeduceTemplateSpecializationFromInitializer(clang::TypeSourceInfo*, clang::InitializedEntity const&, clang::InitializationKind const&, llvm::MutableArrayRef<clang::Expr*>)::'lambda0'(bool)::operator()(bool) const SemaInit.cpp:0:0
 #7 0x00000000068dabc8 clang::Sema::DeduceTemplateSpecializationFromInitializer(clang::TypeSourceInfo*, clang::InitializedEntity const&, clang::InitializationKind const&, llvm::MutableArrayRef<clang::Expr*>) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x68dabc8)
 #8 0x000000000683202d clang::Sema::BuildCXXTypeConstructExpr(clang::TypeSourceInfo*, clang::SourceLocation, llvm::MutableArrayRef<clang::Expr*>, clang::SourceLocation, bool) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x683202d)
 #9 0x00000000068324b9 clang::Sema::ActOnCXXTypeConstructExpr(clang::OpaquePtr<clang::QualType>, clang::SourceLocation, llvm::MutableArrayRef<clang::Expr*>, clang::SourceLocation, bool) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x68324b9)
#10 0x00000000062a2a5d clang::Parser::ParseCXXTypeConstructExpression(clang::DeclSpec const&) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x62a2a5d)
#11 0x00000000062930ef clang::Parser::ParseCastExpression(clang::CastParseKind, bool, bool&, clang::TypoCorrectionTypeBehavior, bool, bool*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x62930ef)
#12 0x00000000062937d3 clang::Parser::ParseCastExpression(clang::CastParseKind, bool, bool&, clang::TypoCorrectionTypeBehavior, bool, bool*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x62937d3)
#13 0x0000000006293c7a clang::Parser::ParseCastExpression(clang::CastParseKind, bool, clang::TypoCorrectionTypeBehavior, bool, bool*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6293c7a)
#14 0x0000000006293e69 clang::Parser::ParseAssignmentExpression(clang::TypoCorrectionTypeBehavior) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6293e69)
#15 0x00000000062940fe clang::Parser::ParseExpressionList(llvm::SmallVectorImpl<clang::Expr*>&, llvm::function_ref<void ()>, bool) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x62940fe)
#16 0x0000000006299602 clang::Parser::ParsePostfixExpressionSuffix(clang::ActionResult<clang::Expr*, true>) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6299602)
#17 0x00000000062919da clang::Parser::ParseCastExpression(clang::CastParseKind, bool, bool&, clang::TypoCorrectionTypeBehavior, bool, bool*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x62919da)
#18 0x0000000006293c7a clang::Parser::ParseCastExpression(clang::CastParseKind, bool, clang::TypoCorrectionTypeBehavior, bool, bool*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6293c7a)
#19 0x0000000006293e69 clang::Parser::ParseAssignmentExpression(clang::TypoCorrectionTypeBehavior) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6293e69)
#20 0x0000000006298bb9 clang::Parser::ParseExpression(clang::TypoCorrectionTypeBehavior) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6298bb9)
#21 0x0000000006329a07 clang::Parser::ParseExprStatement(clang::Parser::ParsedStmtContext) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6329a07)
#22 0x0000000006320bd9 clang::Parser::ParseStatementOrDeclarationAfterAttributes(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, clang::ParsedAttributes&, clang::ParsedAttributes&, clang::LabelDecl*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6320bd9)
#23 0x00000000063215b6 clang::Parser::ParseStatementOrDeclaration(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, clang::LabelDecl*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x63215b6)
#24 0x000000000632a1d9 clang::Parser::ParseCompoundStatementBody(bool) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x632a1d9)
#25 0x000000000632ac7a clang::Parser::ParseFunctionStatementBody(clang::Decl*, clang::Parser::ParseScope&) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x632ac7a)
#26 0x000000000621578b clang::Parser::ParseFunctionDefinition(clang::ParsingDeclarator&, clang::Parser::ParsedTemplateInfo const&, clang::Parser::LateParsedAttrList*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x621578b)
#27 0x000000000626214f clang::Parser::ParseDeclGroup(clang::ParsingDeclSpec&, clang::DeclaratorContext, clang::ParsedAttributes&, clang::Parser::ParsedTemplateInfo&, clang::SourceLocation*, clang::Parser::ForRangeInit*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x626214f)
#28 0x000000000620eb77 clang::Parser::ParseDeclOrFunctionDefInternal(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec&, clang::AccessSpecifier) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x620eb77)
#29 0x000000000620f317 clang::Parser::ParseDeclarationOrFunctionDefinition(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*, clang::AccessSpecifier) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x620f317)
#30 0x0000000006217cdf clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x6217cdf)
#31 0x00000000062194e7 clang::Parser::ParseTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x62194e7)
#32 0x00000000061f232a clang::ParseAST(clang::Sema&, bool, bool) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x61f232a)
#33 0x00000000045b1015 clang::CodeGenAction::ExecuteAction() (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x45b1015)
#34 0x00000000048c4eea clang::FrontendAction::Execute() (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x48c4eea)
#35 0x0000000004842d1b clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x4842d1b)
#36 0x00000000049bb3ab clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x49bb3ab)
#37 0x0000000000dd7b0d cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0xdd7b0d)
#38 0x0000000000dcf94b ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) driver.cpp:0:0
#39 0x0000000000dcf9ed int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::'lambda'(llvm::SmallVectorImpl<char const*>&)>(long, llvm::SmallVectorImpl<char const*>&) driver.cpp:0:0
#40 0x000000000462bab9 void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const::'lambda'()>(long) Job.cpp:0:0
#41 0x0000000003c20903 llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x3c20903)
#42 0x000000000462bcd9 clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const (.part.0) Job.cpp:0:0
#43 0x00000000045eedb2 clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x45eedb2)
#44 0x00000000045efc91 clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&, bool) const (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x45efc91)
#45 0x00000000045f879c clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0x45f879c)
#46 0x0000000000dd4419 clang_main(int, char**, llvm::ToolContext const&) (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0xdd4419)
#47 0x0000000000c89e24 main (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0xc89e24)
#48 0x00007a650ce2a1ca (/lib/x86_64-linux-gnu/libc.so.6+0x2a1ca)
#49 0x00007a650ce2a28b __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28b)
#50 0x0000000000dcf3e5 _start (/opt/compiler-explorer/clang-22.1.0/bin/clang+++0xdcf3e5)
clang++: error: clang frontend command failed with exit code 139 (use -v to see invocation)
Compiler returned: 139
