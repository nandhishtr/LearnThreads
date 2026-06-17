// launch::async launches the function in a new thread, starts execution immediately, returns future at .get()
// launch::deferred runs on main thread but the function is only executed when .get() is hit

#include <thread>
#include <iostream>
#include <chrono>
#include <future>

using namespace std::chrono_literals;

int computeSum (int a, int b) {
    std::this_thread::sleep_for(1000ms);
    return a+b;
}

int main() {
    std::future<int> fut;
    fut = std::async(std::launch::async, computeSum, 4, 5);
    std::cout << "Before get" << std::endl;
    std::cout << "Sum: " << fut.get() << std::endl;
    std::cout << "After get" << std::endl;
    std::this_thread::sleep_for(1000ms);
    auto fut2 = std::async(std::launch::deferred, computeSum, 4, 5);
    std::cout << "Before get" << std::endl;
    std::cout << "Sum: " << fut2.get() << std::endl;
    std::cout << "After get" << std::endl;
    return 0;

}