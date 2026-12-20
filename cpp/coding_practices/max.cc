/*
 * PROJECT : EXERCISES
 * FILE    : max.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-12-21
 * BRIEF   :
 */
#include <cstdio>
#include <iostream>

template <typename T>
T max(T value) {
    return value;
}

template <typename T, typename... Args>
T max(T first, Args... args) {
    T result_value = max(args...);
    if (first > result_value) {
        return first;
    }

    return result_value;
    // return max(args...);
}

int main() {
    std::cout << max(10, 2, 34, 20) << "\n";

    return 0;
}
