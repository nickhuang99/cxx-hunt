clang++: warning: diagnostic formatting in SARIF mode is currently unstable [-Wsarif-format-unstable]

clang++: /root/llvm-project/llvm/tools/clang/lib/Frontend/SARIFDiagnosticPrinter.cpp:50:
virtual void clang::SARIFDiagnosticPrinter::HandleDiagnostic(clang::DiagnosticsEngine::Level, const clang::Diagnostic&):
Assertion `SARIFDiag && "SARIFDiagnostic has not been set."' failed.

PLEASE submit a bug report to https://github.com/llvm/llvm-project/issues/ and include the crash backtrace and dumped files.
Stack dump:
0.	Program arguments: /opt/compiler-explorer/clang-assertions-trunk/bin/clang++ -g -o /app/output.s -mllvm --x86-asm-syntax=intel -fno-verbose-asm -S --gcc-toolchain=/opt/compiler-explorer/gcc-snapshot -fcolor-diagnostics -fno-crash-diagnostics -Wunknown-diagnostic -fdiagnostics-format=sarif <source>
 #0 0x0000000004512e68 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x4512e68)
 #1 0x00000000045100c4 llvm::sys::RunSignalHandlers() (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x45100c4)
 #2 0x00000000045106fc llvm::sys::CleanupOnSignal(unsigned long) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x45106fc)
 #3 0x000000000444a3a8 CrashRecoverySignalHandler(int) CrashRecoveryContext.cpp:0:0
 #4 0x000072b0ce045330 (/lib/x86_64-linux-gnu/libc.so.6+0x45330)
 #5 0x000072b0ce09ec0c pthread_kill (/lib/x86_64-linux-gnu/libc.so.6+0x9ec0c)
 #6 0x000072b0ce04527e raise (/lib/x86_64-linux-gnu/libc.so.6+0x4527e)
 #7 0x000072b0ce0288ff abort (/lib/x86_64-linux-gnu/libc.so.6+0x288ff)
 #8 0x000072b0ce02881b (/lib/x86_64-linux-gnu/libc.so.6+0x2881b)
 #9 0x000072b0ce03b517 (/lib/x86_64-linux-gnu/libc.so.6+0x3b517)
#10 0x00000000053711f8 clang::SARIFDiagnosticPrinter::HandleDiagnostic(clang::DiagnosticsEngine::Level, clang::Diagnostic const&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x53711f8)
#11 0x00000000048b6cf0 clang::DiagnosticsEngine::Report(clang::DiagnosticsEngine::Level, clang::Diagnostic const&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x48b6cf0)
#12 0x00000000048b7405 clang::DiagnosticsEngine::ProcessDiag(clang::DiagnosticBuilder const&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x48b7405)
#13 0x00000000048b74e5 clang::DiagnosticsEngine::EmitDiagnostic(clang::DiagnosticBuilder const&, bool) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x48b74e5)
#14 0x00000000048ea50d EmitUnknownDiagWarning(clang::DiagnosticsEngine&, clang::diag::Flavor, llvm::StringRef, llvm::StringRef) Warnings.cpp:0:0
#15 0x00000000048ebc5c clang::ProcessWarningOptions(clang::DiagnosticsEngine&, clang::DiagnosticOptions const&, llvm::vfs::FileSystem&, bool) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x48ebc5c)
#16 0x0000000005299b15 clang::CompilerInstance::createDiagnostics(llvm::vfs::FileSystem&, clang::DiagnosticOptions&, clang::DiagnosticConsumer*, bool, clang::CodeGenOptions const*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5299b15)
#17 0x000000000529a14b clang::CompilerInstance::createDiagnostics(clang::DiagnosticConsumer*, bool) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x529a14b)
#18 0x0000000000d71594 cc1_main(llvm::ArrayRef<char const*>, char const*, void*) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0xd71594)
#19 0x0000000000d6847a ExecuteCC1Tool(llvm::SmallVectorImpl<char const*>&, llvm::ToolContext const&, llvm::IntrusiveRefCntPtr<llvm::vfs::FileSystem>) driver.cpp:0:0
#20 0x0000000000d68603 int llvm::function_ref<int (llvm::SmallVectorImpl<char const*>&)>::callback_fn<clang_main(int, char**, llvm::ToolContext const&)::'lambda'(llvm::SmallVectorImpl<char const*>&)>(long, llvm::SmallVectorImpl<char const*>&) driver.cpp:0:0
#21 0x0000000005076ed9 void llvm::function_ref<void ()>::callback_fn<clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const::'lambda'()>(long) Job.cpp:0:0
#22 0x000000000444a7a4 llvm::CrashRecoveryContext::RunSafely(llvm::function_ref<void ()>) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x444a7a4)
#23 0x0000000005077a45 clang::driver::CC1Command::Execute(llvm::ArrayRef<std::optional<llvm::StringRef>>, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char>>*, bool*) const (.part.0) Job.cpp:0:0
#24 0x0000000005035b92 clang::driver::Compilation::ExecuteCommand(clang::driver::Command const&, clang::driver::Command const*&, bool) const (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5035b92)
#25 0x000000000503a4a7 clang::driver::Compilation::ExecuteJobs(clang::driver::JobList const&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&, bool) const (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x503a4a7)
#26 0x0000000005044955 clang::driver::Driver::ExecuteCompilation(clang::driver::Compilation&, llvm::SmallVectorImpl<std::pair<int, clang::driver::Command const*>>&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0x5044955)
#27 0x0000000000d6dbca clang_main(int, char**, llvm::ToolContext const&) (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0xd6dbca)
#28 0x0000000000cd9343 main (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0xcd9343)
#29 0x000072b0ce02a1ca (/lib/x86_64-linux-gnu/libc.so.6+0x2a1ca)
#30 0x000072b0ce02a28b __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28b)
#31 0x0000000000d67e25 _start (/opt/compiler-explorer/clang-assertions-trunk/bin/clang+++0xd67e25)
clang++: error: clang frontend command failed due to signal (use -v to see invocation)
Program terminated with signal SIGABRT (6)
Compiler returned: 134
