/*
 * PROJECT : EXERCISES
 * FILE    : 4.weak_ptr.cc
 * AUTHOR  : bitofux
 * DATE    : 2026-11-04
 * BRIEF   : 弱指针
 */
#include <iostream>
#include <memory>

#if 0
class Printer {
    int* m_value{};

public:
    void SetValue(int* p) { m_value = p; }

    void print() const { std::cout << "value: " << *m_value << "\n"; }
};

int main() {
    Printer pri;
    int num{};
    std::cin >> num;

    int* p = new int{num};

    pri.SetValue(p);
    if (*p > 10) {
        delete p;
        p = nullptr;
    }

    pri.print();

    delete p;
}
#endif

#if 0
class Printer {
private:
    std::shared_ptr<int> m_value{};

public:
    void SetValue(std::shared_ptr<int> p) {
        // std::cout << "count: " << p.use_count() << "\n";
        m_value = p;
        // std::cout << "count: " << p.use_count() << "\n";
    }

    void print() const {
        std::cout << "count: " << m_value.use_count() << "\n";
        std::cout << "value: " << *m_value << "\n";
    }
};

int main() {
    Printer pri;
    int num{};
    std::cin >> num;

    std::shared_ptr<int> p{new int{num}};
    pri.SetValue(p);
    if (*p > 10) {
        p = nullptr;
        std::cout << "count: " << p.use_count() << "\n";
    }

    pri.print();
}
#endif

#if 1
class Printer {
private:
    std::weak_ptr<int> m_value{};

public:
    void SetValue(std::weak_ptr<int> p) { m_value = p; }

    void print() const {
        // 判断指向的控制块内的引用计数是否为0
        if (m_value.expired()) {
            std::cout << "resource is no longer avaliable" << "\n";
            return;
        }

        auto ptr = m_value.lock();
        std::cout << "value: " << *ptr << "\n";
    }
};

int main() {
    Printer pri;
    int num{};
    std::cin >> num;

    std::shared_ptr<int> p{new int{num}};
    pri.SetValue(p);
    if (*p > 10) {
        p = nullptr;
        std::cout << "count: " << p.use_count() << "\n";
    }

    pri.print();
}

#endif
