/*
 * PROJECT : EXERCISES
 * FILE    : 8.callable_objects.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-21
 * BRIEF   : 可调用对象
 */

#include <thread>
#include <utility>

class A {
public:
    void f(int x, char c) {}
    long g(double x) { return 0; }
    int operator()(int N) { return 0; }
};

void foo(int x) {}

int main() {
    // 实例化A类型的对象
    A a;

    std::thread t1{a, 6};            // 产生拷贝
    std::thread t2{std::ref(a), 6};  // 可传递引用

    std::thread t3{A{}, 6};  // 产生移动

    std::thread t4{&A::f, a, 10, 'w'};   // 使用成员，但是a对象依然会被拷贝
    std::thread t5{&A::f, &a, 10, 'a'};  // 使用成员函数，使用a的地址

    // 当不再需要a对象的时候，可提前终止它的生命周期，将其
    // 变成xvalue
    std::thread t8{std::move(a), 30};
    // 使用lambda
    std::thread t6{[](int x) { return x * x; }, 6};

    // 使用全局函数
    std::thread t7{foo, 20};

    // 都可应用到std::bind,std::async,std::call_once
}
