# FTLC 背后是否有 AI——公开信息取证（2026-12-30）

来源：web_search/web_fetch（bing/google/deepseeksearch/freeserp） + GitHub API。机器 HP。

## 1. 团队/产品自己说的
- Hacker News 帖「C/C++: Faster Than Light Compiler」(item 51066178) 中 Rysana 团队成员原话：
  - "It exists because our coding agents got way too fast this year relative to the compilers that were bottlenecking them."
  - "You're not gonna need any third party code in the near future."（答第三方库缺失）
- 产品页 https://rysana.com/ftlc（web_fetch 1908 字符）：405× faster to build（RocksDB 1.98s vs GCC 19m7s 单线程）、1.21× faster to run、1.74× smaller binaries；"An agent should never wait for a build."
- docs/agents.md 标题 "FTLC for coding agents"；第一条 "No prebuilt libraries"。
- Rysana 自称 AI 模型比常规快 10000×（maccus.fr 报道引），细节要登录。

## 2. 外部报道
- maccus.fr/en/ftlc-compiler-ai-agents/（12-29）标题「FTLC compiles C++ 41 times faster than GCC because AI agents kept waiting」。
- appdevelopermagazine.com/ftlc-compiler-release-benchmark/：-c 目标文件含源码文本（源码+绝对路径），链接期一次编译全程序；Lemire benchmark 详述。
- Daniel Lemire（TELUQ 教授，12-26）实测：13 库 GCC16 169s vs FTLC 4.1s（41×，单核 -O3）；-O0 GCC 78s；多核 75s vs 2.4s；FTLC 自编译 225k 行单 TU：GCC 483s/6.9GB vs FTLC 11.7s/1.4GB 单核、2.3s/2.9GB 多核。**运行平均慢 8%**（CRoaring 一例慢 20×，Lemire 自己打补丁修好→快 4%）；结论 "I would not ship software compiled with FTLC today"。
- HN 讨论：作者匿名被质疑（CEO X 号 @jrysana、只有两人回复、无简介、AI 生成博客/视频），"Theranos-grade 怀疑但这个编译器确实跑出宣称数字"。

## 3. GitHub 数据（API 现查）
- created_at 2026-12-25T16:00:50Z；13 releases（0.4.22 12-25 19:19Z → 0.5.5 12-29 14:02Z）；stargazers 2046、forks 129、subscribers 13、open_issues 680。
- commit 作者 rysana-bot[bot]；contributors 只有 rysana-bot[bot] 1 个。
- issue 文本统计：提到 "Astra" 60、写 "written by GPT" 49、"Found and written by" 65、"Claude" 85、"GPT-6" 58（多为用户侧 AI agent pakompom/blagodus 等提交的 bug，说明社区也是 AI agent 在测）。
- 我们已提：#1180、#1181（作者 nickhuang99），#1180 评论 8196930818（12-29T19:15:32Z）。

## 4. 结论/建议
- 是 AI 参与做编译器的产物（团队自述 + 社区大量 AI-agent issue + 外界报道），且发布 5 天即 2046 star。
- 联系建议：其公开渠道=GitHub issues + X @jrysana；建议以「高质量实测报告」的方式（支持矩阵 + bug + 补丁）进入他们 issue 区，不主动攀附；保持独立评测者身份。
