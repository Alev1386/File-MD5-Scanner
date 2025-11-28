#include "ThreadPool.h"

ThreadPool::ThreadPool(unsigned threads)
{
    if (threads == 0)
        threads = std::thread::hardware_concurrency();
    if (threads == 0)
        threads = 2;

    workers_.reserve(threads);
    for (unsigned i = 0; i < threads; ++i)
    {
        workers_.emplace_back([this]
                              {
            for (;;) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lk(m_);
                    cv_.wait(lk, [this]{ return stop_.load() || !tasks_.empty(); });
                    if (stop_.load() && tasks_.empty())
                        return;
                    task = std::move(tasks_.front());
                    tasks_.pop();
                }
                task();
            } });
    }
}

void ThreadPool::enqueue(std::function<void()> task)
{
    {
        std::lock_guard<std::mutex> lk(m_);
        tasks_.push(std::move(task));
    }
    cv_.notify_one();
}

ThreadPool::~ThreadPool()
{
    {
        std::lock_guard<std::mutex> lk(m_);
        stop_.store(true);
    }
    cv_.notify_all();
    for (auto &t : workers_)
        if (t.joinable())
            t.join();
}
