# issue-draft — known #1002 items 1+2: lcg seed_seq k for m=2^32 and a>=m accepted

状态：**known #1002，不新开 issue**（HP 复核用）

## 最小复现
`probe_seedseq_2p32.cpp`（本目录）—— 三方 -std=c++11 -O0，实测见 `result.txt` / `cmd.txt`。

## 结论
两处都与 open issue #1002 一致，**不新开 issue**：
1) probe_seedseq_2p32.cpp：`linear_congruential_engine<unsigned long,5,1,4294967296UL>` 用 seed_seq{1,2,3} 构造，[rand.eng.lcong]/6 k=ceil(log2(m)/32)=1 → k+3=4 字。gcc==clang 输出 `3820020411 1920232872`，ftlc 输出 `87908366 439541831`（#1002 item 1）。
2) probe_invalid_params.cpp：`linear_congruential_engine<unsigned,11,0,10>`（a>=m，违反 [rand.eng.lcong]/3）gcc/clang 编译拒绝，ftlc 接受 rc=0（#1002 item 2）。
