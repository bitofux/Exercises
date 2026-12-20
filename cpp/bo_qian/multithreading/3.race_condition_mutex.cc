/*
 * PROJECT : EXERCISES
 * FILE    : 3.race_condition_mutex.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-20
 * BRIEF   : 竞争条件(尤其是数据竞争)和锁
 *
 * 避免数据竞争的多个方法：
 * 1. 使用互斥锁来同步数据访问
 * 2. 不要泄漏数据的句柄给外部，例如返回一个数据的引用或者指针
 * 3. 合适设计接口
 */

#include <fstream>
#include <iostream>
#include <thread>
#include <mutex>

namespace thread {
// 互斥锁
std::mutex mu;

// 共享数据
// 这个函数内部的std::cout万一发生异常了呢？那么不会再继续往下执行
// 那么另外一个线程就不可能再拿到锁继续往下执行了
void print_shared(std::string msg, int i) {
    mu.lock();
    std::cout << msg << ": " << i << "\n";
    mu.unlock();
}

// 但其实这样也会出现问题，cout是一个全局对象，在其他地方也会被使用
// 因此我们可自己创建一个输出对象
void print_shared(int i, std::string msg) {
    std::lock_guard<std::mutex> gu{mu};
    std::cout << msg << ": " << i << "\n";
}

class LogFile {
private:
    std::mutex _mu;
    std::ofstream _f;

public:
    explicit LogFile()
        : _f{"output.txt"} {}
    void print_shared(std::string msg, int i) {
        std::lock_guard<std::mutex> lg{_mu};
        _f << msg << ": " << i << "\n";
    }
    ~LogFile() {
        if (_f.is_open()) {
            _f.close();
        }
    }
};
}  // namespace thread

int main() {
    thread::LogFile lf;
    std::string msg{"from t1"};
    std::string msg1{"from main"};
    std::thread t1{[msg, &lf]() {
        for (int i = 0; i < 100; i++) {
            lf.print_shared(msg, i);
        }
    }};

    for (int i = 0; i < 100; ++i) {
        lf.print_shared(msg1, i);
    }

    if (t1.joinable()) {
        t1.join();
    }

    return 0;
}
