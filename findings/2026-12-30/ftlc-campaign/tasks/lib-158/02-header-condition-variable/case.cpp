#include <condition_variable>
#include <mutex>
#include <cstdio>
int main() {
    std::condition_variable cv;
    std::mutex m;
    bool flag = false;
    cv.notify_one();
    {
        std::unique_lock<std::mutex> lk(m);
        cv.wait_for(lk, std::chrono::milliseconds(1), [&]{ return flag; });
    }
    printf("ok\n");
    return 0;
}
