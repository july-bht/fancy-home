#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <condition_variable>
#include <mutex>
#include <queue>

template <typename T>
class MessageQueue {
private:
  std::queue<T> queue;                 // first in first out queue
  const unsigned long maxSize;         // Maximum size of the queue (unsigned long because size() returns unsigned long)
  std::mutex mutex;                    // Only one thread can access the queue at a time
  std::condition_variable notFull_cv;  // Condition variable for full queue
  std::condition_variable notEmpty_cv; // Condition variable for empty queue

public:
  explicit MessageQueue(unsigned long max_size) : maxSize(max_size) {}

  // Push a message into the queue
  void push(const T &msg) {

    // 1. Lock the mutex to ensure exclusive access to the queue
    std::unique_lock<std::mutex> lock(mutex); //

    // 2. Wait until the queue is not full before pushing a new message
    notFull_cv.wait(lock, [this]() { return queue.size() < maxSize; });

    // 3. Push the message into the queue
    queue.push(std::move(msg));

    // 4. Wake up one possible waiting thread waiting
    notEmpty_cv.notify_one();
  }

  // Pop a message from the queue
  void pop(T &msg) {

    // 1. Lock the mutex to ensure exclusive access to the queue
    std::unique_lock<std::mutex> lock(mutex);

    // 2. Wait until the queue is not empty before popping a message
    notEmpty_cv.wait(lock, [this]() { return !queue.empty(); });

    // 3. Pop the message from the queue
    msg = std::move(queue.front());
    queue.pop();

    // 4. Wake up one possible waiting thread waiting
    notFull_cv.notify_one();
  }
};

#endif // MESSAGE_QUEUE_H