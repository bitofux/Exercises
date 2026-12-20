/*
 * PROJECT : EXERCISES
 * FILE    : 1.introduction_thread.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-20
 * BRIEF   : 线程
 */

#include <iostream>
#include <thread>

void function1() { std::cout << "Beauty is only skin-deep" << std::endl; }

int main() {
    std::thread t1{function1};
#if 1
    if (t1.joinable()) {
        t1.join();  // 主线程会等待子线程
    }
#endif
#if 0
    t1.detach();  // 子线程与主线程分离

    if (t1.joinable()) {  // 分离之后就不可在join
        t1.join();
    }
#endif

    return 0;
}
