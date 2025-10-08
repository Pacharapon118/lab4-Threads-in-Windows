#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
std::queue<int> buffer;
const unsigned int MAX = 5;
std::mutex mtx;
std::condition_variable cv;
void producer()
{
    for (int i = 1; i <= 10; i++)
    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, []
                { return buffer.size() < MAX; });
        buffer.push(i);
        std::cout << "Produced: " << i << "\n";
        cv.notify_all();
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
void consumer()
{
    for (int i = 1; i <= 10; i++)
    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, []
                { return !buffer.empty(); });
        int item = buffer.front();
        buffer.pop();
        std::cout << "Consumed: " << item << "\n";
        cv.notify_all();
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}
int main()
{
    std::thread t1(producer);
    std::thread t2(consumer);
    t1.join();
    t2.join();
}