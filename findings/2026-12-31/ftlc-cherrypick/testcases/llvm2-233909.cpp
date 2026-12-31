Stack dump:
0.      Program arguments: /home/cjangus/opt/clang-trunk/bin/clang++ -std=c++23 -xc++ -c -w -Wno-invalid-specialization -o /dev/null -fmodule-file=std=./out/dep.std.cppm.pcm -fmodule-file=cpp.parse_symbols=./out/dep.cpp.parse_symbols.cppm.pcm cpp.semantic_reduction.dlm.cppm
1.      cpp.semantic_reduction.dlm.cppm:7:35: current parser token '{'
2.      cpp.semantic_reduction.dlm.cppm:3:21: parsing struct/union/class body 'CustomStateImpl'
3.      cpp.semantic_reduction.dlm.cppm:5:5: parsing function body 'CustomStateImpl::serialize_debug_state'
4.      cpp.semantic_reduction.dlm.cppm:5:5: in compound statement ('{}')
 #0 0x00005ba2f188ebdb llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/home/cjangus/opt/clang-trunk/bin/clang+++0x1019bdb)
 #1 0x00005ba2f188be55 llvm::sys::RunSignalHandlers() (/home/cjangus/opt/clang-trunk/bin/clang+++0x1016e55)
 #2 0x00005ba2f17fd9ca CrashRecoverySignalHandler(int) CrashRecoveryContext.cpp:0:0
 #3 0x000070d7f5c27c30 __restore_rt (/lib64/libc.so.6+0x19c30)
 #4 0x00005ba2f3e29442 clang::Sema::hasAcceptableDefinition(clang::NamedDecl*, clang::NamedDecl**, clang::Sema::AcceptableKind, bool)::$_2::operator()(clang::NamedDecl*) const SemaType.cpp:0:0
 #5 0x00005ba2f3e292bb clang::Sema::hasAcceptableDefinition(clang::NamedDecl*, clang::NamedDecl**, clang::Sema::AcceptableKind, bool) (/home/cjangus/opt/clang-trunk/bin/clang+++0x35b42bb)
 #6 0x00005ba2f3a76d60 clang::LookupResult::isAcceptableSlow(clang::Sema&, clang::NamedDecl*, clang::Sema::AcceptableKind) (/home/cjangus/opt/clang-trunk/bin/clang+++0x3201d60)
 #7 0x00005ba2f3e29507 clang::Sema::hasAcceptableDefinition(clang::NamedDecl*, clang::NamedDecl**, clang::Sema::AcceptableKind, bool)::$_2::operator()(clang::NamedDecl*) const SemaType.cpp:0:0
 #8 0x00005ba2f3e292bb clang::Sema::hasAcceptableDefinition(clang::NamedDecl*, clang::NamedDecl**, clang::Sema::AcceptableKind, bool) (/home/cjangus/opt/clang-trunk/bin/clang+++0x35b42bb)
 #9 0x00005ba2f3e28ba1 clang::Sema::RequireCompleteTypeImpl(clang::SourceLocation, clang::QualType, clang::Sema::CompleteTypeKind, clang::Sema::TypeDiagnoser*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x35b3ba1)
