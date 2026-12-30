clang: clang/include/clang/AST/TypeBase.h:954: const ExtQualsTypeCommonBase *clang::QualType::getCommonPtr() const: Assertion `!isNull() && "Cannot retrieve a NULL type pointer"' failed.
PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace and dumped files.
Stack dump:
0.      Program arguments: [...]bin/clang -x c++ - -o - -S -std=c++26
1.      <stdin>:1:126: current parser token ';'
 #0 0x00005646addbebf2 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) ([...]bin/clang+0xa56cbf2)
 #1 0x00005646addbe3be llvm::sys::CleanupOnSignal(unsigned long) ([...]bin/clang+0xa56c3be)
 #2 0x00005646add4a4db (anonymous namespace)::CrashRecoveryContextImpl::HandleCrash(int, unsigned long) CrashRecoveryContext.cpp:0:0
 #3 0x00005646add4a69b CrashRecoverySignalHandler(int) CrashRecoveryContext.cpp:0:0
 #4 0x00007fa921fe2520 (/lib/x86_64-linux-gnu/libc.so.6+0x42520)
 #5 0x00007fa9220369fc __pthread_kill_implementation ./nptl/pthread_kill.c:44:76
 #6 0x00007fa9220369fc __pthread_kill_internal ./nptl/pthread_kill.c:78:10
 #7 0x00007fa9220369fc pthread_kill ./nptl/pthread_kill.c:89:10
 #8 0x00007fa921fe2476 gsignal ./signal/../sysdeps/posix/raise.c:27:6
 #9 0x00007fa921fc87f3 abort ./stdlib/abort.c:81:7
#10 0x00007fa921fc871b _nl_load_domain ./intl/loadmsgcat.c:1177:9
#11 0x00007fa921fd9e96 (/lib/x86_64-linux-gnu/libc.so.6+0x39e96)
#12 0x00005646b1268ec4 clang::ASTContext::getLValueReferenceType(clang::QualType, bool) const ([...]bin/clang+0xda16ec4)
#13 0x00005646b151b218 (anonymous namespace)::CallStackFrame::describe(llvm::raw_ostream&) const ExprConstant.cpp:0:0
#14 0x00005646b16d5717 clang::interp::State::addCallStack(unsigned int) ([...]bin/clang+0xde83717)
#15 0x00005646b16d5299 clang::interp::State::diag(clang::SourceLocation, unsigned int, unsigned int, bool) ([...]bin/clang+0xde83299)
#16 0x00005646b14b5768 extractSubobject((anonymous namespace)::EvalInfo&, clang::Expr const*, (anonymous namespace)::CompleteObject const&, (anonymous namespace)::SubobjectDesignator const&, clang::APValue&, clang::AccessKinds) ExprConstant.cpp:0:0
#17 0x00005646b14b8f87 handleLValueToRValueConversion((anonymous namespace)::EvalInfo&, clang::Expr const*, clang::QualType, (anonymous namespace)::LValue const&, clang::APValue&, bool) ExprConstant.cpp:0:0
#18 0x00005646b14f60f5 (anonymous namespace)::IntExprEvaluator::VisitCastExpr(clang::CastExpr const*) ExprConstant.cpp:0:0
#19 0x00005646b1498440 Evaluate(clang::APValue&, (anonymous namespace)::EvalInfo&, clang::Expr const*) ExprConstant.cpp:0:0
#20 0x00005646b14aebaa EvaluateStmt((anonymous namespace)::StmtResult&, (anonymous namespace)::EvalInfo&, clang::Stmt const*, clang::SwitchCase const*) ExprConstant.cpp:0:0
#21 0x00005646b14ade20 EvaluateStmt((anonymous namespace)::StmtResult&, (anonymous namespace)::EvalInfo&, clang::Stmt const*, clang::SwitchCase const*) ExprConstant.cpp:0:0
#22 0x00005646b1499136 HandleFunctionCall(clang::SourceLocation, clang::FunctionDecl const*, (anonymous namespace)::LValue const*, clang::Expr const*, llvm::ArrayRef<clang::Expr const*>, (anonymous namespace)::CallRef, clang::Stmt const*, (anonymous namespace)::EvalInfo&, clang::APValue&, (anonymous namespace)::LValue const*) ExprConstant.cpp:0:0
#23 0x00005646b14c876f (anonymous namespace)::IntExprEvaluator::VisitCallExpr(clang::CallExpr const*) ExprConstant.cpp:0:0
#24 0x00005646b1498440 Evaluate(clang::APValue&, (anonymous namespace)::EvalInfo&, clang::Expr const*) ExprConstant.cpp:0:0
#25 0x00005646b14b1148 EvaluateInPlace(clang::APValue&, (anonymous namespace)::EvalInfo&, (anonymous namespace)::LValue const&, clang::Expr const*, bool) ExprConstant.cpp:0:0
#26 0x00005646b1495a46 doEvaluateInitializer(clang::ASTContext const&, clang::SemaProxy*, clang::VarDecl const*, clang::Expr const*, clang::Expr::EvalResult&, bool) ExprConstant.cpp:0:0
#27 0x00005646b1495c7d clang::Expr::EvaluateAsMandatedConstantInitializer(clang::Expr::EvalResult&, clang::ASTContext const&, clang::SemaProxy&, clang::VarDecl const*) const ([...]bin/clang+0xdc43c7d)
#28 0x00005646b13d020f clang::VarDecl::evaluateValueImpl(llvm::SmallVectorImpl<std::__1::pair<clang::SourceLocation, clang::PartialDiagnostic>>*, clang::SemaProxy*, bool) const ([...]bin/clang+0xdb7e20f)
#29 0x00005646b13d03f4 clang::VarDecl::checkForConstantInitialization(llvm::SmallVectorImpl<std::__1::pair<clang::SourceLocation, clang::PartialDiagnostic>>&, clang::SemaProxy&) const ([...]bin/clang+0xdb7e3f4)
#30 0x00005646b0b7ac86 clang::Sema::CheckCompleteVariableDeclaration(clang::VarDecl*) ([...]bin/clang+0xd328c86)
#31 0x00005646b0b79b96 clang::Sema::AddInitializerToDecl(clang::Decl*, clang::Expr*, bool) ([...]bin/clang+0xd327b96)
#32 0x00005646b0959abe clang::Parser::ParseDeclarationAfterDeclaratorAndAttributes(clang::Declarator&, clang::Parser::ParsedTemplateInfo const&, clang::Parser::ForRangeInit*) ([...]bin/clang+0xd107abe)
#33 0x00005646b0958459 clang::Parser::ParseDeclGroup(clang::ParsingDeclSpec&, clang::DeclaratorContext, clang::ParsedAttributes&, clang::Parser::ParsedTemplateInfo&, clang::SourceLocation*, clang::Parser::ForRangeInit*) ([...]bin/clang+0xd106459)
#34 0x00005646b09122c8 clang::Parser::ParseDeclOrFunctionDefInternal(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec&, clang::AccessSpecifier) ([...]bin/clang+0xd0c02c8)
#35 0x00005646b0911dc4 clang::Parser::ParseDeclarationOrFunctionDefinition(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*, clang::AccessSpecifier) ([...]bin/clang+0xd0bfdc4)
#36 0x00005646b091153e clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) ([...]bin/clang+0xd0bf53e)
#37 0x00005646b091008c clang::Parser::ParseTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) ([...]bin/clang+0xd0be08c)
#38 0x00005646b090897f clang::ParseAST(clang::Sema&, bool, bool) ([...]bin/clang+0xd0b697f)
#39 0x00005646ae8ef95a clang::FrontendAction::Execute() ([...]bin/clang+0xb09d95a)
#40 0x00005646ae891871 clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) ([...]bin/clang+0xb03f871)
#41 0x00005646ae975f77 clang::ExecuteCompilerInvocation(clang::CompilerInstance*) ([...]bin/clang+0xb123f77)
#42 0x00005646ab8e23c7 cc1_main(llvm::ArrayRef<char const*>, char const*, void*) ([...]bin/clang+0x80903c7)
#43 0x00005646ab8df869 ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) driver.cpp:0:0
#44 0x00005646ab8e1427 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::$_0>(long, llvm::SmallVectorImpl<char const*>&) driver.cpp:0:0
#45 0x00005646ae758b33 void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const::$_0>(long) Job.cpp:0:0
#46 0x00005646add4a421 llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) ([...]bin/clang+0xa4f8421)
#47 0x00005646ae75803d clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const ([...]bin/clang+0xaf0603d)
#48 0x00005646ae726079 clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const ([...]bin/clang+0xaed4079)
#49 0x00005646ae72661b clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&, bool) const ([...]bin/clang+0xaed461b)
#50 0x00005646ae73f964 clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&) ([...]bin/clang+0xaeed964)
#51 0x00005646ab8df1ae clang_main(int, char**, llvm::ToolContext const&) ([...]bin/clang+0x808d1ae)
#52 0x00005646ab8eb49c main ([...]bin/clang+0x809949c)
#53 0x00007fa921fc9d90 __libc_start_call_main ./csu/../sysdeps/nptl/libc_start_call_main.h:58:16
#54 0x00007fa921fc9e40 call_init ./csu/../csu/libc-start.c:128:20
#55 0x00007fa921fc9e40 __libc_start_main ./csu/../csu/libc-start.c:379:5
