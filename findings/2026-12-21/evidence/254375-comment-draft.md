Follow-up with the version boundary and the introducing change (from the Compiler Explorer API matrix + LLVM history):

| clang | A (lambda trailing-return-type) | B (function trailing-return-type) |
|---|---|---|
| 12.0.1 | error | error |
| 13.0.1 / 14.0.6 / 15.0.7 / 16.0.0 | error | ok |
| **17.0.1 / 18.1.0** | **ok** | **error** |
| 19.1.0 / 20.1.0 / 21.1.0 / 22.1.0 / 23.1.0 | ok | ok |

(gcc 11.4 / 14.4 / 15.3 / 16.2: error on both, and local builds agree: clang 13/14/15/16 A=1 B=0, clang 17.0.6 A=0 B=1, clang 22.1.8/23.1.7 A=0 B=0.)

The 16 -> 17 flip coincides with the reland of P2036R3/P2579R0 `[Clang] Implement Change scope of lambda trailing-return-type` (D124351), landed as commit 93d7002dc464 (committer date 2023-03-02, between llvmorg-16.0.0 and llvmorg-17.0.0). That patch introduced `LambdaScopeInfo::AfterParameterList` in clang/include/clang/Sema/ScopeInfo.h — verified via the GitHub contents API: absent in llvmorg-15.0.0 and llvmorg-16.0.0, present from llvmorg-17.0.0 on. With capture visible from the start of the parameter head, the explicit `[x]` in the lambda trailing-return-type becomes legal in 17/18 (A ok) while the function form stays rejected (B error), which is the self-inconsistent row.

Clang 19+ then accepts both forms (A and B ok), which is still accepts-invalid per [expr.prim.lambda.capture]/3: a lambda-expression shall not have a simple-capture unless its innermost enclosing scope is a block scope (or 3.2/3.3); neither a lambda's nor a function's trailing-return-type is a block scope ([basic.scope.block]/1). So 17-18 is inconsistent with itself and 19+ is accepts-invalid, with divergence from GCC (all versions error).

Godbolt short links from the issue (A https://godbolt.org/z/Mj7P5MMPa, B https://godbolt.org/z/Pj337z31K) reproduce both halves.