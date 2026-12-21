/*
 * PROJECT : EXERCISES
 * FILE    : 7.future_promise_async.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-21
 * BRIEF   : 异步
 */

#include <chrono>
#include <functional>
#include <future>
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>

#if 0 
// 这样获取子线程结果的方法太麻烦了，还很容易出现错误
std::mutex mu;
std::condition_variable cv;
// 传统的方法从子线程获取结果，但是要注意共享资源的线程安全问题
void factorial(int n, int& x) {
    int res = 1;

    for (int i = n; i > 0; --i) {
        res = i * res;
    }

    // std::cout << "res: " << res << "\n";

    std::unique_lock<std::mutex> lock{mu};
    x = res;

    lock.unlock();
    cv.notify_one();
}

int main() {
    int x = 0;
    std::thread t1{factorial, 4, std::ref(x)};

    // 锁管理器在构造时已经自动获取互斥量，也就是已经加锁，重复加锁会导致死锁
    // 加上std::defer_lock不会自动获取互斥量，也就是可以延迟加锁
    std::unique_lock<std::mutex> lock{mu, std::defer_lock};
    // do sth

    lock.lock();

    cv.wait(lock, [&x]() { return x != 0; });

    int data = x;

    lock.unlock();

    std::cout << "data: " << data << std::endl;

    t1.join();

    return 0;
}
#endif

#if 0
// 使用future来获取子线程执行的结果
int factorial(int n) {
    int res = 1;

    for (int i = n; i > 0; --i) {
        res = i * res;
    }

    return res;
}

int main() {
    // std::future<int> fu = std::async(std::launch::async, factorial, 4);

    // 使用std::launch::deferred，何时使用get何时计算
    std::future<int> fu = std::async(std::launch::deferred, factorial, 4);

    // do sth
    int data = 10;
    for (int i = 10; i < 100000; ++i) {
        data += i;
        std::cout << "i: " << i << "\n";
    }

    std::this_thread::sleep_for(std::chrono::seconds{1});

    std::cout << "data: " << data - fu.get() << std::endl;
}

#endif

#if 1
// 那么主线程往其他子线程传递数据呢？
// 结合promise和future

void factorial(std::future<int>& n) {
    int res = 1;

    // 若父线程未传递数据，那么n.get()会一直等待，若pro被销毁
    // 则n.get会抛出异常
    for (int i = n.get(); i > 0; --i) {
        res = i * res;
    }

    std::cout << "res: " << res << "\n";
}

int main() {
    std::promise<int> pro;
    std::future<int> fu = pro.get_future();

    // 保存async返回的future，防止析构时阻塞
    // std::launch::async一定会创建子线程
    // std::launch::deferred在调用get/wait时执行，可能在当前线程执行
    auto result = std::async(std::launch::async, factorial, std::ref(fu));

    pro.set_value(10);

    // 等待异步任务完成
    result.get();
}

#endif
