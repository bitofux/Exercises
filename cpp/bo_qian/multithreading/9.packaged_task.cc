/*
 * PROJECT : EXERCISES
 * FILE    : 9.packaged_task.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-21
 * BRIEF   : packaged_task
 *
 * 三种方法get a future
 * 1. promise: get_future
 * 2. packaged_task: get_future
 * 3. async: get_future
 */

#include <deque>
#include <iostream>
#include <future>
#include <condition_variable>
#include <mutex>
#include <thread>

// 在多线程场景下，有一个任务队列，子线程不断的在队头获取任务执行
// 主线程将任务压入到队列中，这个队列的类型是一个任务类型，这个任务类型可以有很多
// 但是当这个任务执行完毕之后，主线程想要获得其执行结果的话，却是比较复杂的
// 但是使用std::packaged_task的话就不那么复杂了 它只支持移动，不支持拷贝

// 任务队列
std::deque<std::packaged_task<int()>> data_queue;

// 锁和条件变量
std::mutex mu;
std::condition_variable cv;

void thread_one() {
    // 获取任务
    std::unique_lock<std::mutex> lock{mu};
    // 若队列为空就睡眠等待被唤醒
    cv.wait(lock, []() { return !data_queue.empty(); });

    // 提取所有任务（使用vector动态大小）
    std::deque<std::packaged_task<int()>> tasks;
    while (!data_queue.empty()) {
        tasks.push_back(std::move(data_queue.front()));
        data_queue.pop_front();
    }

    // 释放锁
    lock.unlock();

    // 执行任务
    for (auto& val : tasks) {
        val();
    }
}

int func(int x) {
    int res = 1;
    for (int i = x; i > 0; i--) {
        res = i * res;
    }

    return res;
}

int main() {
    // 先启动一个线程
    std::thread t1{thread_one};

    // 打包两个任务
    std::packaged_task<int()> pt{std::bind(func, 4)};
    std::packaged_task<int()> pt1{[]() -> int { return 28; }};
    // 关键：使得主线程在子线程执行完任务之后，获得这个任务的结果
    auto fu = pt.get_future();
    auto fu1 = pt1.get_future();

    // 将其加入队列
    {
        std::lock_guard<std::mutex> lock{mu};
        data_queue.push_back(std::move(pt));
        data_queue.push_back(std::move(pt1));
    }

    // 通知子线程执行
    cv.notify_one();

    // 可很方便的获取子线程执行任务的结果
    // 但需要注意的是要对子线程进行join，因为使用的是std::thread + std::future
    // 它只会获取子线程计算任务结果 但是不会管理线程资源 std::async +
    // std::future是可以自动管理线程资源的，但也要注意保存std::async的结果
    // 否则不保存的话，临时返回结果析构就会导致主线程自动join并阻塞等待子线程执行完毕
    std::cout << "pt: " << fu.get() << "\n";
    std::cout << "pt1: " << fu1.get() << "\n";

    // 等待子线程完成
    t1.join();

    return 0;
}
