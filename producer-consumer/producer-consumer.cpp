/*


    * Spurious wakeups: Always use a predicate with wait() to avoid false wakeups.

    * Lost notifications: If notify_one() is called before wait(), the signal is
      lost. Use a shared state variable (e.g., bool ready = false;) in the
      predicate to prevent this.

    * Not copyable or movable: std::condition_variable is neither copyable nor
      movable.

*/

#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <cstdio>

std::queue<int> data_queue;
std::mutex mtx;
std::condition_variable cv;
bool done = false;

void producer() {
    for (int i = 0; i < 50; ++i) {

        //std::this_thread::sleep_for(std::chrono::milliseconds(1));

        std::lock_guard<std::mutex> lock(mtx);
        data_queue.push(i);
        printf("Produced: %i\n", i );
        cv.notify_one();

    }
    done = true;
    cv.notify_all();
}

void consumer(int id) {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [] { return !data_queue.empty() || done; });

        if (data_queue.empty() && done) break;

        int value = data_queue.front();
        data_queue.pop();

        printf("Consumed: %i in %i\n", value, id );
    }
}

void consumer1() {
    return consumer(1);
}

void consumer2() {
    return consumer(2);
}

int main() {
    std::thread t1(producer);
    std::thread t2(consumer1);
    std::thread t3(consumer2);

    t1.join();
    t2.join();
    t3.join();
    return 0;
}
