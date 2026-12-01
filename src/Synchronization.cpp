#include "../headers/Synchronization.h"

#include <atomic>
#include <barrier>
#include <chrono>
#include <iostream>
#include <mutex>
#include <random>
#include <semaphore>
#include <thread>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

namespace
{
class SpinLock
{
  private:
    atomic_flag flag = ATOMIC_FLAG_INIT;

  public:
    void lock()
    {
        while (flag.test_and_set(memory_order_acquire))
            this_thread::yield();
    }
    void unlock()
    {
        flag.clear(memory_order_release);
    }
};

template <class Lock>
long long measure(int threadCount, int rounds, Lock& lock)
{
    string output;
    output.reserve(static_cast<size_t>(threadCount) * rounds);
    vector<thread> threads;
    auto start = Clock::now();
    for (int id = 0; id < threadCount; id++)
        threads.emplace_back([&, id]() {
            mt19937 generator(static_cast<unsigned int>(Clock::now().time_since_epoch().count()) + id);
            uniform_int_distribution<int> character(33, 126);
            for (int i = 0; i < rounds; i++)
            {
                lock.lock();
                output += static_cast<char>(character(generator));
                lock.unlock();
            }
        });
    for (thread& thread : threads)
        thread.join();
    return chrono::duration_cast<chrono::microseconds>(Clock::now() - start).count();
}

class SemaphoreLock
{
  private:
    counting_semaphore<1> semaphore{1};
  public:
    void lock() { semaphore.acquire(); }
    void unlock() { semaphore.release(); }
};

class MonitorLock
{
  private:
    mutex mtx;
  public:
    void lock() { mtx.lock(); }
    void unlock() { mtx.unlock(); }
};

class SpinWaitLock
{
  private:
    atomic<bool> busy{false};
  public:
    void lock()
    {
        while (busy.exchange(true, memory_order_acquire))
            for (int i = 0; i < 32; i++)
                this_thread::yield();
    }
    void unlock() { busy.store(false, memory_order_release); }
};
}

void RunSynchronizationRace(int threadCount, int rounds)
{
    mutex mutexLock;
    SemaphoreLock semaphoreLock;
    SpinLock spinLock;
    SpinWaitLock spinWaitLock;
    MonitorLock monitorLock;
    cout << "Примитив\tВремя, мкс\n";
    cout << "Mutex\t\t" << measure(threadCount, rounds, mutexLock) << '\n';
    cout << "Semaphore\t" << measure(threadCount, rounds, semaphoreLock) << '\n';
    cout << "SpinLock\t" << measure(threadCount, rounds, spinLock) << '\n';
    cout << "SpinWait\t" << measure(threadCount, rounds, spinWaitLock) << '\n';
    cout << "Monitor\t\t" << measure(threadCount, rounds, monitorLock) << '\n';

    barrier benchmarkBarrier(threadCount);
    vector<thread> barrierThreads;
    auto start = Clock::now();
    for (int id = 0; id < threadCount; id++)
        barrierThreads.emplace_back([&]() {
            for (int i = 0; i < rounds; i++)
                benchmarkBarrier.arrive_and_wait();
        });
    for (thread& thread : barrierThreads)
        thread.join();
    cout << "Barrier\t\t"
         << chrono::duration_cast<chrono::microseconds>(Clock::now() - start).count() << '\n';

    barrier startLine(threadCount);
    vector<thread> runners;
    mutex outputLock;
    cout << "Старт гонки: ";
    for (int id = 0; id < threadCount; id++)
        runners.emplace_back([&, id]() {
            startLine.arrive_and_wait();
            mt19937 generator(static_cast<unsigned int>(Clock::now().time_since_epoch().count()) + id);
            uniform_int_distribution<int> character(33, 126);
            lock_guard<mutex> guard(outputLock);
            cout << static_cast<char>(character(generator));
        });
    for (thread& thread : runners)
        thread.join();
    cout << "\n";
}
