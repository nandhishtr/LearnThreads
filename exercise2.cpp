// Exercise to solve data race with 1. mutex lock, unlock
// 2. with lock_guard for auto managing "RAII"

#include <thread>
#include <iostream>

int counter = 0;
std::mutex m;
// void dataRaceCheck() {
//     for (int i{}; i < 100000; i++) {
//         m.lock();
//         counter++;
//         m.unlock();
//     }
// }

void dataRaceCheck() {
    for (int i{}; i < 100000; i++) {
        std::lock_guard<std::mutex> lock(m);
        //std::lock_guard lock(m); also works since c++17
        counter++;
    }
}

int main() {
    std::thread t1(dataRaceCheck);
    std::thread t2(dataRaceCheck);
    std::thread t3(dataRaceCheck);
    t1.join();
    t2.join();
    t3.join();
    std::cout << "Counter value expected: 300000, result: " << counter << std::endl;
    return 0;
}