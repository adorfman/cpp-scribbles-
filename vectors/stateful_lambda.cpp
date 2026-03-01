#include <iostream>
#include <functional>
#include <utility>

void myInvoke(const std::function<void()>& fn) {
    fn();
}

int main() {
    int i = 0;

    // Lambda captures 'i' by value and is mutable
    auto count = [i]() mutable {
        std::cout << ++i << '\n';
    };

    // Wrap in std::ref to ensure shared state
    myInvoke(std::ref(count));
    myInvoke(std::ref(count));
    myInvoke(std::ref(count));

    return 0;
}
