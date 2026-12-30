Assertion failed: SM == CXXSpecialMemberKind::DefaultConstructor && "lookup for a constructor or assignment operator was empty", file D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/llvm-project/clang/lib/Sema/SemaLookup.cpp, line 3534
PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace and dumped files.
Stack dump:
0.      Program arguments: D:\\WORK\\CDK\\TOOLCHAIN\\MAIN\\llvm-novo-build\\build\\bin\\clang++.exe --target=armv5te-secmod-linux-gnueabi -DLIBCXX_BUILDING_LIBCXXABI -DLIBC_NAMESPACE=__llvm_libc_common_utils -D_DEBUG -D_GLIBCXX_ASSERTIONS -D_LIBCPP_AVAILABILITY_MINIMUM_HEADER_VERSION=2 -D_LIBCPP_BUILDING_LIBRARY -D_LIBCPP_HAS_NO_PRAGMA_SYSTEM_HEADER -D_LIBCPP_LINK_PTHREAD_LIB -D_LIBCPP_LINK_RT_LIB -D_LIBCPP_REMOVE_TRANSITIVE_INCLUDES -D__STDC_CONSTANT_MACROS -D__STDC_FORMAT_MACROS -D__STDC_LIMIT_MACROS -ID:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/llvm-project/libcxx/src -ID:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/include/armv5te-secmod-linux-gnueabi/c++/v1 -ID:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/include/c++/v1 -ID:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/llvm-project/libcxxabi/include -isystem D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/llvm-project/cmake/Modules/../../libc -mcpu=arm926ej-s -fPIC -fno-semantic-interposition -fvisibility-inlines-hidden -Werror=date-time -Werror=unguarded-availability-new -Wall -Wextra -Wno-unused-parameter -Wwrite-strings -Wcast-qual -Wmissing-field-initializers -Wimplicit-fallthrough -Wcovered-switch-default -Wno-noexcept-type -Wnon-virtual-dtor -Wdelete-non-virtual-dtor -Wsuggest-override -Wstring-conversion -Wno-pass-failed -Wmisleading-indentation -Wctad-maybe-unsupported -fdiagnostics-color -ffunction-sections -fdata-sections -Xclang -fno-pch-timestamp -O3 -DNDEBUG -UNDEBUG -std=c++26 -faligned-allocation -nostdinc++ -fvisibility-inlines-hidden -fvisibility=hidden -fsized-deallocation -Wall -Wextra -Wnewline-eof -Wshadow -Wwrite-strings -Wno-unused-parameter -Wno-long-long -Werror=return-type -Wextra-semi -Wundef -Wunused-template -Wformat-nonliteral -Wzero-length-array -Wdeprecated-redundant-constexpr-static-def -Wno-nullability-completeness -Wmissing-prototypes -Wno-user-defined-literals -Wno-covered-switch-default -Wno-suggest-override -Wno-error -fdebug-prefix-map=D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/include/c++/v1=D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/llvm-project/libcxx/include -MD -MT libcxx/src/CMakeFiles/cxx_static.dir/filesystem/filesystem_clock.cpp.o -MF libcxx\\src\\CMakeFiles\\cxx_static.dir\\filesystem\\filesystem_clock.cpp.o.d -o libcxx/src/CMakeFiles/cxx_static.dir/filesystem/filesystem_clock.cpp.o -c D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/llvm-project/libcxx/src/filesystem/filesystem_clock.cpp
1.      D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/include/c++/v1/typeinfo:343:2: current parser token ';'
2.      D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/include/c++/v1/typeinfo:79:1: parsing namespace 'std'
3.      D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/include/c++/v1/typeinfo:336:1: parsing struct/union/class body 'std::bad_cast'
Exception Code: 0xC000001D
 #0 0x00007ffff51cf2c6 HandleAbort (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libLLVM-23.dll+0x2ef2c6)
 #1 0x00007ff9178e2139 (C:\WINDOWS\System32\ucrtbase.dll+0xc2139)
 #2 0x00007ff9178c5261 (C:\WINDOWS\System32\ucrtbase.dll+0xa5261)
 #3 0x00007ff91787ff6d (C:\WINDOWS\System32\ucrtbase.dll+0x5ff6d)
 #4 0x00007ff9178e3291 (C:\WINDOWS\System32\ucrtbase.dll+0xc3291)
 #5 0x00007ff80ee9ec65 clang::Sema::LookupSpecialMember(clang::CXXRecordDecl*, clang::CXXSpecialMemberKind, bool, bool, bool, bool, bool) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x18aec65)
 #6 0x00007ff80ebaaee3 (anonymous namespace)::SpecialMemberDeletionInfo::shouldDeleteForClassSubobject(clang::CXXRecordDecl*, llvm::PointerUnion<clang::CXXBaseSpecifier*, clang::FieldDecl*>, unsigned int) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x15baee3)
 #7 0x00007ff80eba949b clang::Sema::ShouldDeleteSpecialMember(clang::CXXMethodDecl*, clang::CXXSpecialMemberKind, clang::Sema::InheritedConstructorInfo*, bool) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x15b949b)
 #8 0x00007ff80ebcde14 clang::Sema::CheckExplicitlyDefaultedSpecialMember(clang::CXXMethodDecl*, clang::CXXSpecialMemberKind, clang::SourceLocation) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x15dde14)
 #9 0x00007ff80ebc7686 clang::Sema::CheckExplicitlyDefaultedFunction(clang::Scope*, clang::FunctionDecl*) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x15d7686)
