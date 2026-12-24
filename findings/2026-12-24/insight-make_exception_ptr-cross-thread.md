<!-- doc-class: normative -->
# 心得体会 · make_exception_ptr 的存在理由：跨线程异常传播（2026-12-24）

## 一、核心难点只在多线程
- 单线程里不成问题：异常在当前线程 try/catch 住，需要带走就拷贝一份、`return current_exception()` 就完了。
- 多线程里才有这个困难：一个线程里抛出的异常，主线程**抓不住**——线程函数里的异常若没被本线程 catch，
  程序直接 `std::terminate()`（标准 [except.terminate]: 线程初始函数退出经异常）。
- 所以标准委员会（N2061 Beman Dawes → N2107 Maurer/Meredith → N2179 Peter Dimov → LWG DR109 改名
  make_exception_ptr → C++11）做了 `exception_ptr` + `current_exception` + `rethrow_exception` +
  `make_exception_ptr`（原 copy_exception）这一组，**全部动机就是跨线程**：
  N2179 开篇原文："enables a library to move an exception from one thread to another"；
  DR 744 直言这是 "the original motivation for this API"。

## 二、maintainer（Cubbi）的改法为什么非常到位
Cubbi revid 192670 的 Notes 与 example 抓住了核心思想：
- Notes："make_exception_ptr creates an exception_ptr without the program having to throw and catch
  the exception. It is intended for code that hands an error over to another part of the program,
  typically another thread ... for example promise.set_exception(std::make_exception_ptr(e))"。
- Example：worker 线程 `read_sensor(std::promise<double> result, bool connected)`，
  失败时 `result.set_exception(std::make_exception_ptr(std::runtime_error("sensor not connected")))`，
  主线程 `double value = f.get();` 在一个普通 `try { } catch (const std::exception& e)` 里。

## 三、operator 的提炼（本次心得点的来源）
1. 它存在的理由**不是**解决同线程/同进程里的问题，而是解决**跨线程**的问题。
2. 使用者可以在主线程直接 try-catch 住那个工作线程里抛出的异常——这是大家最诟病、最头痛的一件事
   （「线程里的异常，主线程抓不住」）。
3. 这比传统「统一 handler」的机制还高明：统一 handler 毕竟要自己写集中处理函数；
   而 promise/future 是 **`future.get()` 直接取回来** —— get 的结果是两可的：要么是数据，要么是异常，
   取到异常就在调用 get 的线程里被抛出（标准 [futures.unique.future] get(): 若 shared state 存的是异常，
   则抛出之）。等于线程里发生的问题到了主线程直接暴露出来。
4. 因此我上一版用 `report_error(exception_ptr)` 收集 catch 里的异常再分派的例子，
   虽能演示 exception_ptr，却把它写成了「同线程的二次分派」，没体现跨线程这一 raison d'être。

## 四、与标准/实现对应
- 标准 17.9.7 [propagation]：`make_exception_ptr(E e)` Effects: as if `try{throw e;}catch(...){return current_exception();}`
  （N2179 注释：provided for convenience and efficiency reasons）。
- `promise::set_exception(exception_ptr)` 把异常存进 shared state；`future::get()` 若存的是异常则重抛。
- std::async / std::packaged_task 也走同一条路（把异常装 exception_ptr 交给 future）。
- 实测：Cubbi 的 example 代码在 GCC 16.2 与 g++-11.4 编译运行，输出 `reading: 21.5` /
  `error: sensor not connected`，与页面 Possible output 一致。

## 五、结论
写 API 例子应先答「它的存在理由是什么」：make_exception_ptr 的存在理由 = 让异常能跨越线程边界，
由等待结果的线程在 `future.get()` 处重新抛出；核心场景是多线程，不是同线程兜底。
