// atomic variable avoids deadlock situations, no mutex locking needed, has no OS blocking. 
// lock-free for small types (int, bool, pointer), in a single CPU cycle
// atomic<string> works internally with mutex logic, since string has associated, ptr, heap memory, size need to be updated

#include <thread>
#include <iostream>

std::atomic<int> counter{};

void increment() {
    for (int i{}; i < 100000; i++) {
        counter++;
    }
}

int main() {
    std::thread t1(increment);
    std::thread t2(increment);
    std::thread t3(increment);
    t1.join();
    t2.join();
    t3.join();
    std::cout << "counter value: " << counter << std::endl;
    return 0;
}