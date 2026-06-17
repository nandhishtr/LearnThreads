// exercise to understand deadlock, resolve them
// thread t1 holds m1, waits for m2 ------- thread t2 holds m2, waits for m1
// circular dependency, permanent hang - deadlock
// fix1 - by changing the order of mutex locks to match in both threads 
//  fix1 not so efficient
// fix2 - scoped_lock 

#include <thread>
#include <iostream>
#include <chrono>

std::mutex m1;
std::mutex m2;
using namespace std::chrono_literals;

void doWork1() {
    // std::lock_guard lock1(m1);
    std::scoped_lock lock(m1, m2);
    std::this_thread::sleep_for(100ms);
    // std::lock_guard lock2(m2);
    std::cout << "Thread 1 executing " << std::endl;
}

void doWork2() {
    // std::lock_guard lock1(m2);
    std::scoped_lock lock(m2, m1);
    std::this_thread::sleep_for(200ms);
    // std::lock_guard lock2(m1);
    std::cout << "Thread 2 executing " << std::endl;
}

int main() {
    std::thread t1(doWork1);
    std::thread t2(doWork2);
    t1.join();
    t2.join();
    return 0;
}