<!-- doc-class: normative -->
# 笔记 14：terminate handler 为什么必须 abort() 而不能 exit()（操作员提问解答，2026-12-24）

## 一、问题
操作员问：「关于不使用 exit 而要使用 abort 的原因，是静态解析一定要 coredump 才安全吗？这个我不是特别理解，你解释一下。」

**不是**「必须 coredump 才安全」。coredump 只是 abort() 的副产品（受 ulimit -c 控制），不是要求。
真正的理由有两条，都是标准原文支撑的：

## 二、标准条文（本地 /mnt/sda3/diabloforum/cxx-2026-12-02/ 逐字）
1. **[terminate.handler]/2（Required behavior）**：
   "A terminate_handler shall terminate execution of the program without returning to the caller."
   → handler 必须终止程序、**不得返回**。exit()/abort() 都不返回，所以两者都满足"不返回"这一条——
   但下一条决定了选哪个。
2. **[terminate.handler]/3（Default behavior）**：
   "The implementation's default terminate_handler calls abort()."
   → 标准给默认 handler 选的就是 abort()。
3. **[support.start.term]/4-5（abort 的语义）**：
   "The program is terminated **without executing destructors** for objects of automatic, thread, or static storage
   duration and **without calling functions passed to atexit()**."
4. **[support.start.term]/9（exit 的语义）**：
   "First, objects with thread storage duration ... are destroyed. **Next, objects with static storage duration are
   destroyed and functions registered by calling atexit are called.** ..."
5. **[except.terminate]/1（terminate 什么时候被调用）**：未捕获异常、noexcept 函数里抛异常、栈展开中析构抛异常、
   **静态/线程存储对象初始化或析构抛异常**（1.5/1.6）、atexit 注册的函数抛异常（1.7）等——
   也就是说，**进入 terminate handler 时，程序状态往往已经坏掉了**：可能正处在某个静态对象的析构途中、
   或异常处理机制本身已放弃。

## 三、为什么 exit() 不安全（机制推理 + 实测）
- terminate handler 里调 exit()：exit 会去**销毁所有静态对象并调用所有 atexit 函数**。
  若 terminate 本来就来自某个静态对象析构（[except.terminate] 1.6），exit 就会**再次销毁同一个正在析构的对象**
  / 再跑一遍已经跑过的清理 → 重入、二次异常，甚至再触发 terminate → 未定义行为或死循环。
- abort() 什么都不跑：不调 atexit、不析构静态对象，直接死。这才是 terminate 场景想要的「止血」。
- 实测（GCC 16.2.0，/home/nick/workspace/_tmp/cas/abortexit.cpp）：
  · abort 版：输出只有 "terminate handler: abort()"，**atexit handler ran 不出现、static destructor ran 不出现**，rc=134 (SIGABRT)。
  · exit 版：输出 "terminate handler: exit(1)" 然后 **atexit handler ran**、**static destructor ran**，rc=1。
- Cubbi 的原话（User talk:Cubbi 192702）："abort() is what the default handler does, and exit() from a terminate
  handler runs atexit handlers and static destructors, which is not safe there"。
- 顺带：handler 里也不能「什么都不做就返回」——[terminate.handler]/2 要求不得返回；若真返回了，
  libstdc++ 会兜底 abort（我们 12-23 实测：去掉 std::abort() 后 exit 返回 → rc=134）。

## 四、一句话记法
abort = 立即止血、不碰任何析构与 atexit（安全）；exit = 走正常清理流程，而 terminate 场景里「正常」已不成立。
