// [exec.sync.wait] / P2300R10+P3396R0 (C++26, <execution>) - cppreference cpp/thread/this_thread/sync_wait:
//   auto sync_wait(sender auto snd) requires always-sends-some-values<snd>
//     -> optional<tuple<value-sent-by<snd>>>;
// Blocks the current thread until the sender completes, then returns its value tuple.
// Probe: look the standard consumer up by name (std::this_thread::sync_wait).
#include <execution>
#include <thread>
int main() {
  auto& f = std::this_thread::sync_wait;
  (void)f;
}
