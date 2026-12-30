# 10-scoped-lock

## 判定

**支持**

## 为什么引入（why）

P0156R2 引入 std::scoped_lock：多互斥量 RAII 锁（用 std::lock 防死锁算法）并定义 adopt_lock 构造，动机是替代手写的 std::lock + lock_guard 组合。

## 文档（本地 cppreference 镜像）

cppreference: thread/scoped_lock.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: 两线程以相反顺序锁 (m1,m2)/(m2,m1) 各 1000 次 counter=2000 无死锁、adopt_lock 单锁、单参 CTAD；probe_try_and_owns.cpp: adopt_lock 多锁 + 500+500 次双锁；neg_no_members.cpp: C++17 scoped_lock 无 owns_lock/try_lock → 三方都拒 cc=1。三方 md5 b99ef6cb614d77469ac4d9b01a0afedb / b2c0a45c02d244c2c6f0bc4033954050 一致。FTM: __cpp_lib_scoped_lock=201703L 三方一致。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
