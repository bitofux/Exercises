/*
 * PROJECT : EXERCISES
 * FILE    : 1.variable_output.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-16
 * BRIEF   : 变量和输出
 */

#include <ios>
#include <iostream>

// 变量的声明和使用
void test1() {
    // 定义一个整型变量，未初始化
    int age;

    // 定义并初始化一个整型变量
    int height = 20;

    // 定义并初始化一个双精度浮点型变量
    double weight = 65.5;

    // 定义并初始化一个字符变量
    char gender = 'M';

    // 定义并初始化两个整型变量a和b
    int a = 5, b = 10;

    // 计算两个整型变量a和b的和
    int sum = a + b;

    // 将sum进行输出
    std::cout << "sum: " << sum << std::endl;
}

// 输出内容到屏幕
void test2() {
    // 输出字符串常量
    std::cout << "hello world" << std::endl;

    // 输出整型变量
    int number = 20;
    std::cout << "number: " << number << std::endl;

    // 输出双精度浮点数
    double pi = 3.1415926;
    std::cout << "pi: " << pi << std::endl;

    // 输出字符型变量
    char ch = 'A';
    std::cout << "ch: " << ch << std::endl;

    // 输出布尔值
    bool truth = true;
    std::cout << std::boolalpha;
    std::cout << "truth: " << truth << std::endl;
}

// 练习
void test3() {
    // 定义初始化一个变量pai_val数值为 3.14，初始化一个int类型的变量int_val变量值为5，分别输出这两个变量的值。
    float pai_val = 3.14;
    int int_val = 5;
    std::cout << "pai_val: " << pai_val << "\nint val: " << int_val << std::endl;

    // 初始化一个bool变量数值为-100，输出bool变量的值，看看是true还是false
    bool bo = -100;
    std::cout << std::boolalpha;
    std::cout << "bo: " << bo << std::endl;
}
int main() {
    test1();

    test2();

    test3();

    return 0;
}
