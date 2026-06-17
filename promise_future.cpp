// promise + thread is manual way of handling whatever async is doing
// we need promise + thread or async when the thread executing has to return something
// steps with a promise
// 1. create a promise
// 2. extract future
// 3. pass promise to the thread, a promise can only moved, not copyable
// 4. set promise value in the thread
// 5. join() the thread
// 6. future.get() to access the returned value from thread
// 5 & 6 can be interchanged, mostly works but ideally, join first and then get so that
// thread has finished working
// if 6 first then 5, .get() is returned once p value is set

#include <thread>
#include <iostream>
#include <future>
#include <chrono>

using namespace std::chrono_literals;

void computeSum(std::promise<int> p, int a, int b) {
    std::this_thread::sleep_for(1000ms);
    p.set_value(a + b);
}

int main() {
    std::promise<int> p;
    auto fut = p.get_future();
    std::thread t(computeSum, std::move(p), 4, 5);
    t.join();
    std::cout << "Sum: " << fut.get() << std::endl;
    return 0;
}