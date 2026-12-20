/*
 * PROJECT : EXERCISES
 * FILE    : 4.deadlock.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-20
 * BRIEF   : 死锁
 */

#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>

using std::mutex;

/*
 *
 * 避免死锁的一些方法：
 * 1. 预检查是否需要对单个互斥锁变量进行加锁
 * 2. 不随便调用其他用户函数或者系统函数，因为可能不清楚它内部做了什么
 * 3. 若确定使用两个以上的锁，那么请使用标准库提供的std::lock来锁定它们，它内部提供一些死锁避免算法
 * 4. 相同的顺序锁定互斥体
 *
 *
 * 锁粒度太小，容易死锁
 * 锁粒度太大，线程会花很多时间去等待资源空闲
 */

class LogFile {
public:
    explicit LogFile()
        : f_{"output.txt"} {}
#if 0
    // 产生死锁
    void print_shared(std::string msg, int i) {
        std::lock_guard<std::mutex> lg{mu_};
        std::lock_guard<std::mutex> lg1{mu1_};
        f_ << msg << ": " << i << "\n";
    }

    void print_shared1(std::string msg, int i) {
        std::lock_guard<std::mutex> lg1{mu1_};
        std::lock_guard<std::mutex> lg{mu_};
        f_ << msg << ": " << i << "\n";
    }
#endif
#if 0
    // 两个执行函数中的加锁顺序要一致
    void print_shared(std::string msg, int i) {
        std::lock_guard<std::mutex> lg{mu_};
        std::lock_guard<std::mutex> lg1{mu1_};
        f_ << msg << ": " << i << "\n";
    }

    void print_shared1(std::string msg, int i) {
        std::lock_guard<std::mutex> lg{mu_};
        std::lock_guard<std::mutex> lg1{mu1_};
        f_ << msg << ": " << i << "\n";
    }
#endif
    void print_shared(std::string msg, int i) {
        std::lock(mu_, mu1_);
        std::lock_guard<std::mutex> lg{mu_, std::adopt_lock};
        std::lock_guard<std::mutex> lg1{mu1_, std::adopt_lock};
        f_ << msg << ": " << i << "\n";
    }

    void print_shared1(std::string msg, int i) {
        std::lock(mu_, mu1_);
        std::lock_guard<std::mutex> lg{mu_, std::adopt_lock};
        std::lock_guard<std::mutex> lg1{mu1_, std::adopt_lock};
        f_ << msg << ": " << i << "\n";
    }

    ~LogFile() {
        if (f_.is_open()) {
            f_.close();
        }
    }

private:
    std::ofstream f_;
    std::mutex mu_;
    std::mutex mu1_;
};

int main() {
    LogFile lf;
    std::thread t1{[&lf]() {
        for (int i = 0; i < 100; ++i) {
            lf.print_shared("from t1", i);
        }
    }};

    for (int i = 0; i < 100; ++i) {
        lf.print_shared1("from main", i);
    }

    if (t1.joinable()) {
        t1.join();
    }

    return 0;
}
