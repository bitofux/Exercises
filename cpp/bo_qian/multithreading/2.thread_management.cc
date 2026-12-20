/*
 * PROJECT : EXERCISES
 * FILE    : 2.thread_management.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-20
 * BRIEF   : 线程管理
 */

#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <utility>

class fuctor {
public:
    void operator()(std::string msg) {
        msg = "i am t1";
        std::cout << "from t1" << "(" << std::this_thread::get_id() << ")" << ": " << msg
                  << std::endl;
    }
};

int main() {
#if 0
  // 传递引用，不仅需要fuctor的函数参数是左值引用，而且传递参数的时候需要使用std::ref包裹
    std::string msg{"i am t2"};
    std::thread t1{fuctor{}, std::ref(msg)};

    try {
        std::this_thread::sleep_for(std::chrono::nanoseconds{500000000});
        std::cout << "from main" << "(" << std::this_thread::get_id() << ")" << ": " << msg
                  << std::endl;
    } catch (...) {
        t1.join();
        throw;
    }

    if (t1.joinable()) {
        t1.join();
    }

#endif
#if 0
    // 若是主线程不再使用某个资源，那么可直接移动
    std::string msg{"i am t2"};
    std::thread t1{fuctor{}, std::move(msg)};

    std::this_thread::sleep_for(std::chrono::nanoseconds{500000000});
    std::cout << "from main(" << std::this_thread::get_id() << "): " << msg.size() << std::endl;

    if (t1.joinable()) {
        t1.join();
    }
#endif
    // 线程数超过可用核心数会带来大量的上下文切换，这会降低机器的性能，因此最多不超过当前机器最大支持的核心数
    std::cout << std::thread::hardware_concurrency() << std::endl;

    return 0;
}
