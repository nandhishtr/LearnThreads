// Producer - Consumer with std::condition_variable
// One producer thread pushes numbers 1–10 into a shared std::queue<int>. 
// Two consumer threads pop and print.
// A shared std::queue<int>, a std::mutex, a std::condition_variable, and a bool finished flag
// Producer thread locks, push, unlocks, then call notify_all()after each push. 
// Locks, sets finished = true when done, unlocks, notifies.
// Consumer thread in a while loop, lockc, call cv.wait(lock, predicate) 
// the predicate is the condition to return true when the queue is not empty OR finished is true
// pop, print. exit the loop if finished is true and queue is also empty
// unlock mutex if it still is not the case

#include <thread>
#include <iostream>
#include <condition_variable>
#include <queue>

std::queue<int> data;
std::mutex m;
bool finished{false};
std::condition_variable cv;

void producer() {
    for (int i{1}; i <= 10; i++) {
        std::unique_lock lk(m);
        data.push(i);
        lk.unlock();
        cv.notify_all();
    }
    std::unique_lock lk(m);
    finished = true;
    lk.unlock();
    cv.notify_all();
}

void consumer() {
    while (true) {
        std::unique_lock lk(m);
        cv.wait(lk, []() {
                return (!data.empty() || finished);
            });
        if (!data.empty()) {
            std::cout << data.front() << std::endl;
            data.pop();
        }
        if (finished && data.empty()) {
            break;
        }
        lk.unlock();
    }
}

int main() {
    std::thread p(producer);
    std::thread c1(consumer);
    std::thread c2(consumer);
    p.join();
    c1.join();
    c2.join();
    return 0;
}