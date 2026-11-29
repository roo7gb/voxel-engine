#include <thread_pool.hpp>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include <vector>

ThreadPool::ThreadPool(unsigned int threadCount) {
  for (unsigned int i = 0; i < threadCount; i++) {
    workers.emplace_back([this]() {
      while (true) {
        std::function<void()> task;

        {
          std::unique_lock<std::mutex> lock(queueMutex);

          condition.wait(lock, [this]() {
            return stopping || !tasks.empty();
          });

          if (stopping && tasks.empty())
            return;

          task = std::move(tasks.front());
          tasks.pop();
        }

        task();
      }
    });
  }
}

void ThreadPool::enqueue(std::function<void()> task) {
  {
    std::lock_guard<std::mutex> lock(queueMutex);

    if (stopping)
      return;

    tasks.push(std::move(task));
  }

  condition.notify_one();
}

ThreadPool::~ThreadPool() {
  {
    std::lock_guard<std::mutex> lock(queueMutex);
    stopping = true;
  }

  condition.notify_all();
}

