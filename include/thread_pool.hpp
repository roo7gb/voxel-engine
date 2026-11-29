#pragma once

#include <thread>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <functional>
#include <vector>

class ThreadPool {
public:
  explicit ThreadPool(unsigned int threadCount);

  void enqueue(std::function<void()> task);

  ~ThreadPool();

  ThreadPool(const ThreadPool&) = delete;
  ThreadPool& operator=(const ThreadPool&) = delete;

private:

  std::vector<std::thread> workers;

  std::queue<std::function<void()>> tasks;

  std::mutex queueMutex;

  std::condition_variable condition;

  bool stopping = false;
};

