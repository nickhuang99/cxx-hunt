# HP 验收 · cpp11-lib-batch-11（task 01a2c62d-2cc2-7ade-ac69-618d9c8294d4，clean-room 重跑；源 01a2c61a-d5bb-7a35-8e20-f6b031f7de71 网络超时）

- 20 成员：14 支持 + 4 DIFF（1 根因）+ 2 ftlc-unsupported（13-get-money、15-put-money）→ **1 条新 issue #1516**
- HP 亲测（-std=c++11 -O0，0.5.5 / 0.5.6 / gcc 16.2）：
  - 09 setg / 10 streambuf::swap / 19 ostream::operator= / 20 ostream::swap 类外调用：ftlc 0.5.5=0 0.5.6=0 gcc=1；对照 probe_user_class（用户类 protected 成员）ftlc=1 gcc=1 → 根因=库类 access check 被跳过（`user_class=false`）
  - **#1516**（godbolt Tjqfj5hc6）正文含完整对照表 + 源码根因指针 sema_classes.cpp:2294/1632/~1600 + Dedup 段
- 查重：protected member library / streambuf protected / setg protected / basic_ostream swap protected 均 0；access check standard library→2 无关
- 结论：worker 交付真实（clean-room 重跑成功）；1 条新 issue。
