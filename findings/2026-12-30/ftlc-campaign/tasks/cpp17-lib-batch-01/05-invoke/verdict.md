# 05-invoke — 支持

**Feature**: std::invoke (FTM)* — N4169
**Why introduced**: A single call expression that covers plain function calls, function objects and pointer-to-member-function / pointer-to-member-data calls (including on reference_wrapper and smart pointers), so generic code (mem_fn, reference_wrapper, std::function, algorithms) need not invent its own dispatch.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/invoke.html — std::invoke (since C++17) and std::is_invocable (since C++17).

## 穿透性用例 (case.cpp)
- invocate a pointer-to-member-function on object, &object, std::ref(object), std::cref(object), and unique_ptr<Obj>;
- invoke a pointer-to-member-data for read and write (invoke(pmd,o)=42);
- free function, functor, lambda, static member function, and rvalue-qualified operator() (RValOnly -> && overload = 2);
- is_invocable positives and negatives (int not callable, freef not callable with std::string).

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `eb7dcfa8613371ab3828fedea86accad` |

Stdout (all three): `r=45,45,45,14,44,42,42,42,10,7 x=42 rv=2`

**Verdict: 支持** — All member-pointer/reference_wrapper/smart-pointer/function-object forms, is_invocable traits and the rvalue-qualified overload produce identical results on all three (md5 eb7dcfa8613371ab3828fedea86accad).
