/*
 * PROJECT : EXERCISES
 * FILE    : bind.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-21
 * BRIEF   : 函数适配器 std::bind 生成一个新的可调用对象
 */
#include <functional>
#include <iostream>

void print(int a, int b, int c) { std::cout << a << " " << b << " " << c << "\n"; }

int main() {
    auto f = std::bind(print, std::placeholders::_1, std::placeholders::_3, std::placeholders::_2);

    f(10,30,20);


    return 0;
}