#10 0x00005ba2f3a89f6e addAssociatedClassesAndNamespaces((anonymous namespace)::AssociatedLookup&, clang::CXXRecordDecl*) SemaLookup.cpp:0:0
#11 0x00005ba2f3a79d11 addAssociatedClassesAndNamespaces((anonymous namespace)::AssociatedLookup&, clang::QualType) SemaLookup.cpp:0:0
#12 0x00005ba2f3a89f0b addAssociatedClassesAndNamespaces((anonymous namespace)::AssociatedLookup&, clang::CXXRecordDecl*) SemaLookup.cpp:0:0
#13 0x00005ba2f3a79d11 addAssociatedClassesAndNamespaces((anonymous namespace)::AssociatedLookup&, clang::QualType) SemaLookup.cpp:0:0
#14 0x00005ba2f3a79908 clang::Sema::FindAssociatedClassesAndNamespaces(clang::SourceLocation, llvm::ArrayRef<clang::Expr*>, llvm::SmallSetVector<clang::DeclContext*, 16u>&, llvm::SmallSetVector<clang::CXXRecordDecl*, 16u>&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x3204908)
#15 0x00005ba2f3a7bb13 clang::Sema::ArgumentDependentLookup(clang::DeclarationName, clang::SourceLocation, llvm::ArrayRef<clang::Expr*>, clang::ADLResult&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x3206b13)
#16 0x00005ba2f3be49e0 clang::Sema::AddArgumentDependentLookupCandidates(clang::DeclarationName, clang::SourceLocation, llvm::ArrayRef<clang::Expr*>, clang::TemplateArgumentListInfo*, clang::OverloadCandidateSet&, bool) (/home/cjangus/opt/clang-trunk/bin/clang+++0x336f9e0)
#17 0x00005ba2f3bef4ca clang::Sema::AddOverloadedCallCandidates(clang::UnresolvedLookupExpr*, llvm::ArrayRef<clang::Expr*>, clang::OverloadCandidateSet&, bool) (/home/cjangus/opt/clang-trunk/bin/clang+++0x337a4ca)
#18 0x00005ba2f3bef78f clang::Sema::buildOverloadedCallSet(clang::Scope*, clang::Expr*, clang::UnresolvedLookupExpr*, llvm::MutableArrayRef<clang::Expr*>, clang::SourceLocation, clang::OverloadCandidateSet*, clang::ActionResult<clang::Expr*, true>*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x337a78f)
#19 0x00005ba2f3bfb6f8 clang::Sema::BuildForRangeBeginEndCall(clang::SourceLocation, clang::SourceLocation, clang::DeclarationNameInfo const&, clang::LookupResult&, clang::OverloadCandidateSet*, clang::Expr*, clang::ActionResult<clang::Expr*, true>*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x33866f8)
#20 0x00005ba2f3c2dfb8 BuildNonArrayForRange(clang::Sema&, clang::Expr*, clang::Expr*, clang::QualType, clang::VarDecl*, clang::VarDecl*, clang::SourceLocation, clang::SourceLocation, clang::OverloadCandidateSet*, clang::ActionResult<clang::Expr*, true>*, clang::ActionResult<clang::Expr*, true>*, (anonymous namespace)::BeginEndFunction*)::$_1::operator()() const SemaStmt.cpp:0:0
#21 0x00005ba2f3c24d31 clang::Sema::BuildCXXForRangeBeginEndVars(clang::Scope*, clang::VarDecl*, clang::SourceLocation, clang::SourceLocation, llvm::ArrayRef<clang::MaterializeTemporaryExpr*>, clang::Sema::BuildForRangeKind, bool, clang::ActionResult<clang::Stmt*, true>*, llvm::function_ref<clang::ActionResult<clang::Stmt*, true> ()>, clang::IdentifierInfo*, clang::IdentifierInfo*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x33afd31)
#22 0x00005ba2f3c233ee clang::Sema::BuildCXXForRangeStmt(clang::SourceLocation, clang::SourceLocation, clang::Stmt*, clang::SourceLocation, clang::Stmt*, clang::Stmt*, clang::Stmt*, clang::Expr*, clang::Expr*, clang::Stmt*, clang::SourceLocation, clang::Sema::BuildForRangeKind, llvm::ArrayRef<clang::MaterializeTemporaryExpr*>) (/home/cjangus/opt/clang-trunk/bin/clang+++0x33ae3ee)
#23 0x00005ba2f3c231e5 clang::Sema::ActOnCXXForRangeStmt(clang::Scope*, clang::SourceLocation, clang::SourceLocation, clang::Stmt*, clang::Stmt*, clang::SourceLocation, clang::Expr*, clang::SourceLocation, clang::Sema::BuildForRangeKind, llvm::ArrayRef<clang::MaterializeTemporaryExpr*>) (/home/cjangus/opt/clang-trunk/bin/clang+++0x33ae1e5)
#24 0x00005ba2f3630e07 clang::Parser::ParseForStatement(clang::SourceLocation*, clang::LabelDecl*, clang::CXXExpansionStmtDecl*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2dbbe07)
#25 0x00005ba2f362fd78 clang::Parser::ParseStatementOrDeclarationAfterAttributes(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, clang::ParsedAttributes&, clang::ParsedAttributes&, clang::LabelDecl*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2dbad78)
#26 0x00005ba2f362def4 clang::Parser::ParseStatementOrDeclaration(llvm::SmallVector<clang::Stmt*, 24u>&, clang::Parser::ParsedStmtContext, clang::SourceLocation*, clang::LabelDecl*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2db8ef4)
#27 0x00005ba2f36367c4 clang::Parser::ParseCompoundStatementBody(bool) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2dc17c4)
#28 0x00005ba2f36378f7 clang::Parser::ParseFunctionStatementBody(clang::Decl*, clang::Parser::ParseScope&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2dc28f7)
#29 0x00005ba2f3596090 clang::Parser::ParseLexedMethodDef(clang::Parser::LexedMethod&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d21090)
#30 0x00005ba2f359506a clang::Parser::ParseLexedMethodDefs(clang::Parser::ParsingClass&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d2006a)
#31 0x00005ba2f35c8f8e clang::Parser::ParseCXXMemberSpecification(clang::SourceLocation, clang::SourceLocation, clang::ParsedAttributes&, unsigned int, clang::Decl*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d53f8e)
#32 0x00005ba2f35c6a92 clang::Parser::ParseClassSpecifier(clang::tok::TokenKind, clang::SourceLocation, clang::DeclSpec&, clang::Parser::ParsedTemplateInfo&, clang::AccessSpecifier, bool, clang::Parser::DeclSpecContext, clang::ParsedAttributes&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d51a92)
#33 0x00005ba2f35a95aa clang::Parser::ParseDeclarationSpecifiers(clang::DeclSpec&, clang::Parser::ParsedTemplateInfo&, clang::AccessSpecifier, clang::Parser::DeclSpecContext, clang::LateParsedAttrList*, clang::ImplicitTypenameContext) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d345aa)
#34 0x00005ba2f363dbfb clang::Parser::ParseDeclarationAfterTemplate(clang::DeclaratorContext, clang::Parser::ParsedTemplateInfo&, clang::ParsingDeclRAIIObject&, clang::SourceLocation&, clang::ParsedAttributes&, clang::AccessSpecifier) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2dc8bfb)
#35 0x00005ba2f363d16e clang::Parser::ParseTemplateDeclarationOrSpecialization(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&, clang::AccessSpecifier) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2dc816e)
#36 0x00005ba2f363cb21 clang::Parser::ParseDeclarationStartingWithTemplate(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2dc7b21)
#37 0x00005ba2f35a4a96 clang::Parser::ParseDeclaration(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&, clang::ParsedAttributes&, clang::SourceLocation*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d2fa96)
#38 0x00005ba2f35851ee clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d101ee)
#39 0x00005ba2f3583de0 clang::Parser::ParseTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d0ede0)
#40 0x00005ba2f357874e clang::ParseAST(clang::Sema&, bool, bool) (/home/cjangus/opt/clang-trunk/bin/clang+++0x2d0374e)
#41 0x00005ba2f21ab1ad clang::FrontendAction::Execute() (/home/cjangus/opt/clang-trunk/bin/clang+++0x19361ad)
#42 0x00005ba2f212d1cf clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x18b81cf)
#43 0x00005ba2f224eea4 clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x19d9ea4)
#44 0x00005ba2f08dfa6d cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/home/cjangus/opt/clang-trunk/bin/clang+++0x6aa6d)
#45 0x00005ba2f08dc37c ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) driver.cpp:0:0
#46 0x00005ba2f08ddd13 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::$_0>(long, llvm::SmallVectorImpl<char const*>&) driver.cpp:0:0
#47 0x00005ba2f1f7bc09 void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const::$_0>(long) Job.cpp:0:0
#48 0x00005ba2f17fd778 llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (/home/cjangus/opt/clang-trunk/bin/clang+++0xf88778)
#49 0x00005ba2f1f7b57d clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const (/home/cjangus/opt/clang-trunk/bin/clang+++0x170657d)
#50 0x00005ba2f1f3f4df clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (/home/cjangus/opt/clang-trunk/bin/clang+++0x16ca4df)
#51 0x00005ba2f1f3fee8 clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&, bool) const (/home/cjangus/opt/clang-trunk/bin/clang+++0x16caee8)
#52 0x00005ba2f1f5e11f clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x16e911f)
#53 0x00005ba2f08dbd64 clang_main(int, char**, llvm::ToolContext const&) (/home/cjangus/opt/clang-trunk/bin/clang+++0x66d64)
#54 0x00005ba2f08e9696 main (/home/cjangus/opt/clang-trunk/bin/clang+++0x74696)
#55 0x000070d7f5c115f5 __libc_start_call_main (/lib64/libc.so.6+0x35f5)
#56 0x000070d7f5c116a8 __libc_start_main@GLIBC_2.2.5 (/lib64/libc.so.6+0x36a8)
#57 0x00005ba2f08d9fb5 _start (/home/cjangus/opt/clang-trunk/bin/clang+++0x64fb5)
clang++: error: clang frontend command failed due to signal (use -v to see invocation)
clang version 24.0.0git (https://github.com/llvm/llvm-project.git 66cc20a0b4356d2b5d2278e68bfe5b16ad4e87dd)
Target: x86_64-unknown-linux-gnu
Thread model: posix