#10 0x00007ff80ebc6d71 clang::Sema::CheckCompletedCXXClass(clang::Scope*, clang::CXXRecordDecl*)::$_0::operator()(clang::CXXMethodDecl*) const (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x15d6d71)
#11 0x00007ff80ebc3f1f clang::Sema::CheckCompletedCXXClass(clang::Scope*, clang::CXXRecordDecl*) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x15d3f1f)
#12 0x00007ff80ebe4480 clang::Sema::ActOnFinishCXXMemberSpecification(clang::Scope*, clang::SourceLocation, clang::Decl*, clang::SourceLocation, clang::SourceLocation, clang::ParsedAttributesView const&) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x15f4480)
#13 0x00007ff80d8e9f56 clang::Parser::ParseCXXMemberSpecification(clang::SourceLocation, clang::SourceLocation, clang::ParsedAttributes&, unsigned int, clang::Decl*) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2f9f56)
#14 0x00007ff80d8e6bab clang::Parser::ParseClassSpecifier(clang::tok::TokenKind, clang::SourceLocation, clang::DeclSpec&, clang::Parser::ParsedTemplateInfo&, clang::AccessSpecifier, bool, clang::Parser::DeclSpecContext, clang::ParsedAttributes&) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2f6bab)
#15 0x00007ff80d8adaca clang::Parser::ParseDeclarationSpecifiers(clang::DeclSpec&, clang::Parser::ParsedTemplateInfo&, clang::AccessSpecifier, clang::Parser::DeclSpecContext, clang::LateParsedAttrList*, clang::ImplicitTypenameContext) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2bdaca)
#16 0x00007ff80d9eeed0 clang::Parser::ParseDeclOrFunctionDefInternal(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec&, clang::AccessSpecifier) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x3feed0)
#17 0x00007ff80d9eeccc clang::Parser::ParseDeclarationOrFunctionDefinition(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*, clang::AccessSpecifier) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x3feccc)
#18 0x00007ff80d9ed5a1 clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x3fd5a1)
#19 0x00007ff80d8d595d clang::Parser::ParseInnerNamespace(llvm::SmallVector<clang::Parser::InnerNamespaceInfo, 4u> const&, unsigned int, clang::SourceLocation&, clang::ParsedAttributes&, clang::BalancedDelimiterTracker&) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2e595d)
#20 0x00007ff80d8d3243 clang::Parser::ParseNamespace(clang::DeclaratorContext, clang::SourceLocation&, clang::SourceLocation) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2e3243)
#21 0x00007ff80d8c61ed clang::Parser::ParseDeclaration(clang::DeclaratorContext, clang::SourceLocation&, clang::ParsedAttributes&, clang::ParsedAttributes&, clang::SourceLocation*) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2d61ed)
#22 0x00007ff80d9ece36 clang::Parser::ParseExternalDeclaration(clang::ParsedAttributes&, clang::ParsedAttributes&, clang::ParsingDeclSpec*) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x3fce36)
#23 0x00007ff80d9ea567 clang::Parser::ParseTopLevelDecl(clang::OpaquePtr<clang::DeclGroupRef>&, clang::Sema::ModuleImportState&) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x3fa567)
#24 0x00007ff80d87d79e clang::ParseAST(clang::Sema&, bool, bool) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x28d79e)
#25 0x00007ff8104a4de1 clang::FrontendAction::Execute() (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2eb4de1)
#26 0x00007ff8103fa263 clang::CompilerInstance::ExecuteAction(clang::FrontendAction&) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2e0a263)
#27 0x00007ff810549c93 clang::ExecuteCompilerInvocation(clang::CompilerInstance*) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2f59c93)
#28 0x00007ff7703b5db1 ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\clang++.exe+0x5db1)
#29 0x00007ff7703b7b36 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::$_0>(long long, llvm::SmallVectorImpl<char const*>&) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\clang++.exe+0x7b36)
#30 0x00007ff80ff7903d void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const::$_0>(long long) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x298903d)
#31 0x00007ffff50af3ef llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libLLVM-23.dll+0x1cf3ef)
#32 0x00007ff80ff78f7a clang::driver::CC1Command::Execute(llvm::ArrayRef<std::__1::optional<llvm::StringRef>>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char>>*, bool*) const (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2988f7a)
#33 0x00007ff80ff1fe23 clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x292fe23)
#34 0x00007ff80ff20952 clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&, bool) const (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2930952)
#35 0x00007ff80ff73279 clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::__1::pair<int, clang::driver::Command const*>>&) (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\libclang-cpp.dll+0x2983279)
#36 0x00007ff7703c2e40 main (D:\WORK\CDK\TOOLCHAIN\MAIN\llvm-novo-build\build\bin\clang++.exe+0x12e40)
#37 0x00007ff7703b110d __tmainCRTStartup /home/runner/work/llvm-mingw/llvm-mingw/mingw-w64/mingw-w64-crt/build-x86_64/../crt/crtexe.c:272:10
#38 0x00007ff918e2dda7 (C:\WINDOWS\System32\KERNEL32.DLL+0x2dda7)
#39 0x00007ff919fd9c5c (C:\WINDOWS\SYSTEM32\ntdll.dll+0xc9c5c)
clang++: error: clang frontend command failed due to signal (use -v to see invocation)
clang version 23.1.6 (https://github.com/llvm/llvm-project.git 5b10d2d74929eae78912771222c9855af97496f4)
Target: armv5te-secmod-linux-gnueabi
Thread model: posix
InstalledDir: D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/bin
Build config: +assertions
Configuration file: D:/WORK/CDK/TOOLCHAIN/MAIN/llvm-novo-build/build/bin/armv5te-secmod-linux-gnueabi.cfg
clang++: note: diagnostic msg: 
********************

PLEASE ATTACH THE FOLLOWING CRASH REPRODUCER FILES TO THE BUG REPORT:
clang++: note: diagnostic msg: C:/Users/oli011/AppData/Local/Temp/filesystem_clock-a3b888.cpp
clang++: note: diagnostic msg: C:/Users/oli011/AppData/Local/Temp/filesystem_clock-a3b888.sh
clang++: note: diagnostic msg: 

********************
