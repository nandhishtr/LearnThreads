// Exercise to observe interleave, datarace. That is, multiple threads accessing same resouce. 
// In this scenario, it is std::cout, it jumbles the output. 
// If there was say a int variable and threads try to write to it, it results in data race. 
#include <thread>
#include <iostream>

int counter = 0;

void interleaveCheck(int t_id) {
    for (int i{}; i < 5; i++) {
        std::cout << "Hi from thread" << t_id << std::endl;
    }
}

void dataRaceCheck(int t_id) {
    for (int i{}; i < 100000; i++) {
        counter++;
    }
}
int main() {
    std::thread t1(interleaveCheck, 1);
    std::thread t2(interleaveCheck, 2);
    std::thread t3(interleaveCheck, 3);
    t1.join();
    t2.join();
    t3.join();
    std::thread t4(dataRaceCheck, 4);
    std::thread t5(dataRaceCheck, 5);
    std::thread t6(dataRaceCheck, 6);
    t4.join();
    t5.join();
    t6.join();
    // Every run results in a new value for the shared resource that 3 threads are trying to write
    // data race
    std::cout << "Counter value should be 300000, where as, it is: " << counter << std::endl;

    return 0;
}

// void startWork() {
//     int localVar = 42;
//     std::thread t([&localVar] () {
//         std::cout << "Value: " << localVar << std::endl;
//     });
//     t.detach(); //it keeps running rogue even after detaching but 
//     // the scope of the localVar is simply this function
//     // results in dangling reference - undefined behavior
// }