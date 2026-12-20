/*
 * PROJECT : EXERCISES
 * FILE    : 5.unique_lock.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-20
 * BRIEF   : unique_lock and lazy initialization(延迟初始化)
 *
 * 相比较于lock_guard更加灵活，但是也更加的重
 */

#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>

class LogFile {
public:
    // 若不想在定义LogFile对象时不打开文件，在调用print_shared时
    // 在进行打开，那么就需要考虑多个线程进入print_shared时保证线程安全
    LogFile() = default;

    void print_shared(std::string msg, int i) {
        // 这个做法虽然保证了线程安全，但是每个线程在调用print_shared时
        // 就需要先拿到lock1这把锁，拿到之后去判断is_open()的值，浪费cpu的时钟周期
        // 可使用更加轻量的做法
#if 0
        {
            std::unique_lock<std::mutex> lock1{mu1_};
            if (!f_.is_open()) {
                f_.open("output.txt");
            }
        }
#endif
        // call_once内部的lambda仅仅只会被一个线程调用执行一次
        std::call_once(flag_, [&]() -> void {
            if (!f_.is_open()) {
                f_.open("output.txt");
            }
        });
        // 可定义lock变量时，不立刻实行枷锁
        std::unique_lock<std::mutex> lock{mu_, std::defer_lock};
        // do sth

        // 到了临界区，可直接加锁
        lock.lock();
        f_ << msg << ": " << i << "\n";

        // 临界区执行完之后，其他的无需再进行加锁，可直接释放，控制锁的粒度

        lock.unlock();

        // do sth;
    }

private:
    std::mutex mu_;
    // std::mutex mu1_;
    std::once_flag flag_;
    std::ofstream f_;
};

int main() {
    LogFile lf;
    std::thread t1{[&lf]() -> void {
        for (int i = 0; i <= 10; ++i) lf.print_shared("i am t1", i);
    }};

    for (int i = 0; i <= 20; ++i) {
        lf.print_shared("i am main", i);
    }

    if (t1.joinable()) {
        t1.join();
    }

    return 0;
}
