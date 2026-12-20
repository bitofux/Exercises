/*
 * PROJECT : EXERCISES
 * FILE    : 14_test.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-14
 * BRIEF   :
 */

#include <iostream>

class Base {
public:
    Base() { test(); }
    virtual void test() { std::cout << "Base::test()\n"; }

    virtual ~Base() { test(); }
};

class Derived : public Base {
public:
    Derived() = default;
    void test() { std::cout << "Derived::test()\n"; }
    ~Derived() = default;
};

int main() {
    Derived d;

    return 0;
}
