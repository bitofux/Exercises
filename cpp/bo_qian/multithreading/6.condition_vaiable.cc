/*
 * PROJECT : EXERCISES
 * FILE    : 6.condition_vaiable.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-20
 * BRIEF   : 条件变量：同步线程的执行顺序
 */

#include <deque>
#include <iostream>
#include <thread>
#include <mutex>
#include <unistd.h>
#include <condition_variable>

std::deque<int> data_queue;
std::mutex mu;
std::condition_variable cv;

void producer() {
    int count = 10;
    while (count > 0) {
        sleep(10);
        std::unique_lock<std::mutex> lock{mu, std::defer_lock};
        lock.lock();

        data_queue.push_back(count);

        lock.unlock();
        cv.notify_one();

        count--;
    }
}

void consumer() {
    while (true) {
        std::unique_lock<std::mutex> lock{mu, std::defer_lock};
        lock.lock();

        cv.wait(lock, [&]() { return !data_queue.empty(); });

        int data = data_queue.back();
        data_queue.pop_back();

        // int data = 0;
        // if (!data_queue.empty()) {
        //     data = data_queue.back();
        //     data_queue.pop_back();
        // }

        lock.unlock();

        std::cout << "data: " << data << std::endl;
    }
}

int main() {
    std::thread t1{producer};
    std::thread t2{consumer};

    t1.join();
    t2.join();

    return 0;
}
